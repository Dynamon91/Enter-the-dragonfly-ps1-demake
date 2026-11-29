#!/usr/bin/env python3
"""Index every ISO file and every CNK record; never modifies source image."""
import argparse,collections,csv,hashlib,json
from pathlib import Path
from cnk import ISO,entries,vag_info
from recover import SIG,PX

def kind(x):
    if not x:return 'empty'
    if vag_info(x):return 'VAG_audio'
    if x[:4]==b'\x00\x00\x01\xba':return 'MPEG_pack_candidate'
    if x[23:30]==SIG:return 'GEOM_candidate'
    if x[16:32]==PX:return 'PXT_texture_candidate'
    return 'unclassified'
def run(iso,out):
    out.mkdir(parents=True,exist_ok=False);counts=collections.Counter();unique=set();files=[];cnks=[];audio=[]
    with ISO(iso) as d,(out/'records.csv').open('w',newline='') as f:
        w=csv.writer(f);w.writerow(['container','record','id','offset','bytes','flags','kind','sha256'])
        for path,(offset,size) in sorted(d.files.items()):
            b=d.file(path);files.append(dict(path=path,offset=offset,bytes=size,sha256=hashlib.sha256(b).hexdigest()))
            if not path.endswith('.CNK'):continue
            local=collections.Counter()
            for i,h,o,s,t in entries(b):
                x=b[o:o+s];k=kind(x);sha=hashlib.sha256(x).hexdigest();counts[k]+=1;local[k]+=1;unique.add(sha);w.writerow([path,i,f'{h:08x}',o,s,t,k,sha])
                if k=='VAG_audio':audio.append(dict(container=path,record=i,sha256=sha,**vag_info(x)))
            cnks.append(dict(path=path,records=sum(local.values()),kinds=dict(local)))
    report=dict(files=len(files),cnks=len(cnks),records=sum(counts.values()),unique_record_hashes=len(unique),kinds=dict(counts),unique_vag_hashes=len({x['sha256'] for x in audio}))
    for n,a in [('files.json',files),('containers.json',cnks),('audio.json',audio),('summary.json',report)]: (out/n).write_text(json.dumps(a,indent=2)+'\n')
    print(report)
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('iso',type=Path);p.add_argument('out',type=Path);a=p.parse_args();run(a.iso,a.out)
