"""Run linked MIPS trampoline instructions, with ABI-clobbering C call stubs.
The C snapshot implementation is independently tested against actual reward tables.
"""
import sys,struct,pathlib,random
from test_hook105 import cooked,word,jmp,PATCHES,patch,directory

def run(mem,entry,resume,button_off,displaced_off,keys,initial,pend,cache,world,health):
    r=initial.copy();fp=r[30];sp=r[29];ptr=0x80100000; hi=0xaabbccdd;lo=0x12345678
    target0=jmp(mem[jmp(mem[entry],entry)],jmp(mem[entry],entry));first=target0
    # First two instructions load pending106; derive absolute address from binary.
    w=mem[first+4];imm=w&65535;pending=((mem[first]&65535)<<16)+(imm if imm<32768 else imm-65536)
    data={fp+button_off:keys,fp+displaced_off:ptr,ptr:cache,pending:pend,(0x8018f6b8,0x8017b9f0)[world]:health};pc=entry;target=None;load=None;steps=0;calls=[]
    # Find the three JALs before the original resume jump. Stub only those targets.
    end=next(a for a in range(first,first+0x300,4) if mem[a]>>26==2 and jmp(mem[a],a)==resume)
    callsites=[a for a in range(first,end,4) if mem[a]>>26==3];assert len(callsites)==3
    funcs={jmp(mem[a],a):i for i,a in enumerate(callsites)}
    while pc not in (resume,0x801e0010):
        if pc in funcs:
            kind=funcs[pc];assert r[4]==world and target is None and load is None;calls.append(kind)
            if kind==0:data[pending]=0
            for i in [1,2,3,*range(4,16),24,25,26,27]:r[i]=0xdead0000+i
            hi=lo=0xbad;pc=r[31];continue
        w=mem[pc];op=w>>26;rs=(w>>21)&31;rt=(w>>16)&31;rd=(w>>11)&31;imm=w&65535;sign=imm if imm<32768 else imm-65536
        branch=None;nextload=None;write=None
        if w==0:pass
        elif op in (2,3):
            branch=jmp(w,pc)
            if op==3:write=(31,pc+8)
        elif op in (4,5):branch=pc+4+4*sign if (r[rs]==r[rt])==(op==4) else pc+8
        elif op==9:write=(rt,(r[rs]+sign)&0xffffffff)
        elif op==12:write=(rt,r[rs]&imm)
        elif op==15:write=(rt,imm<<16)
        elif op==35:nextload=(rt,data[(r[rs]+sign)&0xffffffff])
        elif op==43:data[(r[rs]+sign)&0xffffffff]=r[rt]
        elif op==0 and (w&63)==16:write=(rd,hi)
        elif op==0 and (w&63)==18:write=(rd,lo)
        elif op==0 and (w&63)==17:hi=r[rs]
        elif op==0 and (w&63)==19:lo=r[rs]
        else:raise AssertionError(hex(w))
        if load:r[load[0]]=load[1]
        if write:r[write[0]]=write[1]
        r[0]=0;load=nextload;pc=target if target is not None else pc+4;target=branch;steps+=1;assert steps<150
    assert load is None and target is None
    chord=(keys&9)==9
    death=not chord and cache and health==0
    assert pc==(0x801e0010 if chord or death else resume)
    assert calls==([0] if pend and cache else [])+([1] if chord and cache else [2] if death else [])
    if not chord and not death:
        for reg in range(32):
            if reg not in (26,27):assert r[reg]==(ptr if reg==1 else initial[reg]),(world,keys,reg)
        assert (hi,lo)==(0xaabbccdd,0x12345678) and r[29]==sp
    return len(calls)

def test(original,updated):
    old=cooked(original);new=cooked(updated);od,_=directory(old);nd,_=directory(new)
    l,s,*_=nd[b'ETDLOAD.EXE;1'];resident=new[l*2048+2048:l*2048+s];mem0={0x801e0000+i:word(resident,i) for i in range(0,len(resident),4)}
    cases=extra=0
    for i,(name,(_,addr,_,vec)) in enumerate(PATCHES.items()):
        l,s,*_=od[name];oldexe=old[l*2048:l*2048+s];newexe=new[l*2048:l*2048+s];assert newexe==patch(name,oldexe)
        off=2048+addr-0x80010000;mem=mem0|{addr:word(newexe,off),addr+4:0};assert jmp(mem[addr],addr)==vec
        rng=random.Random(106+i);initial=[0]+[rng.getrandbits(32) for _ in range(31)];initial[30]=0x801ff000;initial[29]=0x801fe800
        def one(k,p,c,h):return run(mem,addr,addr+8,(0x1c4,0x1fc)[i],(0x104,0xfc)[i],k,initial,p,c,i,h)
        for k in range(65536):one(k,0,1,3);cases+=1
        for p in (0,i+1):
            for c in (0,1):
                for h in range(4):
                    for k in (0,1,8,9,0x4000,0xffff,0x8009,0x8000):one(k,p,c,h);extra+=1
    print(f'{cases} normal controller paths and {extra} health / first-entry / empty-cache paths passed linked MIPS trampoline interpreter; C calls stubbed with caller-register clobber')
if __name__=='__main__':test(*map(pathlib.Path,sys.argv[1:]))
