#ifndef SAVE107_H
#define SAVE107_H
#include "snapshot106.h"
/* Compact one-frame, two-copy journal for the exact two legacy overlays.
 * User-provisioned dedicated card only. Never modify card metadata. */
#define MAGIC107 0x37304445u
#define FRAME107 67u
#define PROFILE107 0x106107a9u
static void zero107(B72*p,U72 n){while(n--)*p++=0;}
static int equal107(const B72*a,const B72*b,U72 n){while(n--)if(*a++!=*b++)return 0;return 1;}
static void put107(B72*p,U72 v){for(U72 i=0;i<4;i++)p[i]=(B72)(v>>(8*i));}
static int blank107(const B72*p){for(U72 i=0;i<128;i++)if(p[i])return 0;return 1;}
static U72 bit107(const B72*p,U72 i){return (p[i/8]>>(i%8))&1u;}
static void set107(B72*p,U72 i,U72 v){if(v)p[i/8]|=1u<<(i%8);}
/* Reward tables generated from exact checked executables, not live overlay RAM. */
#include "rewards107.h"
static Live106 layout107(U72 w){Live106 l={w?193:290,w?90:27,w?25:0,0,0,0,0,0,w?dojo_g107:hub_g107,w?dojo_b107:0};return l;}
static int pack107(const Session72*s,U72 seq,B72*p){if(!s||s->magic!=SESSION72_MAGIC||s->world>1||(s->visited&~3u)||!seq||s->requested||s->arrival)return 0;for(U72 w=2;w<10;w++)if(s->slot[w].size)return 0;zero107(p,128);put107(p,MAGIC107);put107(p+4,seq);p[9]=(B72)s->world;p[10]=(B72)s->visited;put107(p+92,PROFILE107);U72 k=0;
 for(U72 w=0;w<2;w++){Live106 l=layout107(w);Snapshot106 a;zero107((B72*)&a,sizeof a);if(s->slot[w].size){U72 gs,bs;if(!load72(s,w,(B72*)&a,sizeof a)||!values106(&l,&a,&gs,&bs)||s->slot[w].gems!=gs+bs||s->slot[w].flies||!(s->visited&(1u<<w)))return 0;p[8]|=1u<<w;}for(U72 i=0;i<l.ng;i++)set107(p+12,k++,a.gems[i]);for(U72 i=0;i<l.nb;i++)set107(p+12,k++,a.baskets[i]);for(U72 i=0;i<l.ne;i++)set107(p+12,k++,a.enemies[i]);}put107(p+124,crc72(p,124));return k==625;}
static int decode107(const B72*p,Snapshot106 a[2],U72 totals[2]){if(le72(p)!=MAGIC107||!le72(p+4)||p[8]>3||p[9]>1||p[10]>3||(p[8]&~p[10])||p[11]||p[90]&0xfe||p[91]||le72(p+92)!=PROFILE107||crc72(p,124)!=le72(p+124))return 0;for(U72 i=96;i<124;i++)if(p[i])return 0;U72 k=0;for(U72 w=0;w<2;w++){Live106 l=layout107(w);zero107((B72*)&a[w],sizeof a[w]);for(U72 i=0;i<l.ng;i++)a[w].gems[i]=bit107(p+12,k++);for(U72 i=0;i<l.nb;i++)a[w].baskets[i]=bit107(p+12,k++);for(U72 i=0;i<l.ne;i++)a[w].enemies[i]=bit107(p+12,k++);if(!(p[8]&(1u<<w))){for(U72 i=0;i<sizeof a[w];i++)if(((B72*)&a[w])[i])return 0;}U72 gs,bs;if(!values106(&l,&a[w],&gs,&bs))return 0;totals[w]=gs+bs;}return k==625;}
static int valid107(const B72*p){Snapshot106 a[2];U72 t[2];return decode107(p,a,t);}
static int restore107(Session72*s,const B72*p){Snapshot106 a[2];U72 t[2];if(!s||s->magic!=SESSION72_MAGIC||!decode107(p,a,t))return 0;/* Only publish after every field is validated. */clear72(s);s->world=p[9];s->visited=p[10];for(U72 w=0;w<2;w++)if(p[8]&(1u<<w))save72(s,w,(B72*)&a[w],sizeof a[w],t[w],0);return 1;}
typedef struct {void*ctx;int(*read)(void*,U72,B72*);int(*write)(void*,U72,const B72*);} Card107;
/* Exact directory entries from the supplied dedicated card. Refuse ordinary cards,
 * broken-sector remapping, changed allocation or missing marker. */
static int owner107(const Card107*c){B72 p[128],q[128];if(!c||!c->read)return 0;for(U72 f=0;f<=35;f++){zero107(q,128);if(!f){q[0]='M';q[1]='C';}else if(f==1){q[0]=0x51;q[5]=0x20;q[8]=q[9]=0xff;const char*n="ETD107-DEDICATED";for(U72 i=0;n[i];i++)q[10+i]=(B72)n[i];}else if(f<=15){q[0]=0xa0;q[8]=q[9]=0xff;}else for(U72 i=0;i<4;i++)q[i]=0xff;for(U72 i=0;i<127;i++)q[127]^=q[i];if(!c->read(c->ctx,f,p)||!equal107(p,q,128))return 0;}zero107(q,128);put107(q,PROFILE107);put107(q+4,0x44524143u);put107(q+124,crc72(q,124));return c->read(c->ctx,66,p)&&equal107(p,q,128);}
/* 0/1 newest; -1 virgin; -2 corrupt or ambiguous. */
static int select107(B72 a[2][128]){int x=valid107(a[0]),y=valid107(a[1]);if(x&&y){U72 u=le72(a[0]+4),v=le72(a[1]+4);if(u==v)return equal107(a[0],a[1],128)?0:-2;return u>v?0:1;}if(x)return 0;if(y)return 1;return blank107(a[0])&&blank107(a[1])?-1:-2;}
static int read107(const Card107*c,B72 a[2][128]){return owner107(c)&&c->read(c->ctx,FRAME107,a[0])&&c->read(c->ctx,FRAME107+1,a[1]);}
static int save107(const Card107*c,const Session72*s){B72 a[2][128],p[128],r[128];if(!c||!c->write||!read107(c,a))return 0;int n=select107(a);if(n==-2)return 0;U72 seq=n<0?1:le72(a[n]+4)+1;U72 f=FRAME107+(n==0);if(!pack107(s,seq,p)||!owner107(c))return 0;/* Recheck both copies, not just the file marker, before write. */for(U72 i=0;i<2;i++)if(!c->read(c->ctx,FRAME107+i,r)||!equal107(r,a[i],128))return 0;return c->write(c->ctx,f,p)&&c->read(c->ctx,f,r)&&equal107(r,p,128)&&valid107(r);}
static int load107(const Card107*c,Session72*s){B72 a[2][128];if(!read107(c,a))return 0;int n=select107(a);return n>=0&&restore107(s,a[n]);}
#endif
