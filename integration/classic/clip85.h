#ifndef ETD_CLIP85_H
#define ETD_CLIP85_H
/* Point and frustum07.h supplied by caller. No float or 64-bit divide on PS1.
 * Cinematic far plane matches the adapted camera cache depth, not PS2 metadata. */
#define FAR85 3072
static inline unsigned clipmask85(Point p,int far){int x=220*p.x,y=220*p.y,zx=160*p.z,zy=120*p.z;return (p.z<128?1u:0u)|(x< -zx?2u:0u)|(x>zx?4u:0u)|(y< -zy?8u:0u)|(y>zy?16u:0u)|(far&&p.z>far?32u:0u);}
static inline int distance85(Point p,int plane,int far){return plane==5?far-p.z:clipdist(p,plane);}
/* Inside-to-outside direction makes a reversed shared edge produce the same
 * vertex. Use original interpolation; force exact near/far depth. */
static Point cross85(Point a,Point b,int da,int db,int plane,int far){Point p=clipcross(a,b,da,db,plane);if(plane==5)p.z=far;return p;}
static void snap85(Point*p,int far){if(p->z<128)p->z=128;if(p->z>far)p->z=far;int x=160*p->z/220,y=120*p->z/220;if(p->x< -x)p->x=-x;if(p->x>x)p->x=x;if(p->y< -y)p->y=-y;if(p->y>y)p->y=y;}
/* Far first bounds the remaining interpolation. Test every plane: rounding
 * of an earlier crossing can otherwise place a vertex outside a later plane. */
static int clip85_triangle(Point a,Point b,Point c,Point*out,int far){unsigned ma=clipmask85(a,far),mb=clipmask85(b,far),mc=clipmask85(c,far);if(ma&mb&mc)return 0;out[0]=a;out[1]=b;out[2]=c;if(!(ma|mb|mc))return 3;Point tmp[CLIP_CAP];int n=3;for(int step=0;step<6;step++){int plane=step?step-1:5,k=0;for(int j=0;j<n;j++){Point p=out[j],q=out[(j+1)%n];int da=distance85(p,plane,far),db=distance85(q,plane,far);if(da>=0){if(k==CLIP_CAP)return 0;tmp[k++]=p;}if((da<0)!=(db<0)){if(k==CLIP_CAP)return 0;tmp[k++]=cross85(p,q,da,db,plane,far);}}n=k;if(n<3)return 0;for(int j=0;j<n;j++)out[j]=tmp[j];}if(n>9)return 0;for(int j=0;j<n;j++)snap85(out+j,far);return n;}
#endif
