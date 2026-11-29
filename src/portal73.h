#ifndef PORTAL73_H
#define PORTAL73_H
#include "session72.h"
#include "portaldata73.h"
static int nearportal73(int x,int y,int z){for(int i=0;i<9;i++){const Portal73*p=portals73+i;if(!p->ready)continue;long long dx=(long long)x-p->x,dz=(long long)z-p->z,dy=(long long)y-p->floor;if(dx>=-520&&dx<=520&&dz>=-520&&dz<=520&&dy>=-150&&dy<=150){int a=(int)dx,b=(int)dz;if(a*a+b*b<=520*520)return i;}}return -1;}
static int unlocked_count73(U72 count,int i){return count<=90&&i>=0&&i<9&&portals73[i].ready&&count>=(U72)portals73[i].threshold;}
static int unlocked73(const Session72*s,int i){return s&&s->magic==SESSION72_MAGIC&&s->world<LEVEL72_COUNT&&unlocked_count73(total72(s,1),i);}
/* First valid travel request wins. Repeated input for that destination is idempotent. */
static int request73(Session72*s,int to){if(!s||s->magic!=SESSION72_MAGIC||s->world>=LEVEL72_COUNT||to<0||(U72)to>=LEVEL72_COUNT||(U72)to==s->world)return 0;U72 w=(U72)to+1;if(s->requested)return s->requested==w;s->requested=w;return 1;}
/* Same-world requests are allowed here for the memory-card restore path. */
static int pop73(Session72*s){if(!s||s->magic!=SESSION72_MAGIC||s->world>=LEVEL72_COUNT)return -1;U72 w=s->requested;s->requested=0;return w>=1&&w<=LEVEL72_COUNT?(int)w-1:-1;}
#endif
