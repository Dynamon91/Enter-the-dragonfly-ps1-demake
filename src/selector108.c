#include "selector97.h"
#include "volume97_data.h"
#include "font97.h"
extern int cd17_init(void);
extern volatile U72 pending106;
extern U72 snapshot_error106;
extern int menu_card107(int save);
static int card_status107;
extern int open_world108(const Volume78*,U72,U72);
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
static int gp(U72 v){for(U72 n=0;n<800000u;n++)if(GP1&(1u<<28)){GP0=v;return 1;}return 0;}
static void rect(U72 x,U72 y,U72 w,U72 h,U72 color){if(!gp(0x60000000u|color))return;if(!gp(x|(y<<16)))return;gp(w|(h<<16));}
static void text(U72 x,U72 y,const char*s,U72 color){for(;*s&&x<312;s++,x+=6){unsigned c=(unsigned char)*s;if(c<32||c>90)continue;for(unsigned j=0;j<7;j++){unsigned mask=font97[c-32][j];for(unsigned i=0;i<5;i++)if(mask&(16u>>i))rect(x+i,y+j,1,1,color);}}}
static void display(void){GP1=0;GP1=0x03000001;GP1=0x04000002;GP1=0x05000000;GP1=0x06c60260;GP1=0x07040010;GP1=0x08000001;gp(0xe3000000);gp(0xe403bd3f);gp(0xe5000000);gp(0xe6000000);gp(0xe1000400);GP1=0x03000000;}
static void number106(U72 x,U72 y,U72 n){char a[5];a[4]=0;for(int i=3;i>=0;i--){a[i]='0'+n%10;n/=10;}text(x,y,a,0x80ed80);}
static void draw(void){rect(0,0,320,240,0x302039);text(12,10,"ENTER THE DRAGONFLY",0xe8e8ff);text(12,22,"RECOVERED GAMEPLAY SELECTOR",0x9bb2dc);for(unsigned i=0;i<10;i++){U72 y=39+i*14;if(i==state.choice)rect(8,y-3,304,13,0x705041);text(15,y,names[i],volume97[i].sectors?0xffffff:0x8b8b8b);if(i<2&&valid72(&SESSION72->slot[i]))number106(212,y,SESSION72->slot[i].gems);text(244,y,volume97[i].sectors?"READY":"MISSING",volume97[i].sectors?0x80ed80:0x9bb2dc);}text(12,183,snapshot_error106?"PROGRESS CHECK FAILED":SESSION72->requested?"RESPAWNING - KEEPING GEMS":state.error==1?"LOAD FAILED - SELECT AGAIN":state.error==2?"CD INIT FAILED - SELECT AGAIN":state.error==3?"DMA ACTIVE - REBOOT REQUIRED":"UP/DOWN: SELECT   X: LOAD",0xffffff);text(12,197,"SELECT + START: KEEP GEMS / RETURN",0xb2a0c0);text(12,211,"L1: CARD SAVE   R1: CARD LOAD",0xffffff);text(12,225,card_status107==1?"CARD SAVED":card_status107==2?"CARD LOADED":card_status107<0?"CARD FAILED - USE DEDICATED CARD":"DEDICATED CARD ONLY",0xb2a0c0);}
static void delay(int n){while(n--)__asm__ volatile("nop");}
static int waitjoy(U72 mask){for(unsigned i=0;i<6000;i++)if(JOY_STAT&mask)return 1;return 0;}
static int joy(int v,int ack){if(!waitjoy(1))return -1;REG8(0x1f801040u)=v;if(!waitjoy(2))return -1;int r=REG8(0x1f801040u);if(ack){if(!waitjoy(1u<<9))return -1;for(int i=0;i<6000&&(JOY_STAT&128);i++){}JOY_CTRL=0x1013;ISTAT=~128u;}return r;}
static U72 pad(void){JOY_CTRL=0x40;delay(40);JOY_CTRL=0;delay(40);(void)REG8(0x1f801040u);REG16(0x1f801048u)=0xd;REG16(0x1f80104eu)=0x88;JOY_CTRL=0x1013;delay(100);if(joy(1,1)<0)goto fail;int id=joy(0x42,1);if(id!=0x41&&id!=0x73&&id!=0x53)goto fail;if(joy(0,1)!=0x5a)goto fail;int lo=joy(0,1),hi=joy(0,id!=0x41);if(lo<0||hi<0)goto fail;if(id!=0x41)for(unsigned i=0;i<4;i++)if(joy(0,i!=3)<0)goto fail;JOY_CTRL=0;return (~(lo|(hi<<8)))&65535u;fail:JOY_CTRL=0;return 0;}
static int dma_idle(void){for(unsigned i=0;i<7;i++)if(REG32(0x1f801088u+i*16)&0x01000000u)return 0;return 1;}
void init72(void){clear72(SESSION72);}
void menu72(void){Session72*s=SESSION72;REG32(0x1f801074u)=0;JOY_CTRL=0;if(s->magic!=SESSION72_MAGIC||s->world>=10)clear72(s);state=(Selector97){s->world,pad(),0};if(s->requested>10)s->requested=0;if(!dma_idle()){state.error=3;/* Never reset a busy GPU or CD controller. */for(;;){}}/* Old overlays use synchronous SPU effects; silence all voices on return. */REG16(0x1f801d8cu)=0xffff;REG16(0x1f801d8eu)=0xff;display();draw();int cdok=0,armed=0;for(;;){ISTAT=~1u;for(U72 i=0;i<800000u&&!(ISTAT&1);i++){}ISTAT=~1u;U72 before=state.choice;U72 keys=pad();if(!armed&&!s->requested){state.previous=keys;if(keys&(SEL_CROSS97|SEL_START97|1u))continue;armed=1;}U72 edge=keys&~state.previous;if(!s->requested&&(edge&(1024u|2048u))){state.previous=keys;if((edge&3072u)==3072u)continue;if(!dma_idle()||s->requested||s->arrival||(edge&1024u&&snapshot_error106)){card_status107=-1;}else {int saving=!!(edge&1024u);card_status107=menu_card107(saving)?(saving?1:2):-1;if(card_status107==2){state.choice=s->world;snapshot_error106=0;pending106=0;}}draw();continue;}int w=select97(&state,s,keys);if(w<0){if(before!=state.choice)draw();continue;}if(s->requested)draw();s->requested=0;if(!volume97[w].sectors){state.error=1;draw();continue;}if(!cdok)cdok=cd17_init();if(!cdok){state.error=2;draw();continue;}snapshot_error106=0;pending106=w+1;if(!open_world108(volume97,DISC97_SECTORS,w)){pending106=0;cdok=0;state.error=1;draw();}}}
