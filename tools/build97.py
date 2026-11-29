#!/usr/bin/env python3
"""Build a resident PS-X EXE; optionally pack ten supplied virtual ISO volumes.
Diagnostic mode contains no level data and never creates a campaign disc.
"""
import argparse, pathlib, shutil, struct, subprocess, zlib
ROOT=pathlib.Path(__file__).resolve().parents[1]
SECTOR=2048
BASE=128
LOAD=0x801e0000
LIMIT=0x801ea000

def both(n): return struct.pack('<I',n)+struct.pack('>I',n)
def both16(n): return struct.pack('<H',n)+struct.pack('>H',n)
def read32(p,off):
 a,b=struct.unpack_from('<I',p,off)[0],struct.unpack_from('>I',p,off+4)[0]
 if a!=b: raise ValueError('inconsistent ISO dual endian field')
 return a

def inspect(data,boot):
 if len(data)%SECTOR or len(data)<18*SECTOR: raise ValueError('invalid ISO length')
 p=data[16*SECTOR:17*SECTOR]; sectors=len(data)//SECTOR
 if p[:7]!=b'\x01CD001\x01' or read32(p,80)!=sectors or p[128:132]!=both16(SECTOR): raise ValueError('invalid PVD')
 r=p[156:]; root,size=read32(r,2),read32(r,10)
 if r[0]<34 or r[1] or r[25]!=2 or r[26] or r[27] or not size or size>64*SECTOR or root>=sectors or root*SECTOR+size>len(data): raise ValueError('invalid root')
 found=[]
 for start in range(0,size,SECTOR):
  page=data[root*SECTOR+start:root*SECTOR+min(size,start+SECTOR)]; off=0
  while off<len(page) and page[off]:
   n=page[off]; r=page[off:off+n]
   if n<34 or n%2 or len(r)!=n or not r[32] or r[32]>n-33 or r[1] or r[26] or r[27] or r[25]&128: raise ValueError('invalid directory entry')
   l,s=read32(r,2),read32(r,10)
   if not s or l>=sectors or l*SECTOR+s>len(data): raise ValueError('invalid extent')
   if r[33:33+r[32]]==boot:
    if r[25]: raise ValueError('boot must be a regular file')
    found.append((l,s))
   off+=n
 if len(found)!=1: raise ValueError('missing/duplicate executable')
 l,s=found[0]; exe=data[l*SECTOR:l*SECTOR+s]
 if s<4096 or s%SECTOR or exe[:8]!=b'PS-X EXE' or struct.unpack_from('<IIII',exe,16)!=(0x80010000,0,0x80010000,s-SECTOR) or s-SECTOR>LOAD-0x80010000 or struct.unpack_from('<I',exe,48)[0]!=0x801fff00: raise ValueError('incompatible overlay EXE')
 return sectors,zlib.crc32(exe)

