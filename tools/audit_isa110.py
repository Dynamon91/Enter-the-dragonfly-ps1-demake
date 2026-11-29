"""Reject non-MIPS-I instructions in native .text (except the used PS1 GTE subset).
ELF32 little-endian only. This verifies encodings, not behavior of every path.
"""
import pathlib,struct,sys
SPECIAL={0,2,3,4,6,7,8,9,12,13,16,17,18,19,24,25,26,27,32,33,34,35,36,37,38,39,42,43}
OPS={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,18,32,33,34,35,36,37,38,40,41,42,43,46,50,58}
def audit(p):
    b=pathlib.Path(p).read_bytes()
    if b[:7]!=b'\x7fELF\x01\x01\x01' or struct.unpack_from('<H',b,18)[0]!=8:raise ValueError('not MIPS little-endian ELF32')
    shoff=struct.unpack_from('<I',b,32)[0];entsize,count,strings=struct.unpack_from('<HHH',b,46)
    if entsize!=40 or strings>=count or shoff+count*entsize>len(b):raise ValueError('bad section table')
    sections=[struct.unpack_from('<10I',b,shoff+i*entsize) for i in range(count)];checked=0
    for sec in sections:
        _,typ,flags,addr,off,size,*_=sec
        if typ!=1 or not flags&4:continue
        if size%4 or off+size>len(b):raise ValueError('bad executable section')
        for i in range(0,size,4):
            w=struct.unpack_from('<I',b,off+i)[0];op=w>>26;s=w>>21&31;t=w>>16&31
            ok=op in OPS and (op!=0 or w&63 in SPECIAL) and (op!=1 or t in (0,1,16,17)) and (op!=16 or s in (0,4) or w==0x42000010) and (op!=18 or s in (0,2,4,6) or w==0x4a180001)
            if not ok:raise ValueError(f'{p}: unsupported ISA word {w:08x} at {addr+i:08x}')
            checked+=1
    if not checked:raise ValueError('no executable instructions')
    return checked
if __name__=='__main__':
    for p in sys.argv[1:]: print(p,audit(p),'instruction words checked')
