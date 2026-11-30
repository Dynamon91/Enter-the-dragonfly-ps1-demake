"""Patch source only, not legacy binary. Requires the recovered M29 source archive."""
import pathlib,sys

def patch(source,world):
    s=source.replace('#include "rig11.h"','#include "rig109.h"\n#include "fall109.h"\n#include "campaign109.h"')
    s=s.replace('static int update18(', '''static int defeat109,land109;
static int floor109(void*c,int x,int z,int ref,int limit){(void)c;return cache18_floor(&cache,x,z,ref,limit);}
static Live106 live_game109(void){return (Live106){GEM20_COUNT,BASK21,'''+('25' if world else '0')+''',collect.taken,interactions.state,'''+('enemy_dead29' if world else '0')+''',(U72*)&collect.score,(U72*)&interactions.score,gemvalues20,'''+('basketvalue29' if world else '0')+'''};}
static void leave109(int death){Live106 l=live_game109();sfx_stop();idle();if(death)RESPAWN109('''+str(world)+''',&l);else CHECKPOINT109('''+str(world)+''',&l);RETURN109();}
static int update18(''')
    start=s.index('int mid=cache18_floor(');end=s.index('p->prev=btn;}\n#define NFACE20',start)
    s=s[:start]+'''/* Only enter a void when the destination cache has committed. Reject high ledges. */
 int high=cache18_floor(&cache,nx,nz,p->y-300,189);if(high==NONE18&&cache23_move(&cache,idx,ext[1],data[1]/2048,p->x,p->z,nx,nz,relative,0)){p->x=nx;p->z=nz;status=1;}else if(high==NONE18)status=0;}
 Vertical109 v={p->y,p->ground,p->vy,p->grounded};int r=vertical109(&v,p->x,p->z,(btn&PAD_CROSS)&&!(p->prev&PAD_CROSS),btn&PAD_CROSS,floor109,0);p->y=v.y;p->ground=v.ground;p->vy=v.vy;p->grounded=v.grounded;if(r==VOID109)defeat109=1;if(r==LONG_LAND109)land109=1;'''+s[end:]
    s=s.replace('sfx_init();int y=0;','sfx_init();if(!status||!cache.count)RETURN109();{Live106 l=live_game109();RESUME109('+str(world)+',&l);}int y=0;')
    s=s.replace('int reset=(btn&PAD_START)', 'if((btn&9)==9&&cache.count)leave109(0);if(defeat109){if(defeat109>=52)leave109(1);force109(&a,A_DEFEATED,defeat109++-1,0);refresh19();render18(&p,&a,y);vb();vb();GP1=0x05000000|(y<<10);GP1=0x03000000;y^=256;continue;}int reset=(btn&PAD_START)')
    s=s.replace('if(!reset){','if(reset){defeat109=land109=0;}if(!reset&&!defeat109){')
    s=s.replace('if(damage)damage21(&interactions);','') # remove historical debug damage in Hub
    s=s.replace('}}anim_step(&a,','}}if(!p.grounded)land109=0;if(!interactions.health)defeat109=1;if(defeat109){force109(&a,A_DEFEATED,0,0);}else if(!p.grounded&&p.y-p.ground>LONG109&&!(btn&PAD_CROSS)){land109=0;force109(&a,A_LONG_FALL,a.clip==A_LONG_FALL?a.tick+1:0,1);}else if(land109&&p.grounded){force109(&a,A_LONG_LAND,land109++-1,0);if(land109>24)land109=0;}else anim_step(&a,')
    s=s.replace("static void gp(u32 x){while(!(GP1&(1u<<25))){}GP0=x;}", '#include "gpu113.h"').replace("GP1=0x04000001;","GP1=0x04000002;")
    s=s.replace("JOY_CTRL=0;delay(40);JOY_MODE", "JOY_CTRL=0x40;delay(40);JOY_CTRL=0;delay(40);(void)JOY_DATA;JOY_MODE")
    s=s.replace("GP1=0x07042018;","GP1=0x07040010;")
    # Scalar projection ABI avoids temporary output arrays.
    s=s.replace("static Point project(int x,int y,int z){Point p={x,y,z,0};if(z>=NEAR){u32 in[2]={xy(x,y),(u32)z},out[2];gte_project(in,out);p.screen=out[0];}return p;}",
        "extern u32 gte_screen115(u32,int);static Point project(int x,int y,int z){Point p={x,y,z,0};if(z>=NEAR){if(z<=32767&&x>=-32768&&x<=32767&&y>=-32768&&y<=32767)p.screen=gte_screen115(xy(x,y),z);else {int sx=160+x*220/z,sy=120+y*220/z;if(sx<-1024)sx=-1024;if(sx>1023)sx=1023;if(sy<-1024)sy=-1024;if(sy>1023)sy=1023;p.screen=xy(sx,sy);}}return p;}")
    return s
if __name__=='__main__':pathlib.Path(sys.argv[2]).write_text(patch(pathlib.Path(sys.argv[1]).read_text(),int(sys.argv[3])))
