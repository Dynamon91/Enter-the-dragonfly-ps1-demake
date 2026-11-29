#!/usr/bin/env python3
"""Recover named source mesh resources across all campaign and minigame containers.
Preserves local positions, UVs, material hashes and source record IDs. No scene transforms.
"""
import argparse, hashlib, json, collections, re
from pathlib import Path
import numpy as np
from cnk import ISO,entries
from recover import shape_metadata,SIG
from spyro_mesh import STRIP,UV
from convert_collision101 import WORLDS
NORMAL=b'\x20\x40\x40\x40\x40\x21\x80'
def packets(b):
    starts=[m.start()-1 for m in re.finditer(re.escape(SIG),b) if m.start()>0]; valid={}
    for i,p in enumerate(starts):
        end=min(starts[i+1] if i+1<len(starts) else len(b),p+1500)
        if p+10>end or b[p+9]!=0x78:continue
        n=b[p+8];q=p+10+12*n
        if not 3<=n<=64 or q+16>end or b[q+7:q+14]!=NORMAL:continue
        v=np.frombuffer(b,'<f4',n*3,p+10).reshape(-1,3)
        if not np.isfinite(v).all() or np.max(np.abs(v))>=1e6:continue
        f=b.find(STRIP,q+16,end);u=b.find(UV,f+25,end) if f>=0 else -1
        if f<0 or u<0 or u+265>end:continue
        t=b[f+9:f+25];n=t[0];lens=[x//3 for x in t[1:] if x]
        if not (0<n<=len(v) and lens and min(lens)>=3 and sum(lens)==n and all(x%3==0 for x in t[1:])):continue
        uv=np.frombuffer(b,'<f4',64,u+9).reshape(-1,2)[:n]
        if not np.isfinite(uv).all():continue
        valid[p]=(v[:n],uv,lens)
    return starts,valid
def fingerprint(group):
    h=hashlib.sha256()
    for v,u,lens in group:h.update(v.tobytes());h.update(u.tobytes());h.update(bytes(lens))
    return h.digest()
def convert(b,meta):
    rs={i:(o,s) for i,h,o,s,t in entries(b)};o,s=rs[meta];mb=b[o:o+s]
    shapes=shape_metadata(mb);wanted={x['offset']+22 for x in shapes};index=collections.defaultdict(list)
    for i,(o,s) in rs.items():
        if b[o+23:o+30]!=SIG:continue
        starts,valid=packets(b[o:o+s])
        for k,p in enumerate(starts):
            if p in wanted and p in valid:index[p].append((i,k,starts,valid))
    vertices=[];uv=[];faces=[];materials=[];parts=[];records=[];unmatched=[];seen=set();nv=nf=0;dups=0
    for x in shapes:
        q=x['node_offset']+20+len(x['name']);bounds=np.frombuffer(mb,'<f4',6,q).reshape(2,3)
        if not np.isfinite(bounds).all() or np.any(bounds[0]>bounds[1]):unmatched.append(dict(name=x['name'],node=x['node_offset'],reason='bounds'));continue
        matches={}
        for i,k,starts,valid in index[x['offset']+22]:
            seq=starts[k:k+x['packets']]
            if len(seq)!=x['packets'] or any(p not in valid for p in seq):continue
            group=[valid[p] for p in seq];v=np.concatenate([t[0] for t in group]);err=float(np.max(np.abs(bounds-np.stack([v.min(0),v.max(0)]))))
            if err<.01:matches.setdefault(fingerprint(group),(i,group,err))
        if len(matches)!=1:unmatched.append(dict(name=x['name'],node=x['node_offset'],reason='ambiguous' if matches else 'no_match'));continue
        fp,(i,group,err)=next(iter(matches.items()));key=(x['name'],x['material'],fp)
        if key in seen:dups+=1;continue
        seen.add(key);base=nv;first=nf
        for v,u,lens in group:
            ids=[];cur=0
            for length in lens:
                for j in range(2,length):ids.append((cur+j-2,cur+j-1,cur+j) if not j%2 else (cur+j-1,cur+j-2,cur+j))
                cur+=length
            tri=np.asarray(ids,dtype=np.int32).reshape(-1,3);t=v[tri];tri=tri[np.linalg.norm(np.cross(t[:,1]-t[:,0],t[:,2]-t[:,0]),axis=1)>=1e-5]
            vertices.append(v);uv.append(u);faces.append(tri+nv);materials.append(np.full(len(tri),int(x['material'],16),dtype=np.uint32));parts.append(np.full(len(tri),len(records),dtype=np.int32));nv+=len(v);nf+=len(tri)
        records.append(dict(name=x['name'],record=i,offset=x['offset'],packets=x['packets'],node=x['node_offset'],material=x['material'],bounds_error=err,vertex_start=base,vertices=nv-base,face_start=first,triangles=nf-first))
    a=dict(vertices=np.concatenate(vertices).astype(np.float32),uv=np.concatenate(uv).astype(np.float32),faces=np.concatenate(faces).astype(np.int32),material=np.concatenate(materials),part=np.concatenate(parts)) if records else None
    return a,dict(metadata_record=meta,selected=len(shapes),matched=len(records),duplicates=dups,unmatched=unmatched,vertices=nv,triangles=nf,meshes=records)
def run(iso,collision_manifest,out):
    out.mkdir(parents=True,exist_ok=False);rows=[]
    with ISO(iso) as d:
        for r in json.loads(collision_manifest.read_text()):
            path=r['container'];meta=max(r['alternatives'],key=lambda x:x['bytes'])['record'];b=d.file(path);a,rep=convert(b,meta);key=Path(path).stem
            rep.update(container=path,container_sha256=r['container_sha256']);(out/(key+'.json')).write_text(json.dumps(rep,separators=(',',':'))+'\n')
            if a is not None:np.savez_compressed(out/(key+'.npz'),**a)
            rows.append({k:v for k,v in rep.items() if k not in ('meshes','unmatched')}|{'unmatched':len(rep['unmatched'])});print(key,rows[-1]['matched'],rep['triangles'],len(rep['unmatched']),flush=True)
    (out/'mesh_manifest.json').write_text(json.dumps(rows,indent=2)+'\n')
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('iso',type=Path);p.add_argument('collision_manifest',type=Path);p.add_argument('out',type=Path);a=p.parse_args();run(a.iso,a.collision_manifest,a.out)
