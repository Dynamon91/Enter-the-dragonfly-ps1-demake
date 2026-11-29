/* Session ledger: slots 0..89 shared, 90..119 expansion-only. Project IDs. */
#ifndef PROGRESS33_H
#define PROGRESS33_H
#define CLASSIC33 90
#define EXPANDED33 120
#define LEVELCAP33 32
#define BOSSCAP33 5
typedef struct {U8 caught[15];U8 mode,count,bosses;U32 visited;} Progress33;
static void progress_reset33(Progress33*p,int mode){if(!p)return;for(int i=0;i<15;i++)p->caught[i]=0;p->mode=!!mode;p->count=p->bosses=0;p->visited=0;}
static int progress_has33(const Progress33*p,int slot){return p&&slot>=0&&slot<EXPANDED33&&(p->caught[slot>>3]&(1u<<(slot&7)));}
/* Check the complete bitmap, including unused Classic bits, before mutation.
 * Layout and existing project-ID allocation are unchanged. */
static int progress_valid95(const Progress33*p){if(!p||p->mode>1||p->count>(p->mode?EXPANDED33:CLASSIC33)||(p->bosses&~(p->mode?31u:4u))||(!p->mode&&(p->visited&~511u)))return 0;unsigned n=0;for(unsigned i=0;i<15;i++){unsigned x=p->caught[i];if(!p->mode&&((i==11&&(x&~3u))||(i>11&&x)))return 0;x=x-((x>>1)&0x55u);x=(x&0x33u)+((x>>2)&0x33u);n+=(x+(x>>4))&15u;}return n==p->count;}
static int progress_take33(Progress33*p,int slot){if(!progress_valid95(p)||slot<0||slot>=(p->mode?EXPANDED33:CLASSIC33)||progress_has33(p,slot))return 0;p->caught[slot>>3]|=1u<<(slot&7);p->count++;return 1;}
static int progress_visit33(Progress33*p,int level){if(!progress_valid95(p)||level<0||level>=LEVELCAP33||(!p->mode&&level>8))return 0;p->visited|=1u<<level;return 1;}
/* Boss IDs are separate from level IDs. Classic permits only released Ripto. */
static int progress_boss33(Progress33*p,int boss){if(!progress_valid95(p)||boss<0||boss>=BOSSCAP33||(!p->mode&&boss!=2)||(p->bosses&(1u<<boss)))return 0;p->bosses|=1u<<boss;return 1;}
#endif
