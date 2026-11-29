#ifndef SELECTOR97_H
#define SELECTOR97_H
#include "volume78.h"
#define SEL_UP97 16u
#define SEL_DOWN97 64u
#define SEL_CROSS97 16384u
#define SEL_START97 8u
typedef struct {U72 choice,previous,error;} Selector97;
/* Pending travel takes precedence over menu input. Preserve arrival on retry. */
static int select97(Selector97*m,const Session72*s,U72 keys){U72 edge=keys&~m->previous;m->previous=keys;if(s->requested>=1&&s->requested<=LEVEL72_COUNT){m->choice=s->requested-1;return (int)m->choice;}if(edge&SEL_UP97)m->choice=(m->choice+9)%10;if(edge&SEL_DOWN97)m->choice=(m->choice+1)%10;return edge&(SEL_CROSS97|SEL_START97)?(int)m->choice:-1;}
#endif
