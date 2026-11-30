"""Asset-independent regression for M116 selector and conservative culler.
Exercises the exact production headers with bounded synthetic inputs; it is not
an original-bank, emulator, frame-rate, or full-game verification test.
"""
import ctypes as C
import math, os, pathlib, random, struct, subprocess, tempfile, unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]
N, CAP, SIZE, MAGIC = 174, 16, 16 + 174 * 60, 0x49445445
C_SRC = r"""
#include <stdint.h>
typedef uint8_t U8; typedef uint32_t U32; typedef int16_t s16;
typedef struct {int x,y,z;U32 screen;int u,v;} Point;
#define CAP18 16
#define RADIUS18 1536
#define ANCHOR18 512
#define BLOCKS18 174
#define CACHE_BYTES18 65536
#define ARENA22 (536*1024)
static U32 rd18(const U8*p){return (U32)p[0]|(U32)p[1]<<8|(U32)p[2]<<16|(U32)p[3]<<24;}
static int s18(const U8*p){return (int16_t)((U32)p[0]|(U32)p[1]<<8);}
static int anchor18(int x){return (x>=0?x/512:-((-x+511)/512))*512+256;}
#include "select116.h"
#include "frustum07.h"
#include "visibility09.h"
#include "visibility116.h"
int probe_select(const U8*i,U32 n,int x,int z,int*o){return select116(i,n,x,z,o);}
int probe_visible(const U8*b,const U32*m,int x,int y,int z,int sn,int cs){return visible116(b,m,x,y,z,sn,cs);}
int probe_mask(int x,int y,int z,int cx,int cy,int cz,int sn,int cs){Point p=camera_space(x,y,z,cx,cy,cz,sn,cs);int m=0;for(int j=0;j<5;j++)if(clipdist(p,j)<-1024)m|=1<<j;return m;}
"""

def put(b, i, minx, maxx, minz, maxz, size=64):
    o=16+i*60
    struct.pack_into("<I",b,o+8,size)
    for off,v in ((28,maxx),(36,maxz),(40,minx),(48,minz)):
        struct.pack_into("<i",b,o+off,v)

def index():
    b=bytearray(SIZE)
    for off,v in ((0,MAGIC),(8,N),(12,4096)): struct.pack_into("<I",b,off,v)
    for i in range(N): put(b,i,50000,50001,50000,50001)
    return b

def sel(lib,b,x=0,z=0):
    p=C.create_string_buffer(bytes(b)); out=(C.c_int*CAP)()
    n=lib.probe_select(C.cast(p,C.POINTER(C.c_uint8)),len(b),x,z,out)
    return n,list(out[:max(0,n)])

def to_world(x,y,z,sn,cs):
    b=(-1401*y+3849*z)/4096
    return (round((cs*x+sn*b)/4096), round((3849*y+1401*z)/4096),
            round((-sn*x+cs*b)/4096))

