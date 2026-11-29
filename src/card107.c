#include "save107.h"
#include "sio107.h"
#define R8(a) (*(volatile B72*)(a))
#define R16(a) (*(volatile unsigned short*)(a))
#define R32(a) (*(volatile U72*)(a))
#define CTRL R16(0x1f80104au)
#define STAT R32(0x1f801044u)
#define IRQ R32(0x1f801070u)
static void delay107(unsigned n){while(n--)__asm__ volatile("nop");}
static void begin107(void*c){(void)c;CTRL=0x40;delay107(100);CTRL=0;(void)R8(0x1f801040u);R16(0x1f801048u)=0xd;R16(0x1f80104eu)=0x88;IRQ=~128u;CTRL=0x1013;delay107(100);}
static void end107(void*c){(void)c;CTRL=0;IRQ=~128u;delay107(200);}
static int wait107(U72 mask){for(U72 i=0;i<300000u;i++)if(STAT&mask)return 1;return 0;}
static int byte107(void*c,int v,int ack){(void)c;if(!wait107(1))return -1;R8(0x1f801040u)=v;if(!wait107(2))return -1;int r=R8(0x1f801040u);if(ack){if(!wait107(1u<<9))return -1;for(U72 i=0;i<300000u&&(STAT&128);i++){}if(STAT&128)return -1;CTRL=0x1013;IRQ=~128u;}return r;}
static const Sio107 sio={0,begin107,end107,byte107};
static int rd107(void*c,U72 f,B72*p){(void)c;return frame107(&sio,f,p,0);}
static int wr107(void*c,U72 f,const B72*p){(void)c;return frame107(&sio,f,(B72*)p,1);}
static const Card107 card={0,rd107,wr107};
int menu_card107(int save){return save?save107(&card,SESSION72):load107(&card,SESSION72);}
