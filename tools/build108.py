#!/usr/bin/env python3
"""Add a native two-location boot selector and in-game return hooks to M29.
Preserve original asset files and LBAs. Patch two verified executable words.
Eight missing locations remain unavailable. Select + Start returns to menu.
"""
import argparse, hashlib, json, os, pathlib, struct, subprocess, tempfile, zlib
import build97 as b
from patch105 import patch, PATCHES
ROOT=pathlib.Path(__file__).resolve().parents[1]
EXPECTED='1dd70564ffbc3d4abfae961e32653356fe8b5c3a8645f623db5ce9cd058c823d'
NAMES=(b'ETD_POOL.EXE;1',b'ETD_NINJ.EXE;1')
BOOT=b'ETDLOAD.EXE;1'
S=2048

def sha(data):return hashlib.sha256(data).hexdigest()
def directory(data):
    p=data[16*S:17*S]; root=b.read32(p,158); size=b.read32(p,166)
    if root!=20 or size!=S:raise ValueError('unexpected root extent')
    page=data[root*S:(root+1)*S];pos=0;entries={}
    while page[pos]:
        n=page[pos];r=page[pos:pos+n];name=bytes(r[33:33+r[32]])
        if n<34 or n%2 or len(r)!=n or name in entries:raise ValueError('invalid directory')
        l,s=b.read32(r,2),b.read32(r,10)
        if not s or l*S+s>len(data):raise ValueError('bad extent')
        entries[name]=(l,s,pos,n);pos+=n
    return entries,pos

def build_loader(out,rows,total):
    (out/'volume97_data.h').write_text('#define DISC97_SECTORS %du\nstatic const Volume78 volume97[10]={\n'%total+''.join('{%du,%du,0x%08xu,"%s"},\n'%r for r in rows)+'};\n')
    flags=['--target=mipsel-none-elf','-march=mips1','-mabi=32','-msoft-float','-mno-abicalls','-fno-pic','-G0','-ffreestanding','-fno-builtin','-O2','-I'+str(ROOT/'src'),'-I'+str(out)]
    objs=[]
    for n in ('loader108.s','cd17.c','loader_transfer108.c','selector108.c','snapshot108.c','card107.c'):
        o=out/(n+'.o');subprocess.run(['clang',*flags,'-c',str(ROOT/'src'/n),'-o',str(o)],check=True);objs.append(str(o))
    elf=out/'selector.elf';subprocess.run(['ld.lld','-m','elf32ltsmip','-T',str(ROOT/'src/loader105.ld'),*objs,'-o',str(elf)],check=True)
    payload=out/'payload.bin';subprocess.run(['llvm-objcopy','-O','binary',str(elf),str(payload)],check=True)
    p=payload.read_bytes();p+=bytes(-len(p)%S)
    if len(p)>b.LIMIT-b.LOAD:raise ValueError('resident payload too large')
    h=bytearray(S);h[:8]=b'PS-X EXE';struct.pack_into('<IIII',h,16,b.LOAD,0,b.LOAD,len(p));struct.pack_into('<II',h,48,0x801fff00,0)
    return h+p