def build(out,volumes):
 out.mkdir(parents=True,exist_ok=True); rows=[]; images=[]; cursor=BASE
 if volumes:
  for spec in volumes:
   path,boot=spec.rsplit('=',1); name=boot.encode('ascii')
   if not 0<len(name)<32 or any(c not in b'ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.;' for c in name): raise ValueError('invalid boot name')
   data=pathlib.Path(path).read_bytes(); sectors,crc=inspect(data,name); rows.append((cursor,sectors,crc,boot)); images.append(data);cursor+=sectors
  if cursor>449850: raise ValueError('disc exceeds controller limit')
 else: rows=[(0,0,0,'')]*10
 (out/'volume97_data.h').write_text('#define DISC97_SECTORS %du\nstatic const Volume78 volume97[10]={\n'%cursor+''.join('{%du,%du,0x%08xu,"%s"},\n'%r for r in rows)+'};\n')
 flags=['--target=mipsel-none-elf','-march=mips1','-mabi=32','-msoft-float','-mno-abicalls','-fno-pic','-G0','-ffreestanding','-fno-builtin','-O2','-I'+str(ROOT/'src'),'-I'+str(out)]
 objs=[]
 for name in ('loader72.s','cd17.c','loader_transfer96.c','selector97.c'):
  obj=out/(name+'.o'); subprocess.run(['clang',*flags,'-c',str(ROOT/'src'/name),'-o',str(obj)],check=True);objs.append(str(obj))
 elf=out/'selector.elf'; subprocess.run(['ld.lld','-m','elf32ltsmip','-T',str(ROOT/'src/loader72.ld'),*objs,'-o',str(elf)],check=True)
 raw=out/'selector.payload';subprocess.run(['llvm-objcopy','-O','binary',str(elf),str(raw)],check=True)
 payload=raw.read_bytes();payload+=bytes(-len(payload)%SECTOR)
 if len(payload)>LIMIT-LOAD: raise ValueError('resident payload too large')
 head=bytearray(SECTOR);head[:8]=b'PS-X EXE';struct.pack_into('<IIII',head,16,LOAD,0,LOAD,len(payload));struct.pack_into('<II',head,48,0x801fff00,0)
 exe=head+payload;(out/'ETDLOAD.EXE').write_bytes(exe)
 print(f'Linked resident PS-X EXE: {len(exe)} bytes (padded payload {len(payload)}); {sum(bool(x[1]) for x in rows)}/10 supplied volumes')
 if volumes: pack(out/'ETD_CLASSIC97.iso',exe,images,cursor)

def entry(lba,size,name,flags=0):
 n=33+len(name)+(len(name)%2==0); r=bytearray(n);r[0]=n;r[2:10]=both(lba);r[10:18]=both(size);r[18:25]=bytes((96,1,1,0,0,0,0));r[25]=flags;r[28:32]=both16(1);r[32]=len(name);r[33:33+len(name)]=name;return r

def pack(path,exe,images,total):
 cnf=b'BOOT = cdrom:\\ETDLOAD.EXE;1\r\nTCB = 4\r\nEVENT = 10\r\nSTACK = 801fff00\r\n';prefix=bytearray(BASE*SECTOR)
 def put(lba,data): prefix[lba*SECTOR:lba*SECTOR+len(data)]=data
 p=bytearray(SECTOR);p[:7]=b'\x01CD001\x01';p[8:40]=b'PLAYSTATION'.ljust(32);p[40:72]=b'ETD_CLASSIC97'.ljust(32);p[80:88]=both(total);p[120:124]=both16(1);p[124:128]=both16(1);p[128:132]=both16(SECTOR);p[132:140]=both(10);struct.pack_into('<I',p,140,18);struct.pack_into('>I',p,148,19);p[156:190]=entry(20,SECTOR,b'\0',2);p[881]=1;put(16,p)
 end=bytearray(SECTOR);end[:7]=b'\xffCD001\x01';put(17,end)
 put(18,b'\x01\0'+struct.pack('<IH',20,1)+b'\0\0');put(19,b'\x01\0'+struct.pack('>IH',20,1)+b'\0\0')
 put(20,entry(20,SECTOR,b'\0',2)+entry(20,SECTOR,b'\1',2)+entry(21,len(cnf),b'SYSTEM.CNF;1')+entry(22,len(exe),b'ETDLOAD.EXE;1'));put(21,cnf)
 if 22*SECTOR+len(exe)>len(prefix): raise ValueError('boot prefix overflow')
 put(22,exe)
 with path.open('wb') as f:
  f.write(prefix)
  for image in images:f.write(image)
 assert path.stat().st_size==total*SECTOR
 print('Cooked logical ISO written; raw Mode2 encoding and emulator validation remain separate:',path)
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('out',type=pathlib.Path);p.add_argument('--volume',action='append',default=[],help='ISO=BOOT.EXE;1 in canonical world order (10 required)');p.add_argument('--diagnostic',action='store_true');a=p.parse_args()
 if (a.diagnostic and a.volume) or (not a.diagnostic and len(a.volume)!=10):p.error('provide exactly ten volumes or --diagnostic')
 build(a.out.resolve(),a.volume)
