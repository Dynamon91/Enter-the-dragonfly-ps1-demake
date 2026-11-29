#!/usr/bin/env python3
"""Source-first collision polygon candidate recovery for all 26 campaign/minigame containers.
Not a complete BSP decoder: preserve candidate offsets and flag values, no invented geometry.
"""
import argparse, hashlib, json, struct, collections
from pathlib import Path
import numpy as np
from cnk import ISO,entries
from recover import nodes
TYPE=0xbf1d6d84
WORLDS=['THE_HUB','L_1_DD','L_2_CC','L_3_LI','L_4_C9','L_5_MM','L_6_HM','L_7_TD','L_8_JJ','BOSS']
def decode(b,q):
    bounds=np.frombuffer(b,'<f4',6,q).reshape(2,3).copy()
    if not np.isfinite(bounds).all() or np.any(bounds[0]>bounds[1]):raise ValueError('invalid bounds')
    verts=[];faces=[];offsets=[];flags=[];sizes=[];parts=[]
    p=q+53
    while p+8<=len(b):
        flag,n=struct.unpack_from('<II',b,p)
        if flag in (0,3) and 3<=n<=32 and p+8+n*12<=len(b):
            v=np.frombuffer(b,'<f4',n*3,p+8).reshape(-1,3).astype(float)
            if np.isfinite(v).all() and np.all(v>=bounds[0]-10) and np.all(v<=bounds[1]+10) and np.max(np.abs(v))>100 and np.min(np.linalg.norm(np.roll(v,1,axis=0)-v,axis=1))>.01:
                sv=np.linalg.svd(v-v.mean(0),compute_uv=False)
                if sv[1]>.01 and sv[2]<max(.02,sv[0]*.015):
                    base=len(verts);idx=len(offsets);verts.extend(v);offsets.append(p);flags.append(flag);sizes.append(n)
                    for j in range(1,n-1):
                        if np.linalg.norm(np.cross(v[j]-v[0],v[j+1]-v[0]))>.01:faces.append((base,base+j,base+j+1));parts.append(idx)
                    p+=8+12*n;continue
        p+=4
    v=np.asarray(verts,dtype=np.float32).reshape(-1,3);f=np.asarray(faces,dtype=np.int32).reshape(-1,3);parts=np.asarray(parts,dtype=np.int32);flags=np.asarray(flags,dtype=np.uint8)
    return dict(vertices=v,faces=f,flags=flags[parts],polygon_flags=flags,polygon_size=np.asarray(sizes,dtype=np.uint8),polygon_offset=np.asarray(offsets,dtype=np.uint32),part=parts,bounds=bounds)
def run(iso,out):
    out.mkdir(parents=True,exist_ok=False);rows=[]
    with ISO(iso) as d:
        paths=['SPYRODAT/CHUNKS3/'+w+'.CNK' for w in WORLDS]+sorted(n for n in d.files if n.startswith('SPYRODAT/CHUNKS2/MG_') and n.endswith('.CNK'))
        assert len(paths)==26
        for path in paths:
            b=d.file(path); candidates=[]
            for i,h,o,s,t in entries(b):
                if s<100:continue
                x=b[o:o+s]
                for _,name,q in nodes(x,TYPE):
                    try:a=decode(x,q)
                    except (ValueError,np.linalg.LinAlgError):continue
                    candidates.append((i,name,q,a,hashlib.sha256(x).hexdigest(),len(x)))
            # Prefer the dedicated (shorter) collision resource over the composite scene.
            if not candidates:
                rows.append(dict(container=path,status='unresolved'));continue
            i,name,q,a,h,size=min((c for c in candidates if len(c[3]['faces'])),key=lambda c:c[5],default=min(candidates,key=lambda c:c[5]))
            key=Path(path).stem;np.savez_compressed(out/(key+'.npz'),**a)
            rows.append(dict(container=path,record=i,node=name,node_offset=q,record_sha256=h,record_bytes=size,container_sha256=hashlib.sha256(b).hexdigest(),polygons=len(a['polygon_flags']),triangles=len(a['faces']),vertices=len(a['vertices']),bounds=a['bounds'].tolist(),alternatives=[dict(record=c[0],node=c[1],triangles=len(c[3]['faces']),bytes=c[5]) for c in candidates],status='candidate_geometry' if len(a['faces']) else 'unresolved'))
            print(key,i,name,len(a['faces']),flush=True)
    (out/'collision_manifest.json').write_text(json.dumps(rows,indent=2)+'\n')
    return rows
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('iso',type=Path);p.add_argument('out',type=Path);a=p.parse_args();run(a.iso,a.out)
