#include "death108.h"
#include "rewards107.h"
volatile U72 pending106;
U72 snapshot_error106;
static int live109(U72 w,const Live106*l){if(!shape106(l,w))return 0;const B72*gv=w?dojo_g107:hub_g107;for(U72 i=0;i<l->ng;i++)if(l->gv[i]!=gv[i])return 0;if(w)for(U72 i=0;i<l->nb;i++)if(l->bv[i]!=dojo_b107[i])return 0;return 1;}
void resume109(U72 w,const Live106*l){if(w>=2||SESSION72->world!=w||pending106!=w+1)return;if(!live109(w,l)||(SESSION72->slot[w].size&&!restore106(SESSION72,w,l)))snapshot_error106=1;pending106=0;}
void checkpoint109(U72 w,const Live106*l){if(w>=2||SESSION72->world!=w||pending106||snapshot_error106)return;if(!live109(w,l)||!capture106(SESSION72,w,l))snapshot_error106=1;}
void respawn109(U72 w,const Live106*l){if(w>=2)return;if(!live109(w,l)||!death108(SESSION72,w,l,pending106,snapshot_error106))snapshot_error106=1;}
