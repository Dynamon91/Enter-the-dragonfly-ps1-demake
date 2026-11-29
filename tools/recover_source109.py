"""Recover exactly the user-owned source archives; never fetch games online."""
import argparse,hashlib,json,pathlib,tempfile,zipfile,shutil
ROOT=pathlib.Path(__file__).resolve().parents[1]
def check(p,s):
    h=hashlib.sha256()
    with p.open('rb') as f:
        for data in iter(lambda:f.read(8*1024*1024),b''):h.update(data)
    if p.stat().st_size!=s['bytes'] or h.hexdigest()!=s['sha256']:raise ValueError('Source mismatch: '+str(p))
def recover(parts,out,manifest):
    m=json.loads(manifest.read_text());out.mkdir(parents=True,exist_ok=True);iso=m['source_iso'];dest=out/iso['name']
    if dest.exists():check(dest,iso);return dest
    with tempfile.TemporaryDirectory(dir=out) as t:
        t=pathlib.Path(t);archive=t/'joined.zip'
        with archive.open('wb') as f:
            for part in m['parts']:
                p=parts/part['name'];check(p,part)
                with p.open('rb') as r:shutil.copyfileobj(r,f,8*1024*1024)
        with zipfile.ZipFile(archive) as z,z.open(iso['name']) as r,(t/iso['name']).open('wb') as f:shutil.copyfileobj(r,f,8*1024*1024)
        check(t/iso['name'],iso);(t/iso['name']).rename(dest)
    return dest
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('parts',type=pathlib.Path);p.add_argument('output',type=pathlib.Path);p.add_argument('--manifest',type=pathlib.Path,default=ROOT/'recovery109.json');a=p.parse_args();print(recover(a.parts,a.output,a.manifest))
