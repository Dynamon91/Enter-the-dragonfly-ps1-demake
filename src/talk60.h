/* Source-derived CCC conversation VM. Commit flags only on script end. */
#ifndef TALK60_H
#define TALK60_H
typedef struct {unsigned short op,a,b;} TalkOp60;
typedef struct {const TalkOp60 *ops;unsigned short n,name;} TalkScript60;
#include "talkdata60.h"
typedef struct {unsigned char flags[2][128],stage[2][128];int script,pc,line,speaker,condition,pending,rewards;unsigned char greeted[3];} Talk60;
static void reset60(Talk60*t){unsigned char*p=(unsigned char*)t;for(unsigned i=0;i<sizeof *t;i++)p[i]=0;t->script=-1;}
static int flag60(const unsigned char*f,int n){return f&&n>=0&&n<1024&&!!(f[n/8]&(1u<<(n&7)));}
static void put60(unsigned char*f,int n,int on){if(!f||n<0||n>=1024)return;if(on)f[n/8]|=1u<<(n&7);else f[n/8]&=~(1u<<(n&7));}
static inline void copyflags60(unsigned char d[2][128],unsigned char s[2][128]){for(int i=0;i<2;i++)for(int j=0;j<128;j++)d[i][j]=s[i][j];}
/* Six evidenced CCC identities; conversation awards are 204 and 206. */
static const unsigned short caught93[]={200,201,203,204,205,206};
static int caught_count93(const Talk60*t){int n=0;for(unsigned i=0;i<sizeof caught93/sizeof caught93[0];i++)n+=flag60(t->flags[0],caught93[i]);return n;}
/* Keep already collected identities irreversible and count only new quest
 * identities, not repeated Give instructions. Other flags keep VM semantics.
 * Reject an unsupported award transaction without committing any flags. */
static int commit93(Talk60*t){int n=0;for(unsigned i=0;i<sizeof caught93/sizeof caught93[0];i++){int id=caught93[i];if(flag60(t->flags[0],id))put60(t->stage[0],id,1);else if(flag60(t->stage[0],id)){if(id!=204&&id!=206)return 0;n++;}}if(n>t->pending||t->pending<0||t->pending>1||t->rewards<0||t->rewards>2147483647-n)return 0;copyflags60(t->flags,t->stage);t->rewards+=n;return 1;}
static int active60(const Talk60*t){return t&&t->script>=0&&t->script<6;}
static int advance60(Talk60*t){if(!active60(t))return 0;const TalkScript60*s=scripts60+t->script;t->line=0;
 for(int budget=0;budget<128;budget++){
  if(t->pc<0||t->pc>=s->n)break;TalkOp60 o=s->ops[t->pc++];
  switch(o.op){case 0:if(!commit93(t))goto bad;t->greeted[t->script/2]=1;t->script=-1;t->pending=0;return 0;
   case 1:case 2:case 3:t->line=o.a;t->speaker=o.op;return 1;
   case 4:case 5:case 6:if(o.a>=1024||(o.b!=2&&o.b!=9))goto bad;{unsigned char*f=t->stage[o.b==9];if(o.op==6)t->condition&=flag60(f,o.a);else put60(f,o.a,o.op==4);}break;
   case 7:t->pc=t->condition?o.b:o.a;break;case 8:if(o.a!=1||t->pending)goto bad;t->pending=1;break;case 9:t->condition=1;break;default:goto bad;}
 }bad:t->script=-1;t->line=0;t->pending=0;return 0;
}
static int begin60(Talk60*t,int actor){if(!t||t->script!=-1||actor<0||actor>=3)return 0;copyflags60(t->stage,t->flags);t->script=actor*2+!!t->greeted[actor];t->pc=0;t->pending=0;t->condition=1;return advance60(t);}
#endif
