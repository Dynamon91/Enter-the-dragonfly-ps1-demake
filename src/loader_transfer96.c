#include "loader_transfer96.h"
extern int cd17_read(void*,U72,U72,B72*);
extern void launch72(void);
static B72 stage96[2048] __attribute__((aligned(4)));
static int read96(void*c,U72 l,B72*p){return cd17_read(c,l,1,p);}
/* Resident menu calls only after hardware quiescence. On success never returns. */
int open_world96(const Volume78*volumes,U72 disc_sectors,U72 world){
 if(!volumes||world>=LEVEL72_COUNT)return 0;
 Disc78 d={read96,0,disc_sectors};
 if(!transfer96(SESSION72,&d,volumes+world,world,stage96,(volatile B72*)0xa0010000u,WORLD72_LIMIT-WORLD72_LOAD))return 0;
 launch72();return 0;
}
