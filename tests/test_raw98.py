"""Cross-check the C encoder against the historical Python Mode2 algorithm."""
import importlib.util, pathlib, random, struct, subprocess, tempfile, os
ROOT=pathlib.Path(__file__).resolve().parents[1]
# Reference follows tools/disc07.py; kept standalone for distribution.
F=[(i<<1)^(0x11d if i&128 else 0) for i in range(256)];B=[0]*256
for i in range(256):B[i^F[i]]=i
def edc(p):
    x=0
    for b in p:
        x^=b
        for _ in range(8):x=(x>>1)^(0xd8018001 if x&1 else 0)
    return x
def ecc(src,major,minor,mult,inc):
    size=major*minor;out=bytearray(major*2)
    for m in range(major):
        idx=(m>>1)*mult+(m&1);a=b=0
        for _ in range(minor):
            x=src[idx];idx=(idx+inc)%size;a^=x;b^=x;a=F[a]
        a=B[F[a]^b];out[m]=a;out[m+major]=a^b
    return out
def bcd(x):return ((x//10)<<4)|(x%10)
def reference(lba,data):
    b=bytearray(2352);b[:12]=b'\0'+b'\xff'*10+b'\0';t=lba+150
    b[16:24]=b'\0\0\x08\0'*2;b[24:2072]=data
    b[2072:2076]=struct.pack('<I',edc(b[16:2072]));b[2076:2248]=ecc(b[12:2076],86,24,2,86);b[2248:2352]=ecc(b[12:2248],52,43,86,88)
    b[12:16]=bytes([bcd(t//4500),bcd(t//75%60),bcd(t%75),2]);return b
def call(args,ok=True):
    r=subprocess.run([str(x) for x in args],capture_output=True,text=True)
    assert (r.returncode==0)==ok,(args,r.stdout,r.stderr)
with tempfile.TemporaryDirectory() as tmp:
    t=pathlib.Path(tmp);enc=t/'raw98';subprocess.run([os.environ.get('CC','cc'),'-std=c11','-O2','-fsanitize=undefined','-fno-sanitize-recover=all',str(ROOT/'tools/raw98.c'),'-o',str(enc)],check=True)
    rng=random.Random(98);iso=t/'test.iso';raw=t/'test.bin'
    # Includes frame, second and minute boundaries (LBA 4350).
    payload=bytes(2048)+bytes([255])*2048+rng.randbytes(2048*4400)
    iso.write_bytes(payload);call([enc,'encode',iso,raw]);call([enc,'verify',iso,raw]);data=raw.read_bytes()
    indices=sorted(set(range(0,4402,11))|{0,1,74,75,149,150,4349,4350,4351,4401})
    for i in indices: assert data[i*2352:(i+1)*2352]==reference(i,payload[i*2048:(i+1)*2048]),i
    # Corrupt one byte in each sector field. Reject truncation, trailing bytes and partial ISO.
    bad=t/'bad.bin';lba=17
    for pos in (0,1,11,12,13,14,15,16,18,20,22,24,2071,2072,2075,2076,2247,2248,2351):
        altered=bytearray(data);altered[lba*2352+pos]^=1;bad.write_bytes(altered);call([enc,'verify',iso,bad],False)
    for altered in (data[:-1],data+b'\0'):
        bad.write_bytes(altered);call([enc,'verify',iso,bad],False)
    empty=t/'empty.iso';empty.write_bytes(b'');out=t/'bad-output.bin';call([enc,'encode',empty,out],False);assert not out.exists()
    partial=t/'partial.iso';partial.write_bytes(b'\0'*2049);call([enc,'encode',partial,out],False);assert not out.exists()
    call([enc,'encode',iso,raw],False);assert raw.read_bytes()==data
    print(f'4402 encoded sectors verified; {len(indices)} sectors independently compared; 19 field corruptions, 2 raw-length faults, 2 invalid cooked inputs and overwrite prevention passed')
