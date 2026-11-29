#ifndef ETD_VIEW85_H
#define ETD_VIEW85_H
/* Conservative source AABB cull. Coordinates bounded by sector validation.
 * Corner transform rounding is covered by four depth units and 1024 side
 * plane units. A zero far range preserves the gameplay projection. */
#define OBJECT85_RADIUS 400
static inline int view85_box(const QuestShot*s,const int lo[3],const int hi[3],int far){
 unsigned all=far?63u:31u;
 for(unsigned k=0;k<8;k++){
  int p[3];qc_transform(((k&1)?hi[0]:lo[0])-s->position[0],((k&2)?hi[1]:lo[1])-s->position[1],((k&4)?hi[2]:lo[2])-s->position[2],s->sn,s->cs,s->ps,s->pc,p);
  int x=220*p[0],y=220*p[1],zx=160*p[2],zy=120*p[2];
  unsigned m=(p[2]<124?1u:0u)|(x+zx< -1024?2u:0u)|(zx-x< -1024?4u:0u)|(y+zy< -1024?8u:0u)|(zy-y< -1024?16u:0u)|(far&&p[2]>far+4?32u:0u);
  all&=m;if(!all)return 1;
 }return 0;
}
static inline int view85_actor(const QuestShot*s,int x,int y,int z,int r,int far){int lo[3]={x-r,y-r,z-r},hi[3]={x+r,y+r,z+r};return view85_box(s,lo,hi,far);}
#endif