def build(src,out):
    raw=src.read_bytes()
    if sha(raw)!=EXPECTED or len(raw)%2352:raise ValueError('expected exact recovered M29 raw image')
    cooked=b''.join(raw[i+24:i+2072] for i in range(0,len(raw),2352));count=len(cooked)//S
    entries,end=directory(cooked)
    if BOOT in entries:raise ValueError('selector already present')
    # Compile twice if sector count changes; no relocation of old sectors.
    patched=bytearray(cooked); changed_hooks=[]
    for name in NAMES:
        l,s,_,_=entries[name];old=cooked[l*S:l*S+s];new=patch(name,old);patched[l*S:l*S+s]=new
        changed_hooks.append(l+1+(PATCHES[name][1]-0x80010000)//S)
    checks=[b.inspect(patched,n)[1] for n in NAMES]
    out=out.resolve();out.mkdir(parents=True,exist_ok=False)
    with tempfile.TemporaryDirectory() as td:
        t=pathlib.Path(td);
        reward=[]
        for name,label,addr,n in ((NAMES[0],'hub_g107',0x8003de04,290),(NAMES[1],'dojo_g107',0x800445d4,193),(NAMES[1],'dojo_b107',0x8004499c,90)):
            l,size,*_=entries[name];off=l*S+S+addr-0x80010000;data=cooked[off:off+n];assert len(data)==n and all(1<=x<=25 for x in data);reward.append('static const B72 '+label+'['+str(n)+']={'+','.join(map(str,data))+'};')
        (t/'rewards107.h').write_text('\n'.join(reward)+'\n');encoder=t/'raw98';subprocess.run([os.environ.get('CC','cc'),'-std=c11','-O3',str(ROOT/'tools/raw98.c'),'-o',str(encoder)],check=True)
        old=t/'original.iso';old.write_bytes(cooked);subprocess.run([str(encoder),'verify',str(old),str(src.resolve())],check=True)
        total=count+8
        for _ in range(3):
            rows=[(0,total,c,n.decode()) for n,c in zip(NAMES,checks)]+[(0,0,0,'')]*8
            exe=build_loader(t,rows,total);new=count+len(exe)//S
            if new==total:break
            total=new
        else:raise ValueError('loader length did not converge')
        data=bytearray(patched);data.extend(exe)
        data[16*S+80:16*S+88]=b.both(total)
        cnf=b'BOOT = cdrom:\\ETDLOAD.EXE;1\r\nTCB = 4\r\nEVENT = 10\r\nSTACK = 801FFF00\r\n'
        l,s,pos,n=entries[b'SYSTEM.CNF;1'];data[l*S:(l+1)*S]=cnf.ljust(S,b'\0');data[20*S+pos+10:20*S+pos+18]=b.both(len(cnf))
        r=b.entry(count,len(exe),BOOT)
        if end+len(r)>=S:raise ValueError('root directory full')
        data[20*S+end:20*S+end+len(r)]=r
        for name, (l,s,_,_) in entries.items():
            if name in (b'\0',b'\1',b'SYSTEM.CNF;1'):continue
            assert data[l*S:l*S+s]==patched[l*S:l*S+s]
        new_entries,_=directory(data)
        for name in entries:
            if name!=b'SYSTEM.CNF;1':assert new_entries[name][:2]==entries[name][:2]
        for n,c in zip(NAMES,checks):assert b.inspect(data,n)==(total,c)
        iso=t/'new.iso';iso.write_bytes(data);bin=out/'ETD_GAMEPLAY108.bin';subprocess.run([str(encoder),'encode',str(iso),str(bin)],check=True);subprocess.run([str(encoder),'verify',str(iso),str(bin)],check=True)
        final=bin.read_bytes();changed=[i for i in range(count) if final[i*2352:(i+1)*2352]!=raw[i*2352:(i+1)*2352]]
        if not set(changed)<= ({16,20,21}|set(changed_hooks)):raise ValueError('unexpected original sector change')
        (out/'ETD_GAMEPLAY108.cue').write_text('FILE "ETD_GAMEPLAY108.bin" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n')
        (out/'ETDLOAD.EXE').write_bytes(exe);(out/'volume97_data.h').write_bytes((t/'volume97_data.h').read_bytes());(out/'rewards107.h').write_bytes((t/'rewards107.h').read_bytes())
        report=dict(source_sha256=EXPECTED,bin_sha256=sha(final),original_sectors=count,output_sectors=total,changed_original_lbas=changed,preserved_gameplay_files=len(entries)-5,patched_executables=2,hook_lbas=changed_hooks,boot_executable_bytes=len(exe),available_worlds=['Dragon Realms','Dragonfly Dojo'],emulator_verified=False)
        (out/'manifest108.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(report,indent=2))
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('source',type=pathlib.Path);p.add_argument('output',type=pathlib.Path);a=p.parse_args();build(a.source,a.output)