class M117(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp=tempfile.TemporaryDirectory(prefix="etd-m117-")
        c=pathlib.Path(cls.tmp.name)/"host.c"; so=pathlib.Path(cls.tmp.name)/"host.so"
        c.write_text(C_SRC)
        san=os.environ.get("ETD_SANITIZERS","undefined")
        flags=[] if san.lower() in ("","none","off") else ["-fsanitize="+san,"-fno-sanitize-recover=all"]
        subprocess.run(["cc","-std=c99","-O2",*flags,"-shared","-fPIC","-I",str(ROOT/"src"),str(c),"-o",str(so)],check=True,capture_output=True,text=True)
        cls.lib=C.CDLL(str(so))
        cls.lib.probe_select.argtypes=[C.POINTER(C.c_uint8),C.c_uint32,C.c_int,C.c_int,C.POINTER(C.c_int)]
        cls.lib.probe_select.restype=C.c_int
        cls.lib.probe_visible.argtypes=[C.POINTER(C.c_uint8),C.POINTER(C.c_uint32)]+[C.c_int]*5
        cls.lib.probe_visible.restype=C.c_int
        cls.lib.probe_mask.argtypes=[C.c_int]*8; cls.lib.probe_mask.restype=C.c_int
    @classmethod
    def tearDownClass(cls): cls.tmp.cleanup()

    def visible(self,bounds,camera=(0,0,0),heading=0):
        b=bytearray(64)
        for off,v in zip((40,42,44,46,48,50),(bounds[0],bounds[2],bounds[4],bounds[1],bounds[3],bounds[5])):
            struct.pack_into("<h",b,off,v)
        bp=C.create_string_buffer(bytes(b)); m=(C.c_uint32*7)()
        a=heading*2*math.pi/64; sn,cs=round(math.sin(a)*4096),round(math.cos(a)*4096)
        result=self.lib.probe_visible(C.cast(bp,C.POINTER(C.c_uint8)),m,*camera,sn,cs)
        return result,sn,cs

    def test_bad_headers_nulls_bounds_and_empty(self):
        good=index()
        for off,v in ((0,0),(8,N-1),(12,2048)):
            b=bytearray(good); struct.pack_into("<I",b,off,v); self.assertEqual(sel(self.lib,b)[0],-1)
        self.assertEqual(sel(self.lib,good[:-1])[0],-1)
        self.assertEqual(sel(self.lib,good,200001,0)[0],-1)
        self.assertEqual(sel(self.lib,good,0,-200001)[0],-1)
        out=(C.c_int*CAP)(); self.assertEqual(self.lib.probe_select(None,len(good),0,0,out),-1)
        p=C.create_string_buffer(bytes(good))
        self.assertEqual(self.lib.probe_select(C.cast(p,C.POINTER(C.c_uint8)),len(good),0,0,None),-1)
        self.assertEqual(sel(self.lib,good)[0],-1)

    def test_slot_cap_fallback_keeps_near_blocks(self):
        b=index()
        for i in range(16): put(b,i,240+i,260+i,250,262)
        put(b,16,2700,2710,250,262)
        self.assertEqual(sel(self.lib,b),(16,list(range(16))))

    def test_byte_budget_fallback_keeps_near_blocks(self):
        b=index()
        for i in range(8): put(b,i,240+i,260+i,250,262,65536)
        put(b,8,2700,2710,250,262,24577)
        self.assertEqual(sel(self.lib,b),(8,list(range(8))))

    def test_exact_resident_budget_is_accepted(self):
        b=index()
        for i in range(8): put(b,i,240+i,260+i,250,262,65536)
        put(b,8,2700,2710,250,262,24576)
        self.assertEqual(sel(self.lib,b),(9,list(range(9))))

    def test_invalid_candidate_sizes_fail_closed(self):
        for size in (63,65537):
            b=index(); put(b,0,250,260,250,260,size)
            self.assertEqual(sel(self.lib,b)[0],-1)

    def test_inclusive_bounds_and_stable_order(self):
        b=index(); a=256
        put(b,7,a+2560,a+2560,a,a+1); put(b,2,a-1,a+1,a-1,a+1)
        self.assertEqual(sel(self.lib,b),(2,[2,7]))
        b=index(); put(b,0,a+2561,a+2561,a,a+1)
        self.assertEqual(sel(self.lib,b)[0],-1)

    def test_coordinate_limits_are_inclusive(self):
        for x in (-200000,200000):
            b=index(); a=(x//512)*512+256; put(b,0,a-4,a+4,250,262)
            self.assertEqual(sel(self.lib,b,x,0)[0],1)

    def test_all_five_clip_planes_reject_outside_boxes(self):
        for x,y,z,plane in ((0,0,-1000,0),(-10000,0,10000,1),(10000,0,10000,2),(0,-10000,10000,3),(0,10000,10000,4)):
            wx,wy,wz=to_world(x,y,z,0,4096)
            mask=self.lib.probe_mask(wx,wy,wz,0,0,0,0,4096)
            self.assertTrue(mask&(1<<plane),(plane,mask))
            self.assertEqual(self.visible((wx-2,wx+2,wy-2,wy+2,wz-2,wz+2))[0],0)

    def test_inside_box_is_not_culled(self):
        x,y,z=to_world(0,0,2000,0,4096)
        self.assertEqual(self.visible((x-8,x+8,y-8,y+8,z-8,z+8))[0],1)

    def test_randomized_aabbs_have_no_sampled_false_negatives(self):
        r=random.Random(117); seen=set(); visible=culled=0
        for _ in range(30000):
            h=r.randrange(64); seen.add(h); a=h*2*math.pi/64
            sn,cs=round(math.sin(a)*4096),round(math.cos(a)*4096)
            cam=tuple(r.randint(-4000,4000) for _ in range(3))
            if r.randrange(5)<3:
                d=r.randint(300,10000); x=r.randint(-d//3,d//3); y=r.randint(-d//4,d//4)
            else:
                d=r.randint(-10000,10000); x=r.randint(-12000,12000); y=r.randint(-10000,10000)
            wx,wy,wz=to_world(x,y,d,sn,cs); wx+=cam[0]; wy+=cam[1]; wz+=cam[2]
            half=[r.randint(0,80) for _ in range(3)]
            b=(wx-half[0],wx+half[0],wy-half[1],wy+half[1],wz-half[2],wz+half[2])
            if any(v < -32768 or v > 32767 for v in b): continue
            result,_,_=self.visible(b,cam,h)
            pts=[(r.randint(b[0],b[1]),r.randint(b[2],b[3]),r.randint(b[4],b[5])) for _ in range(4)]
            pts += [(px,py,pz) for px in (b[0],b[1]) for py in (b[2],b[3]) for pz in (b[4],b[5])]
            inside=False
            for px,py,pz in pts:
                if self.lib.probe_mask(px,py,pz,*cam,sn,cs)==0: inside=True; visible+=1
            if inside: self.assertEqual(result,1,(b,cam,h))
            elif result==0: culled+=1
        self.assertEqual(len(seen),64); self.assertGreater(visible,1000); self.assertGreater(culled,1000)
        print(f"M117 culling: 30,000 AABBs; {visible} visible samples; {culled} safely culled boxes; all 64 headings/five planes")

if __name__ == "__main__": unittest.main(verbosity=2)
