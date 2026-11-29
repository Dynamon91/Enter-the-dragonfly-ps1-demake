"""Cross-check saved full-disc extraction manifests, without pretending to have the ISO."""
import csv,json,collections,sys,re
from pathlib import Path

def audit(root):
    root=Path(root)
    def load(p): return json.loads((root/p).read_text())
    def require(ok,msg):
        if not ok: raise ValueError(msg)
    files={x['path']:x for x in load('audit/files.json')}
    rows=list(csv.DictReader((root/'audit/records.csv').open()))
    records={}; groups=collections.defaultdict(list)
    for r in rows:
        path=r['container'];i=int(r['record']);off=int(r['offset']);size=int(r['bytes'])
        require(path in files and (path,i) not in records,'duplicate or unknown record')
        require(0<=off<=files[path]['bytes'] and 0<=size<=files[path]['bytes']-off,'record extent')
        require(re.fullmatch('[0-9a-f]{64}',r['sha256']) is not None,'record hash')
        records[path,i]=r;groups[path].append(i)
    for path,ids in groups.items():
        require(sorted(ids)==list(range(len(ids))),f'{path}: record gaps')
        for i in ids:
            r=records[path,i]
            require(not int(r['bytes']) or int(r['offset'])>=16+16*len(ids),'payload overlaps directory')
    summary=load('audit/summary.json');kinds=collections.Counter(r['kind'] for r in rows)
    require((len(files),len(groups),len(rows),len({r['sha256'] for r in rows}))==(summary['files'],summary['cnks'],summary['records'],summary['unique_record_hashes']),'summary mismatch')
    require(kinds==summary['kinds'],'kind count mismatch')
    audio=load('audit/audio.json');seen=set()
    for a in audio:
        key=(a['container'],a['record']);r=records[key]
        require(key not in seen and r['kind']=='VAG_audio' and a['sha256']==r['sha256'],'audio mapping')
        require(0<a['adpcm_bytes']<=int(r['bytes'])-48 and a['adpcm_bytes']%16==0 and 1000<=a['rate']<=48000,'audio bounds');seen.add(key)
    require(len(seen)==kinds['VAG_audio'] and len({a['sha256'] for a in audio})==summary['unique_vag_hashes'],'audio totals')
    coll=load('collision/collision_manifest.json');mesh=load('mesh/mesh_manifest.json');require(len(coll)==len(mesh)==26,'scene count')
    require(len({r['container'] for r in coll})==26 and {r['container'] for r in mesh},'scene identities')
    totals=collections.Counter()
    for c in coll:
        path=c['container'];key=Path(path).stem;r=records[path,c['record']];m=load(f'mesh/{key}.json')
        require(c['record_sha256']==r['sha256'] and c['record_bytes']==int(r['bytes']) and c['container_sha256']==m['container_sha256']==files[path]['sha256'],'source hash reference')
        require(m['container']==path,'mesh scene mismatch')
        require(m['selected']==m['matched']+m['duplicates']+len(m['unmatched']) and m['matched']==len(m['meshes']),'mesh count mismatch')
        v=f=0
        for a in m['meshes']:
            require(a['vertex_start']==v and a['face_start']==f,'mesh range discontinuity')
            require(a['vertices']>0 and a['triangles']>=0 and a['packets']>0 and 0<=a['offset']+22<int(records[path,a['record']]['bytes']),'mesh packet bounds')
            require(0<=a['node']<int(records[path,m['metadata_record']]['bytes']),'mesh metadata bounds')
            require(re.fullmatch('[0-9a-fA-F]{8}',a['material']) is not None,'material hash')
            v+=a['vertices'];f+=a['triangles']
        require((v,f)==(m['vertices'],m['triangles']),'mesh range totals')
        for k,n in [('mesh_resources',m['matched']),('render_triangles',f),('collision_triangles',c['triangles']),('collision_polygons',c['polygons']),('unresolved_meshes',len(m['unmatched']))]:totals[k]+=n
    totals['containers']=len(coll)
    require(all(totals[k]==n for k,n in load('validation.json').items()),'previous validation totals mismatch')
    return dict(totals,records=len(rows),audio_references=len(audio),unique_vag_hashes=summary['unique_vag_hashes'],scope='saved metadata consistency only; original binary assets not revalidated')
if __name__=='__main__': print(json.dumps(audit(sys.argv[1]),indent=2))
