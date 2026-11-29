#!/usr/bin/env python3
"""Build verified raw Mode2/Form1 BIN/CUE from the linked M97 selector.
Diagnostic disc includes only developer menu; campaign requires ten real native volumes.
"""
import argparse, hashlib, json, os, pathlib, shutil, subprocess, tempfile
import build97
ROOT=pathlib.Path(__file__).resolve().parents[1]

def sha(path):
    h=hashlib.sha256()
    with path.open('rb') as f:
        for b in iter(lambda:f.read(1024*1024),b''): h.update(b)
    return h.hexdigest()

def build(out, volumes):
    out=out.resolve()
    if out.exists(): raise FileExistsError('Use a new output directory: '+str(out))
    if volumes and len(volumes)!=10: raise ValueError('Exactly ten native volumes required')
    out.parent.mkdir(parents=True,exist_ok=True)
    # Stage in a sibling directory; publish only verified complete output.
    with tempfile.TemporaryDirectory(prefix='.etd98-',dir=out.parent) as td:
        d=pathlib.Path(td)/'output';d.mkdir()
        build97.build(d,volumes)
        stem='ETD_CLASSIC98' if volumes else 'ETD_DIAGNOSTIC98'
        iso=d/(stem+'.iso')
        if volumes: (d/'ETD_CLASSIC97.iso').rename(iso)
        else: build97.pack(iso,(d/'ETDLOAD.EXE').read_bytes(),[],build97.BASE)
        encoder=d/'raw98';subprocess.run([os.environ.get('CC','cc'),'-std=c11','-O3',str(ROOT/'tools/raw98.c'),'-o',str(encoder)],check=True)
        raw=d/(stem+'.bin');subprocess.run([str(encoder),'encode',str(iso),str(raw)],check=True);subprocess.run([str(encoder),'verify',str(iso),str(raw)],check=True)
        cue=d/(stem+'.cue');cue.write_text(f'FILE "{raw.name}" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n',encoding='ascii')
        report={'kind':'campaign packaging' if volumes else 'selector only, no gameplay','native_volumes':len(volumes),'sectors':iso.stat().st_size//2048,'sha256':{x.name:sha(x) for x in (iso,raw,cue,d/'ETDLOAD.EXE')},'emulator_verified':False,'retail_boot_security':False}
        (d/'manifest98.json').write_text(json.dumps(report,indent=2)+'\n')
        encoder.unlink();d.rename(out)
    print(json.dumps(report,indent=2))
    return report

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('out',type=pathlib.Path);p.add_argument('--volume',action='append',default=[]);p.add_argument('--diagnostic',action='store_true');a=p.parse_args()
    if (a.diagnostic and a.volume) or (not a.diagnostic and len(a.volume)!=10):p.error('provide exactly ten volumes or --diagnostic')
    build(a.out,a.volume)
