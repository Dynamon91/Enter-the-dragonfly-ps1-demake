#include <stdio.h>
#include "selector97.h"
#include "volume97_data.h"
#include "font97.h"
extern int cd17_init(void);
extern volatile U72 pending106;
U72 snapshot_error106;
static Session72 host_session;
#undef SESSION72
#define SESSION72 (&host_session)
extern int open_world96(const Volume78*,U72,U72);
#define REG32(a) (*(volatile U72*)(a))
#define REG16(a) (*(volatile unsigned short*)(a))
#define REG8(a) (*(volatile B72*)(a))
#define GP0 REG32(0x1f801810u)
#define GP1 REG32(0x1f801814u)
#define ISTAT REG32(0x1f801070u)
#define JOY_STAT REG32(0x1f801044u)
#define JOY_CTRL REG16(0x1f80104au)
static Selector97 state;
static const char*const names[10]={"DRAGON REALMS","DRAGONFLY DOJO","CROP CIRCLE COUNTRY","LUAU ISLAND","CLOUD 9","MONKEY MONASTERY","HONEY MARSH","THIEVES DEN","JURASSIC JUNGLE","RIPTO ARENA"};
static int gp(U72 v){for(U72 n=0;n<800000u;n++)if(GP1&(1u<<25)){GP0=v;return 1;}return 0;}
static unsigned char screen97[240][320][3];
static void rect(U72 x,U72 y,U72 w,U72 h,U72 color){for(unsigned j=y;j<y+h&&j<240;j++)for(unsigned i=x;i<x+w&&i<320;i++)for(unsigned c=0;c<3;c++)screen97[j][i][c]=(color>>(c*8))&255;}
static void text(U72 x,U72 y,const char*s,U72 color){for(;*s&&x<312;s++,x+=6){unsigned c=(unsigned char)*s;if(c<32||c>90)continue;for(unsigned j=0;j<7;j++){unsigned mask=font97[c-32][j];for(unsigned i=0;i<5;i++)if(mask&(16u>>i))rect(x+i,y+j,1,1,color);}}}
static void display(void){GP1=0;GP1=0x03000001;GP1=0x04000000;GP1=0x05000000;GP1=0x06c60260;GP1=0x07040010;GP1=0x08000001;gp(0xe3000000);gp(0xe403bd3f);gp(0xe5000000);gp(0xe6000000);gp(0xe1000400);GP1=0x03000000;}
static void number106(U72 x,U72 y,U72 n){char a[5];a[4]=0;for(int i=3;i>=0;i--){a[i]='0'+n%10;n/=10;}text(x,y,a,0x80ed80);}
static int card_status107=1;
static void draw(void){rect(0,0,320,240,0x302039);text(12,10,"ENTER THE DRAGONFLY",0xe8e8ff);text(12,22,"RECOVERED GAMEPLAY SELECTOR",0x9bb2dc);for(unsigned i=0;i<10;i++){U72 y=39+i*14;if(i==state.choice)rect(8,y-3,304,13,0x705041);text(15,y,names[i],volume97[i].sectors?0xffffff:0x8b8b8b);if(i<2&&valid72(&SESSION72->slot[i]))number106(212,y,SESSION72->slot[i].gems);text(244,y,volume97[i].sectors?"READY":"MISSING",volume97[i].sectors?0x80ed80:0x9bb2dc);}text(12,183,snapshot_error106?"PROGRESS CHECK FAILED":state.error==1?"LOAD FAILED - SELECT AGAIN":state.error==2?"CD INIT FAILED - SELECT AGAIN":state.error==3?"DMA ACTIVE - REBOOT REQUIRED":"UP/DOWN: SELECT   X: LOAD",0xffffff);text(12,197,"SELECT + START: KEEP GEMS / RETURN",0xb2a0c0);text(12,211,"L1: CARD SAVE   R1: CARD LOAD",0xffffff);text(12,225,card_status107==1?"CARD SAVED":card_status107==2?"CARD LOADED":card_status107<0?"CARD FAILED - USE DEDICATED CARD":"DEDICATED CARD ONLY",0xb2a0c0);}

int main(void){B72 p=1;clear72(SESSION72);save72(SESSION72,0,&p,1,42,0);save72(SESSION72,1,&p,1,17,0);state=(Selector97){0,0,0};draw();printf("P6\n320 240\n255\n");fwrite(screen97,1,sizeof screen97,stdout);return 0;}
