"""Check native adaptive cache selection at every source grid anchor, and verify
broad-phase collision equivalence on actual loaded source-derived banks."""
import ctypes as C, json, pathlib, subprocess, sys, tempfile, random, struct
import numpy as np
D=pathlib.Path(__file__).resolve().parents[1];sys.path.insert(0,str(D/'tools'))
from patch_game116 import cache_patch
R=pathlib.Path(sys.argv[1]).resolve()
READ=C.CFUNCTYPE(C.c_int,C.c_void_p,C.c_uint32,C.c_uint32,C.c_void_p)

def run(w,t):
    p=R/'build_m29/play' if w else R/'src';src=(p/'cache24.c').read_text();old=t/'old.c';new=t/'new.c';old.write_text(src+'\nunsigned cache_size116(void){return sizeof(Cache18);}\n');new.write_text(cache_patch(src)+'\nunsigned cache_size116(void){return sizeof(Cache18);}\n')
    libs=[]
    for i,f in enumerate((old,new)):
        lib=t/f'{i}.so';subprocess.run(['cc','-O2','-shared','-fPIC','-I'+str(D/'src'),str(f),str(R/'src'/('sector27.c' if w else 'sector23.c')),'-o',str(lib)],check=True);l=C.CDLL(str(lib));l.cache_size116.restype=C.c_uint;l.cache18_select.argtypes=[C.c_char_p,C.c_uint32,C.c_int,C.c_int,C.POINTER(C.c_int)];l.cache18_init.argtypes=[C.c_void_p];l.cache18_update.argtypes=[C.c_void_p,C.c_char_p,C.c_uint32,C.c_uint32,C.c_int,C.c_int,READ,C.c_void_p];l.cache18_floor.argtypes=[C.c_void_p,C.c_int,C.c_int,C.c_int,C.c_int];libs.append(l)
    old,new=libs;assert old.cache_size116()==new.cache_size116()
    a=R/'build_m29/play' if w else R/'assets_m16';prefix='DOJOSECT' if w else 'HUBSECT';idx=(a/(prefix+'.IDX')).read_bytes();dat=(a/(prefix+'.DAT')).read_bytes();rows=np.frombuffer(idx[16:],dtype='<i4').reshape(-1,15);cap,arena,base=(28,460*1024,1792) if w else (16,536*1024,1536);sizes=(rows[:,2]+2047)//2048*2048
    x=np.arange(rows[:,7].min()//512*512+256,rows[:,10].max()+512,512);z=np.arange(rows[:,9].min()//512*512+256,rows[:,12].max()+512,512);p=np.array(np.meshgrid(x,z)).reshape(2,-1).T
    out=(C.c_int*cap)();cnt=expanded=empty=0;maxbytes=maxblocks=0;hist={};checked=0
    for xx,zz in p:
        n=old.cache18_select(idx,len(idx),int(xx),int(zz),out);near=set(out[:n]) if n>0 else set();n=new.cache18_select(idx,len(idx),int(xx),int(zz),out);got=list(out[:n]) if n>0 else []
        want=[];chosen=0
        for rad in range(2560,base-1,-256):
            mask=(rows[:,7]<=xx+rad)&(rows[:,10]>=xx-rad)&(rows[:,9]<=zz+rad)&(rows[:,12]>=zz-rad);candidate=np.flatnonzero(mask)
            if len(candidate) and len(candidate)<=cap and sizes[candidate].sum()<=arena:want=list(candidate);chosen=rad;break
        assert got==want and near.issubset(got),(w,xx,zz,got,want,near)
        if got:
            hist[chosen]=hist.get(chosen,0)+1;maxbytes=max(maxbytes,int(sizes[got].sum()));maxblocks=max(maxblocks,len(got));cnt+=1;expanded+=len(got)>len(near)
        else:empty+=1
        checked+=1
    # Feed the exact same expanded cache object to the two identical-layout C floor routines.
    cache=C.create_string_buffer(new.cache_size116());new.cache18_init(cache)
    @READ
    def read(_,l,n,dst):
        if (l+n)*2048>len(dat):return 0
        C.memmove(dst,dat[l*2048:(l+n)*2048],n*2048);return 1
    rng=random.Random(116+w);checks=0;loaded=0;valid=0
    for row in rows:
        xx=int((row[7]+row[10])//2);zz=int((row[9]+row[12])//2);yy=int((row[8]+row[11])//2)
        if not new.cache18_update(cache,idx,len(idx),len(dat)//2048,xx,zz,read,None):continue
        loaded+=1
        for j in range(32):
            px=xx+rng.randrange(-512,513);pz=zz+rng.randrange(-512,513);py=yy+rng.randrange(-500,501);lim=rng.choice((0,32,110,200,1024,4096));v=old.cache18_floor(cache,px,pz,py,lim);nv=new.cache18_floor(cache,px,pz,py,lim);assert v==nv,(w,px,pz,py,lim,v,nv);checks+=1;valid+=v!=32767
    report=dict(world=w,anchors=checked,nonempty=cnt,expanded=expanded,empty=empty,max_resident_bytes=maxbytes,arena_budget=arena,max_resident_blocks=maxblocks,slot_budget=cap,radius_histogram=hist,actual_bank_loads=loaded,floor_equivalence_cases=checks,valid_floor_queries=valid)
    print(json.dumps(report),flush=True);return report
with tempfile.TemporaryDirectory() as temp:
    p=pathlib.Path(temp);reports=[]
    for w in range(2):
        t=p/str(w);t.mkdir();reports.append(run(w,t))
(D/'visibility_report.json').write_text(json.dumps(reports,indent=2)+'\n')
