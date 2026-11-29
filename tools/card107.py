"""Generate a NEW dedicated 128 KiB development memory card (never modify an existing card)."""
import pathlib, struct, zlib, sys

def create(path):
    b=bytearray(131072)
    def frame(f, data):b[f*128:(f+1)*128]=data
    for f in range(36):
        p=bytearray(128)
        if f==0:p[:2]=b'MC'
        elif f==1:p[0]=0x51;p[5]=0x20;p[8:10]=b'\xff\xff';p[10:26]=b'ETD107-DEDICATED'
        elif f<=15:p[0]=0xa0;p[8:10]=b'\xff\xff'
        else:p[:4]=b'\xff'*4
        for x in p[:127]:p[127]^=x
        frame(f,p)
    for f in range(36,63):frame(f,b'\xff'*128)
    frame(63,b[:128]);p=bytearray(128);p[:4]=b'SC\x11\x01';p[4:4+len('ETD DEVELOPMENT SAVE')]='ETD DEVELOPMENT SAVE'.encode();struct.pack_into('<HHH',p,96,0,0x7c1f,0x03ff);frame(64,p)
    p=bytearray(128)
    for y in range(16):
        for x in range(16):
            v=1 if 2<=x<=13 and 2<=y<=13 else 0
            if x in (6,7,8,9) and 4<=y<=11:v=2
            p[y*8+x//2]|=v<<(4*(x%2))
    frame(65,p);p=bytearray(128);struct.pack_into('<II',p,0,0x106107a9,0x44524143);struct.pack_into('<I',p,124,zlib.crc32(p[:124]));frame(66,p)
    with pathlib.Path(path).open('xb') as f:f.write(b)
if __name__=='__main__':create(sys.argv[1])
