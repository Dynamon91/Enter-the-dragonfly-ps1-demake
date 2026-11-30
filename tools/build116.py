"""Compile both recovered overlays from source, link the resident selector, and verify raw disc.
Requires full M29 source archive extracted locally and the original PS2-derived rig header.
Use tools/rig109.py and recovered tools/animation09.py/pack_rig11.py to regenerate the rig.
"""
import argparse, pathlib, hashlib, struct, subprocess, shutil, tempfile, re, json, zlib
import build97 as b
from patch_game116 import patch,cache_patch
from audit_isa110 import audit
ROOT=pathlib.Path(__file__).resolve().parents[1];S=2048;EXPECTED='1dd70564ffbc3d4abfae961e32653356fe8b5c3a8645f623db5ce9cd058c823d';NAMES=(b'ETD_POOL.EXE;1',b'ETD_NINJ.EXE;1')
FLAGS='--target=mipsel-none-elf -march=mips1 -mno-check-zero-division -mabi=32 -msoft-float -mno-abicalls -fno-pic -G0 -ffreestanding -fno-builtin -fno-stack-protector -O2'.split()
def sha(x):return hashlib.sha256(x).hexdigest()
def run(*args):subprocess.run(list(map(str,args)),check=True)
def directory(data):
 p=data[16*S:17*S];root=b.read32(p,158);size=b.read32(p,166)
 if (root,size)!=(20,S):raise ValueError('unexpected root')
 page=data[root*S:(root+1)*S];pos=0;entries={}
 while page[pos]:
  n=page[pos];r=page[pos:pos+n];name=bytes(r[33:33+r[32]]);assert n>=34 and n%2==0 and len(r)==n and name not in entries
  l,s=b.read32(r,2),b.read32(r,10);assert s and l*S+s<=len(data);entries[name]=(l,s,pos,n);pos+=n
 return entries,pos

def exe(payload,load):
 payload=payload+bytes(-len(payload)%S);h=bytearray(S);h[:8]=b'PS-X EXE';struct.pack_into('<IIII',h,16,load,0,load,len(payload));struct.pack_into('<II',h,48,0x801fff00,0);return bytes(h)+payload

def compile_overlay(m29,rig,o,w):
 src=m29/'src';old=m29/f'build_m{29 if w else 24}/play';o.mkdir();
 for p in old.glob('*.h'):shutil.copy(p,o/p.name)
 (o/'cache24.c').write_text(cache_patch((old/'cache24.c' if w else src/'cache24.c').read_text()));shutil.copy(rig,o/'rig11_data.h');shutil.copy(ROOT/'src/rig109.h',o/'rig109.h')
 game=o/'game109.c';game.write_text(patch((old/'play29.c' if w else src/'play24.c').read_text(),w));objs=[]
 for p in (game,src/'dynamic13_start.s',ROOT/'src/gte115.s',src/'cd17.c',src/('sector27.c' if w else 'sector23.c'),src/'resident17.c'):
  obj=o/(p.stem+'.o');run('clang',*FLAGS,'-I'+str(o),'-I'+str(ROOT/'src'),'-I'+str(src),'-c',p,'-o',obj);objs.append(obj)
 script=o/'dynamic110.ld';script.write_text((src/'dynamic13.ld').read_text().replace('.text : {','.text : { FILL(0);'));elf=o/'game.elf';run('ld.lld','-m','elf32ltsmip','-T',script,*objs,'-o',elf);print(f'ISA audit world {w}: {audit(elf)} words',flush=True);payload=o/'game.payload';run('llvm-objcopy','-O','binary',elf,payload)
 data=payload.read_bytes();syms={line.split()[-1]:int(line.split()[0],16) for line in subprocess.check_output(['nm','-n',str(elf)],text=True).splitlines() if len(line.split())==3}
 tables={'gemvalues20':(193 if w else 290,'dojo_g107' if w else 'hub_g107')};
 if w:tables['basketvalue29']=(90,'dojo_b107')
 ref=(ROOT/'src/rewards107.h').read_text()
 for name,(n,label) in tables.items():
  expected=bytes(map(int,re.search(r'\b'+label+r'\[\d+\]=\{([^}]+)\}',ref)[1].split(',')));off=syms[name]-0x80010000;assert len(expected)==n and data[off:off+n]==expected
 result=exe(data,0x80010000);report={'world':w,'exe_bytes':len(result),'bss_end':hex(syms['__bss_end']),'resident_margin':0x801e0000-syms['__bss_end'],'sha256':sha(result)};assert report['resident_margin']>=16384;return result,report

