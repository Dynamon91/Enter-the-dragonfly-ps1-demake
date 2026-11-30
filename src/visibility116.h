#ifndef VISIBILITY116_H
#define VISIBILITY116_H
/* Validated block header contains exact local min/max for every vertex. */
static int visible116(const U8 *b,const U32 *m,int cx,int cy,int cz,int sn,int cs){
 unsigned all=31;
 for(int i=0;i<8;i++){
  Point p=camera_space((int)m[4]+s18(b+40+(i&1?6:0)),(int)m[5]+s18(b+42+(i&2?6:0)),(int)m[6]+s18(b+44+(i&4?6:0)),cx,cy,cz,sn,cs);
  unsigned mask=0;for(int j=0;j<5;j++)if(clipdist(p,j)<-1024)mask|=1u<<j;
  all&=mask;if(!all)return 1;
 }
 return 0;
}
#endif
