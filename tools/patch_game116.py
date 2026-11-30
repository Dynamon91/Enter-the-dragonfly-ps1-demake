"""Expand actual resident terrain safely; no change to source banks or camera pose."""
from patch_game115 import patch as previous

def cache_patch(s):
    start=s.index('int cache18_select(');end=s.index('static U32 blocksize22',start)
    s=s[:start]+'#include "select116.h"\nint cache18_select(const U8*idx,U32 len,int x,int z,int*out){return select116(idx,len,x,z,out);}\n'+s[end:]
    a='int qx=x-(int)m[4],qz=z-(int)m[6];for(U32 i=0;i<m[2];i++,p+=24){'
    b='int qx=x-(int)m[4],qz=z-(int)m[6];const U8*h=c->bytes[k];if(qx<s18(h+40)||qx>s18(h+46)||qz<s18(h+44)||qz>s18(h+50))continue;for(U32 i=0;i<m[2];i++,p+=24){int x0=s18(p),x1=s18(p+6),x2=s18(p+12),z0=s18(p+4),z1=s18(p+10),z2=s18(p+16);if((qx<x0&&qx<x1&&qx<x2)||(qx>x0&&qx>x1&&qx>x2)||(qz<z0&&qz<z1&&qz<z2)||(qz>z0&&qz>z1&&qz>z2))continue;'
    assert s.count(a)==1;s=s.replace(a,b);return s

def patch(s,w):
    s=previous(s,w)
    assert s.count('#include "visibility09.h"')==1
    s=s.replace('#include "visibility09.h"','#include "visibility09.h"\n#include "visibility116.h"')
    start=s.index(' for(int j=0;j<cache.count;j++){',s.index('static void render18('))
    end=s.index('\n gp(0xe3000000',start)
    assert 'int x[3],z[3],mask=15' in s[start:end]
    s=s[:start]+''' for(int j=0;j<cache.count;j++){int k=cache.active[j];const U32*m=cache.meta[k];const U8*h=cache.bytes[k];if(!visible116(h,m,cx,cy,cz,sn,cs))continue;const U8*t=h+64;for(U32 i=0;i<m[1];i++,t+=36){Point v[3];unsigned masks[3];for(int l=0;l<3;l++){v[l]=camera_space(s18(t+6*l)+(int)m[4],s18(t+6*l+2)+(int)m[5],s18(t+6*l+4)+(int)m[6],cx,cy,cz,sn,cs);masks[l]=clipmask(v[l]);v[l].u=s18(t+18+4*l);v[l].v=s18(t+20+4*l);}if(masks[0]&masks[1]&masks[2])continue;int id=(u16)(t[30]|t[31]<<8);if(!(masks[0]|masks[1]|masks[2])){for(int l=0;l<3;l++)v[l].screen=project(v[l].x,v[l].y,v[l].z).screen;submit19(v[0],v[1],v[2],id);}else worldtri(v[0],v[1],v[2],id);}}'''+s[end:]
    return s
