"""Synthetic volumes validate packaging only; never distributed as gameplay."""
import importlib.util, pathlib, struct, tempfile, hashlib
P=pathlib.Path(__file__).resolve().parents[1]
s=importlib.util.spec_from_file_location('build97',P/'tools/build97.py');m=importlib.util.module_from_spec(s);s.loader.exec_module(m)
with tempfile.TemporaryDirectory() as t:
 t=pathlib.Path(t); specs=[]; inputs=[]
 for i in range(10):
  p=t/f'w{i}.iso'; exe=bytearray(4096);exe[:8]=b'PS-X EXE';struct.pack_into('<IIII',exe,16,0x80010000,0,0x80010000,2048);struct.pack_into('<I',exe,48,0x801fff00);exe[2048:]=bytes([i])*2048
  m.pack(p,exe,[],128);inputs.append(p.read_bytes());specs.append(str(p)+'=ETDLOAD.EXE;1');assert m.inspect(inputs[-1],b'ETDLOAD.EXE;1')[0]==128
  for pos in (16*2048,16*2048+84,22*2048,22*2048+16):
   broken=bytearray(inputs[-1]);broken[pos]^=1
   try:m.inspect(broken,b'ETDLOAD.EXE;1')
   except ValueError:pass
   else:raise AssertionError('malformed volume accepted')
 m.build(t/'one',specs);m.build(t/'two',specs);a=(t/'one/ETD_CLASSIC97.iso').read_bytes();b=(t/'two/ETD_CLASSIC97.iso').read_bytes();assert a==b
 for i,data in enumerate(inputs):assert a[(128+i*128)*2048:(128+(i+1)*128)*2048]==data
 print('Ten synthetic volume extents preserved byte-for-byte; 40 invalid headers rejected; deterministic full logical image packaging verified',hashlib.sha256(a).hexdigest())