def loader(t,rows,total):
 (t/'volume97_data.h').write_text('#define DISC97_SECTORS %du\nstatic const Volume78 volume97[10]={\n'%total+''.join('{%du,%du,0x%08xu,"%s"},\n'%r for r in rows)+'};\n');objs=[]
 for n in ('loader109.s','cd17.c','loader_transfer108.c','selector110.c','snapshot109.c','card107.c'):
  o=t/(n+'.o');run('clang',*FLAGS,'-I'+str(ROOT/'src'),'-I'+str(t),'-c',ROOT/'src'/n,'-o',o);objs.append(o)
 script=t/'loader110.ld';script.write_text((ROOT/'src/loader109.ld').read_text().replace('.text : {','.text : { FILL(0);'));elf=t/'selector.elf';run('ld.lld','-m','elf32ltsmip','-T',script,*objs,'-o',elf);print(f'ISA audit resident: {audit(elf)} words',flush=True);payload=t/'loader.payload';run('llvm-objcopy','-O','binary',elf,payload);return exe(payload.read_bytes(),0x801e0000)

def build(m29,rig,out):
 out=out.resolve();out.mkdir(parents=True,exist_ok=False);source=m29/'build_m29/play/ETD_PSX_M29.bin';raw=source.read_bytes();assert sha(raw)==EXPECTED
 original=b''.join(raw[i+24:i+2072] for i in range(0,len(raw),2352));entries,end=directory(original);count=len(original)//S
 with tempfile.TemporaryDirectory() as temp:
  t=pathlib.Path(temp);enc=t/'raw98';run('cc','-std=c11','-O3',ROOT/'tools/raw98.c','-o',enc);(t/'old.iso').write_bytes(original);run(enc,'verify',t/'old.iso',source)
  data=bytearray(original);reports=[];rows=[]
  for w,n in enumerate(NAMES):
   e,rep=compile_overlay(m29,rig,t/f'overlay{w}',w);reports.append(rep);lba=len(data)//S;data.extend(e);l,s,pos,sz=entries[n];data[20*S+pos+2:20*S+pos+10]=b.both(lba);data[20*S+pos+10:20*S+pos+18]=b.both(len(e));rows.append((0,0,zlib.crc32(e),n.decode()));(out/('HUB109.EXE' if not w else 'DOJO109.EXE')).write_bytes(e)
  base=len(data)//S;total=base+16
  for _ in range(4):
   volumes=[(0,total,r[2],r[3]) for r in rows]+[(0,0,0,'')]*8;e=loader(t,volumes,total);new=base+len(e)//S
   if new==total:break
   total=new
  else:raise ValueError('resident manifest did not converge')
  data.extend(e);data[16*S+80:16*S+88]=b.both(total);cnf=b'BOOT = cdrom:\\ETDLOAD.EXE;1\r\nTCB = 4\r\nEVENT = 10\r\nSTACK = 801FFF00\r\n';l,s,pos,_=entries[b'SYSTEM.CNF;1'];data[l*S:(l+1)*S]=cnf.ljust(S,b'\0');data[20*S+pos+10:20*S+pos+18]=b.both(len(cnf));r=b.entry(base,len(e),b'ETDLOAD.EXE;1');assert end+len(r)<S;data[20*S+end:20*S+end+len(r)]=r
  new_entries,_=directory(data)
  for n,(l,s,*_) in entries.items():
   if n not in (*NAMES,b'\0',b'\1',b'SYSTEM.CNF;1'):assert new_entries[n][:2]==(l,s) and data[l*S:l*S+s]==original[l*S:l*S+s]
  for w,n in enumerate(NAMES):assert b.inspect(data,n)==(total,rows[w][2])
  (t/'out.iso').write_bytes(data);bin=out/'ETD_GAMEPLAY116.bin';run(enc,'encode',t/'out.iso',bin);run(enc,'verify',t/'out.iso',bin);new=bin.read_bytes();changes=[i for i in range(count) if new[i*2352:(i+1)*2352]!=raw[i*2352:(i+1)*2352]];assert changes==[16,20,21]
  (out/'ETD_GAMEPLAY116.cue').write_text('FILE "ETD_GAMEPLAY116.bin" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n');shutil.copy(t/'volume97_data.h',out/'volume97_data.h');(out/'ETDLOAD.EXE').write_bytes(e)
  rep={'original_sectors':count,'sectors':total,'changed_original_sectors':changes,'overlays':reports,'resident_bytes':len(e),'bin_sha256':sha(new),'original_asset_files_preserved':len(entries)-5,'emulator_verified':False};(out/'manifest116.json').write_text(json.dumps(rep,indent=2)+'\n');print(json.dumps(rep,indent=2))
if __name__=='__main__':
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('m29',type=pathlib.Path);p.add_argument('rig',type=pathlib.Path);p.add_argument('out',type=pathlib.Path);a=p.parse_args();build(a.m29.resolve(),a.rig.resolve(),a.out)
