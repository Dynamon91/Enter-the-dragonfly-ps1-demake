#ifndef FLIGHT75_H
#define FLIGHT75_H
#include <limits.h>
#include "routesdata75.h"
/* Source locator order; linear interpolation, looping and speed scale reconstructed. */
typedef struct {int p[3],next,active;} Flight75;
static Flight75 flight75[DF_COUNT63];
static inline int absflight75(int n){return n==INT_MIN?INT_MAX:n<0?-n:n;}
static int flight_index91(int i){return i>=0&&i<DF_COUNT63;}
static int flight_route91(int i){if(!flight_index91(i))return 0;const int*r=routes75[i];unsigned n=sizeof routepoints75/sizeof routepoints75[0];return r[0]>=0&&r[1]>0&&(unsigned)r[0]<n&&(unsigned)r[1]<=n-(unsigned)r[0]&&r[2]>=0&&r[2]<r[1]&&r[3]>0&&r[4]>=0;}
static void flight_init75(Flight75*f,int i){if(!f||!flight_route91(i))return;f->p[0]=dfplace63[i].x;f->p[1]=dfplace63[i].y;f->p[2]=dfplace63[i].z;f->next=routes75[i][2];f->active=1;}
/* Return 1 on waypoint arrival, 0 on travel or invalid route. A bad step
 * leaves the prior state untouched. Dominant/zero axes need no division. */
static int flight_move75(Flight75*f,int i){if(!f||!flight_route91(i))return 0;const int*r=routes75[i];Flight75 v=*f;if(!v.active)flight_init75(&v,i);if(v.next<0||v.next>=r[1])return 0;const int*p=routepoints75[(unsigned)r[0]+(unsigned)v.next];int d[3],max=0;for(int j=0;j<3;j++){long long diff=(long long)p[j]-v.p[j];if(diff<-(long long)INT_MAX||diff>INT_MAX)return 0;d[j]=(int)diff;int a=absflight75(d[j]);if(a>max)max=a;}if(max<=r[3]){for(int j=0;j<3;j++)v.p[j]=p[j];v.next++;if(v.next==r[1])v.next=0;*f=v;return 1;}for(int j=0;j<3;j++){int step;if(!d[j])step=0;else if(d[j]==max)step=r[3];else if(d[j]==-max)step=-r[3];else{long long product=(long long)d[j]*r[3];if(product<INT_MIN||product>INT_MAX)return 0;step=(int)product/max;}v.p[j]+=step;}*f=v;return 0;}
static void flight_pos75(int i,int*p){if(!p||!flight_index91(i))return;Flight75*f=flight75+i;if(f->active){for(int j=0;j<3;j++)p[j]=f->p[j];}else{p[0]=dfplace63[i].x;p[1]=dfplace63[i].y;p[2]=dfplace63[i].z;}}
static void flight_tick75(int i,int x,int z){if(!flight_route91(i))return;int p[3];flight_pos75(i,p);const int*r=routes75[i];long long dx=(long long)x-p[0],dz=(long long)z-p[2];if(dx>=-(long long)r[4]&&dx<=r[4]&&dz>=-(long long)r[4]&&dz<=r[4])flight_move75(flight75+i,i);}
static void flight_reset75(void){for(int i=0;i<DF_COUNT63;i++)flight75[i].active=0;}
#endif
