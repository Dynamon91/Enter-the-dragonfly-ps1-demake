import sys, pathlib, tempfile, subprocess
from build115 import FLAGS, ROOT, exe
m29=pathlib.Path(sys.argv[1]).resolve();out=pathlib.Path(sys.argv[2]).resolve()
with tempfile.TemporaryDirectory() as d:
    t=pathlib.Path(d);objs=[]
    for s in (m29/'src/dynamic13_start.s',ROOT/'tests/probe115.c',ROOT/'src/gte115.s'):
        obj=t/(s.stem+'.o');subprocess.run(['clang',*FLAGS,'-I'+str(ROOT/'src'),'-c',str(s),'-o',str(obj)],check=True);objs.append(str(obj))
    e=t/'probe.elf';p=t/'probe.payload';subprocess.run(['ld.lld','-m','elf32ltsmip','-T',str(m29/'src/dynamic13.ld'),*objs,'-o',str(e)],check=True);subprocess.run(['llvm-objcopy','-O','binary',str(e),str(p)],check=True);out.write_bytes(exe(p.read_bytes(),0x80010000))
