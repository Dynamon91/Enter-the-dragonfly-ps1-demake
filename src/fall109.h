#ifndef FALL109_H
#define FALL109_H
/* PS1 uses Y-down coordinates. Query only verified resident collision.
 * All thresholds are reconstructed, not decoded PS2 scripts. */
#define NO_FLOOR109 32767
#define DROP109 1400
#define LONG109 200
typedef int (*Floor109)(void*,int,int,int,int);
typedef struct {int y,ground,vy,grounded;} Vertical109;
enum { STEP109, LAND109, LONG_LAND109, VOID109 };
static int vertical109(Vertical109 *p,int x,int z,int jump,int glide,Floor109 floor,void*ctx){
 if(p->grounded){int f=floor(ctx,x,z,p->ground,110);if(f==NO_FLOOR109){p->grounded=0;p->vy=0;}else{p->ground=p->y=f;if(!jump)return STEP109;p->grounded=0;p->vy=-38;}}
 int before=p->y;int v=p->vy+3;if(v>96)v=96;if(glide&&v>8)v=8;int after=before+v;
 if(v>=0){int mid=before+v/2;int f=floor(ctx,x,z,mid,(v+1)/2);if(f!=NO_FLOOR109&&f>=before&&f<=after){int longfall=f-p->ground>=LONG109;p->y=p->ground=f;p->vy=0;p->grounded=1;return longfall?LONG_LAND109:LAND109;}}
 p->y=after;p->vy=v;return p->y-p->ground>=DROP109?VOID109:STEP109;
}
#endif
