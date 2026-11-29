#ifndef SNAPSHOT106_H
#define SNAPSHOT106_H
#include "session72.h"
/* Exact legacy M24/M29 layouts. Snapshot only permanent reward identities.
 * Uncollected basket rewards, sheep, health, effects and spawn reset on entry. */
typedef struct {B72 gems[290], baskets[90], enemies[25];} Snapshot106;
typedef struct {U72 ng,nb,ne; B72 *g,*b,*e; U72 *gs,*bs; const B72 *gv,*bv;} Live106;
static int shape106(const Live106*l,U72 w){return l&&w<2&&l->ng==(w?193u:290u)&&l->nb==(w?90u:27u)&&l->ne==(w?25u:0u)&&l->g&&l->b&&l->gs&&l->bs&&l->gv&&(!w||(l->e&&l->bv));}
static int values106(const Live106*l,const Snapshot106*p,U72 *gs,U72 *bs){*gs=*bs=0;for(U72 i=0;i<290;i++){if(p->gems[i]>(i<l->ng?1:0))return 0;if(p->gems[i])*gs+=l->gv[i];}for(U72 i=0;i<90;i++){if(p->baskets[i]>(i<l->nb?1:0))return 0;if(p->baskets[i])*bs+=l->bv?l->bv[i]:1;}for(U72 i=0;i<25;i++)if(p->enemies[i]>(i<l->ne?1:0))return 0;return *gs+*bs<=20000;}
static int capture106(Session72*s,U72 w,const Live106*l){if(!s||s->magic!=SESSION72_MAGIC||!shape106(l,w))return 0;Snapshot106 p;for(U72 i=0;i<290;i++)p.gems[i]=i<l->ng?l->g[i]:0;for(U72 i=0;i<90;i++){if(i<l->nb&&l->b[i]>2)return 0;p.baskets[i]=i<l->nb&&l->b[i]==2;}for(U72 i=0;i<25;i++)p.enemies[i]=i<l->ne?l->e[i]:0;U72 gs,bs;if(!values106(l,&p,&gs,&bs)||gs!=*l->gs||bs!=*l->bs)return 0;return save72(s,w,(const B72*)&p,sizeof p,gs+bs,0);}
static int restore106(const Session72*s,U72 w,const Live106*l){if(!s||!shape106(l,w))return 0;Snapshot106 p;U72 gs,bs;if(!load72(s,w,(B72*)&p,sizeof p)||!values106(l,&p,&gs,&bs)||s->slot[w].gems!=gs+bs||s->slot[w].flies)return 0;for(U72 i=0;i<l->ng;i++)l->g[i]=p.gems[i];for(U72 i=0;i<l->nb;i++)l->b[i]=2*p.baskets[i];for(U72 i=0;i<l->ne;i++)l->e[i]=p.enemies[i];*l->gs=gs;*l->bs=bs;return 1;}
#endif
