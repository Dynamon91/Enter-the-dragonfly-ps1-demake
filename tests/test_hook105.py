"""Execute the actual patched MIPS hook words in a limited delay-slot interpreter.
Not a PS1 emulator; only instructions in the two trampolines are supported.
"""
import sys,struct,pathlib,random
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[1]/'tools'))
from patch105 import PATCHES,patch
from build104 import directory

def cooked(path):
    raw=path.read_bytes();return b''.join(raw[i+24:i+2072] for i in range(0,len(raw),2352))
def word(buf,offset):return struct.unpack_from('<I',buf,offset)[0]
def jmp(w,pc):return ((pc+4)&0xf0000000)|((w&0x3ffffff)<<2)
def run(mem,entry,resume,button_off,displaced_off,keys,initial):
    r=initial.copy();fp=r[30];data={fp+button_off:keys,fp+displaced_off:0x12345678};pc=entry;target=None;load=None;steps=0
    while pc not in (resume,0x801e0010):
        w=mem[pc];op=w>>26;rs=(w>>21)&31;rt=(w>>16)&31;imm=w&65535;sign=imm if imm<32768 else imm-65536
        branch=None;nextload=None;write=None
        if w==0:pass
        elif op==2:branch=jmp(w,pc)
        elif op==5:branch=pc+4+4*sign if r[rs]!=r[rt] else pc+8
        elif op==9:write=(rt,(r[rs]+sign)&0xffffffff)
        elif op==12:write=(rt,r[rs]&imm)
        elif op==35:nextload=(rt,data[(r[rs]+sign)&0xffffffff])
        else:raise AssertionError(hex(w))
        if load:r[load[0]]=load[1]
        if write:r[write[0]]=write[1]
        r[0]=0;load=nextload;pc=target if target is not None else pc+4;target=branch;steps+=1;assert steps<20
    assert load is None and target is None
    return pc,r

def test(original,updated):
    old=cooked(original);new=cooked(updated);od,_=directory(old);nd,_=directory(new)
    l,s,*_=nd[b'ETDLOAD.EXE;1'];resident=new[l*2048+2048:l*2048+s];mem0={0x801e0000+i:word(resident,i) for i in range(0,0xe0,4)}
    cases=0;returns=0
    for i,(name,(_,addr,_,vec)) in enumerate(PATCHES.items()):
        l,s,*_=od[name];oldexe=old[l*2048:l*2048+s];newexe=new[l*2048:l*2048+s];assert newexe==patch(name,oldexe)
        off=2048+addr-0x80010000;assert sum(a!=b for a,b in zip(oldexe,newexe))<=4;assert word(newexe,off+4)==0
        mem=mem0|{addr:word(newexe,off),addr+4:0};assert jmp(mem[addr],addr)==vec
        rng=random.Random(105+i);initial=[0]+[rng.getrandbits(32) for _ in range(31)];initial[30]=0x801ff000
        for keys in range(65536):
            pc,r=run(mem,addr,addr+8,(0x1c4,0x1fc)[i],(0x104,0xfc)[i],keys,initial);chord=(keys&9)==9
            assert pc==(0x801e0010 if chord else addr+8)
            for reg in range(32):
                if reg in (26,27):continue
                assert r[reg]==(0x12345678 if reg==1 and not chord else initial[reg]),(i,keys,reg)
            cases+=1;returns+=chord
        for bad in (oldexe[:-1],bytes([oldexe[0]^1])+oldexe[1:],newexe):
            try:patch(name,bad)
            except ValueError:pass
            else:raise AssertionError('unrecognized executable accepted')
    for name,(l,s,*_) in od.items():
        if name in (b'\0',b'\1',b'SYSTEM.CNF;1') or name in PATCHES:continue
        assert nd[name][:2]==(l,s) and new[l*2048:l*2048+s]==old[l*2048:l*2048+s]
    print(f'{cases} actual MIPS hook input cases; {returns} chord returns; all nonreserved registers preserved except original displaced load; six invalid patch inputs rejected')
if __name__=='__main__':test(*map(pathlib.Path,sys.argv[1:]))
