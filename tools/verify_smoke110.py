"""Validate actual native SIO journal writes after the offline smoke run."""
import pathlib,struct,sys,zlib,json

def verify(before,after):
    a=pathlib.Path(before).read_bytes();b=pathlib.Path(after).read_bytes()
    if len(a)!=131072 or len(b)!=len(a):raise ValueError('card length')
    changed=[i for i in range(1024) if a[i*128:(i+1)*128]!=b[i*128:(i+1)*128]]
    if changed!=[67,68]:raise ValueError(f'unexpected writes {changed}')
    records=[]
    for f in changed:
        p=b[128*f:128*(f+1)];magic,generation=struct.unpack_from('<II',p)
        if magic!=0x37304445 or generation!=f-66 or p[8]!=generation*2-1 or p[9]!=generation-1 or p[10]!=p[8] or zlib.crc32(p[:124])!=struct.unpack_from('<I',p,124)[0]:raise ValueError('invalid native journal')
        bits=[(p[12+i//8]>>(i%8))&1 for i in range(625)]
        records.append({'frame':f,'generation':generation,'world':p[9],'present':p[8],'visited':p[10],'hub_flags':sum(bits[:317]),'dojo_flags':sum(bits[317:]),'hub_bitmap':bits[:317]})
    if not records[0]['hub_flags'] or records[0]['hub_bitmap']!=records[1]['hub_bitmap']:raise ValueError('hub reward not retained')
    for r in records:del r['hub_bitmap']
    return {'changed_frames':changed,'unchanged_frames':1022,'records':records,'native_reward_persistence':True}
if __name__=='__main__':print(json.dumps(verify(*sys.argv[1:]),indent=2))
