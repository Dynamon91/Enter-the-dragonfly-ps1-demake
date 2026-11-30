typedef unsigned int u32; typedef short s16;
#include "font97.h"
#define GP0 (*(volatile u32*)0x1f801810)
#define GP1 (*(volatile u32*)0x1f801814)
extern void gte_setup(const u32*);
extern u32 gte_screen115(u32,int);
static const u32 identity[11]={4096,0,4096,0,4096,0,0,0,220,160<<16,120<<16};
static void gp(u32 x){while(!(GP1&(1u<<28))){} GP0=x;}
static void rect(u32 x,u32 y,u32 w,u32 h,u32 color){while(!(GP1&(1u<<28))){}GP0=0x60000000|color;GP0=x|(y<<16);GP0=w|(h<<16);}
static void text(u32 x,u32 y,const char*s,u32 color){for(;*s&&x<312;s++,x+=6){unsigned c=(unsigned char)*s;if(c<32||c>90)continue;for(unsigned j=0;j<7;j++){unsigned mask=font97[c-32][j];for(unsigned i=0;i<5;i++)if(mask&(16u>>i))rect(x+i,y+j,1,1,color);}}}
static void num(u32 x,u32 y,int n){char b[7];b[6]=0;b[0]=n<0?'-':' ';if(n<0)n=-n;for(int i=5;i>0;i--){b[i]='0'+n%10;n/=10;}text(x,y,b,0xffffff);}
static int xy(int x,int y){return (x&65535)|((u32)(y&65535)<<16);}
static int clamp115(int a){return a<-1024?-1024:a>1023?1023:a;}
static int abs115(int a){return a<0?-a:a;}
int main(void){GP1=0;GP1=0x03000001;GP1=0x04000002;GP1=0x05000000;GP1=0x06c60260;GP1=0x07040010;GP1=0x08000001;gp(0xe3000000);gp(0xe403bd3f);gp(0xe5000000);gp(0xe6000000);gp(0xe1000400);rect(0,0,320,240,0x302039);gte_setup(identity);int total=0,fail=0,max=0;static const int depth[]={128,129,137,200,255,256,511,512,999,1000,2048,4096,8192,16384,32767};for(int d=0;d<15;d++){int z=depth[d];for(int i=-16;i<=16;i++)for(int j=-16;j<=16;j++){int x=z*i/16,y=z*j/16;u32 result=gte_screen115(xy(x,y),z);int ex=abs115((s16)result-clamp115(160+x*220/z)),ey=abs115((s16)(result>>16)-clamp115(120+y*220/z));if(ex>max)max=ex;if(ey>max)max=ey;if(ex>2||ey>2)fail++;total++;}}
text(10,12,"M115 GTE SCALAR VALIDATION",0xffffff);text(10,36,"PROJECTIONS",0xffffff);num(160,36,total);text(10,56,"ERROR OVER 2 PX",0xffffff);num(160,56,fail);text(10,76,"MAX AXIS ERROR",0xffffff);num(160,76,max);text(10,100,fail?"FAIL":"PASS",fail?0x6060ff:0x80ff80);GP1=0x03000000;for(;;){} }
