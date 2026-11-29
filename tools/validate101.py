#!/usr/bin/env python3
"""Verify exported geometry and collision candidate provenance against original disc."""
import argparse,json,struct
from pathlib import Path
import numpy as np
from cnk import ISO,entries
from convert_mesh101 import packets

def run(iso,out):
    rows=json.loads((out/'collision/collision_manifest.json').read_text()); totals=dict(containers=0,collision_triangles=0,collision_polygons=0,render_triangles=0,mesh_resources=0)
    with ISO(iso) as d:
        for r in rows:
            path=r['container'];key=Path(path).stem;b=d.file(path);rec={i:(o,s) for i,h,o,s,t in entries(b)};o,s=rec[r['record']];x=b[o:o+s];c=np.load(out/'collision'/(key+'.npz'),allow_pickle=False);v,f=c['vertices'],c['faces'];assert len(f)>0 and np.isfinite(v).all() and f.min()>=0 and f.max()<len(v)
            cursor=0;poly_faces=[];flags=c['flags'];parts=c['part']
            for i,(off,n,flag) in enumerate(zip(c['polygon_offset'],c['polygon_size'],c['polygon_flags'])):
                off,n,flag=map(int,(off,n,flag));assert struct.unpack_from('<II',x,off)==(flag,n);assert np.array_equal(np.frombuffer(x,'<f4',n*3,off+8).reshape(-1,3),v[cursor:cursor+n]);assert np.all(flags[parts==i]==flag);cursor+=n
            assert cursor==len(v);assert len(f)==r['triangles'];m=np.load(out/'mesh'/(key+'.npz'),allow_pickle=False);rep=json.loads((out/'mesh'/(key+'.json')).read_text());v,f,u=m['vertices'],m['faces'],m['uv'];assert np.isfinite(v).all() and np.isfinite(u).all() and len(u)==len(v) and f.min()>=0 and f.max()<len(v);assert len(f)==rep['triangles']==len(m['material'])==len(m['part']);assert rep['selected']==rep['matched']+rep['duplicates']+len(rep['unmatched'])
            cache={};mpart=m['part'];mmat=m['material']
            for i,a in enumerate(rep['meshes']):
                idx=a['record'];start=a['vertex_start'];end=start+a['vertices'];fs=a['face_start'];fe=fs+a['triangles'];assert np.all(mpart[fs:fe]==i) and np.all(mmat[fs:fe]==int(a['material'],16));assert np.all((f[fs:fe]>=start)&(f[fs:fe]<end))
                if idx not in cache:
                    o,s=rec[idx];starts,p=packets(b[o:o+s]);cache[idx]=(starts,{p:i for i,p in enumerate(starts)},p)
                starts,positions,p=cache[idx];j=positions[a['offset']+22];seq=starts[j:j+a['packets']];vv=np.concatenate([p[k][0] for k in seq]);uu=np.concatenate([p[k][1] for k in seq]);assert np.array_equal(v[start:end],vv) and np.array_equal(u[start:end],uu)
            totals['containers']+=1;totals['collision_triangles']+=r['triangles'];totals['collision_polygons']+=r['polygons'];totals['render_triangles']+=len(f);totals['mesh_resources']+=len(rep['meshes']);print(key,'validated',flush=True)
    (out/'validation.json').write_text(json.dumps(totals,indent=2)+'\n');print(totals)
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('iso',type=Path);p.add_argument('out',type=Path);a=p.parse_args();run(a.iso,a.out)
