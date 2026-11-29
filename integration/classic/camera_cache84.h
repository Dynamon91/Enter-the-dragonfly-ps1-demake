#ifndef ETD_CAMERA_CACHE84_H
#define ETD_CAMERA_CACHE84_H
/* M29-specific adapter. Include after Cache18, CacheAsync81 and QuestShot.
 * Conservative fixed-point frustum selection, adapted far range. */
#define QC84_FAR 3072
static inline int qc84_box(const QuestShot*s,const int lo[3],const int hi[3]){
 int best[6]={-2147483647,-2147483647,-2147483647,-2147483647,-2147483647,-2147483647};
 for(unsigned k=0;k<8;k++){int p[3];qc_transform(((k&1)?hi[0]:lo[0])-s->position[0],((k&2)?hi[1]:lo[1])-s->position[1],((k&4)?hi[2]:lo[2])-s->position[2],s->sn,s->cs,s->ps,s->pc,p);int d[6]={p[2]-128,220*p[0]+160*p[2],160*p[2]-220*p[0],220*p[1]+120*p[2],120*p[2]-220*p[1],QC84_FAR-p[2]};for(unsigned j=0;j<6;j++)if(d[j]>best[j])best[j]=d[j];}
 for(unsigned j=0;j<6;j++)if(best[j] < ((j==0||j==5)?-4:-1024))return 0;return 1;
}
static int qc84_select(const U8*idx,U32 len,unsigned shot,int*out){if(!idx||!out||shot>=3||len!=16+BLOCKS18*60||rd18(idx)!=0x49445445u||rd18(idx+8)!=BLOCKS18||rd18(idx+12)!=2048)return -1;int n=0;for(int i=0;i<BLOCKS18;i++){const U8*e=idx+16+i*60;if(!(e[52]|e[53]))continue;int lo[3],hi[3];for(int j=0;j<3;j++){lo[j]=(int)rd18(e+28+4*j);hi[j]=(int)rd18(e+40+4*j);if(lo[j]<-200000||hi[j]>200000||lo[j]>hi[j])return -1;}if(qc84_box(quest_shots+shot,lo,hi)){if(n==CAP18)return -1;out[n++]=i;}}return n;}
static int qc84_begin(Cache18*c,const U8*idx,U32 len,unsigned shot){cache23_cancel(c);int n=qc84_select(idx,len,shot,c->plan_ids);if(n<=0)return 0;U32 total=0;for(int j=0;j<n;j++){U32 s=blocksize22(idx,c->plan_ids[j]);if(!s||s>ARENA22-total)return 0;total+=s;}if(!reserve24(c,idx,n)){discard24(c);compact24(c);if(!reserve24(c,idx,n)){discard24(c);return 0;}}c->plan_ax=200001;c->plan_az=(int)shot;c->plan_count=n;c->plan_done=0;c->plan_total=total;c->plan_valid=1;advance24(c);return 1;}
typedef struct {int preparing,failed,cancel;} CameraCache84;
static int qc84_ready(const Cache18*c,unsigned shot){return c->plan_valid&&c->plan_ax==200001&&c->plan_az==(int)shot&&c->plan_done==c->plan_count;}
static int qc84_prepare(CameraCache84*q,Cache18*c,CacheAsync81*a,const U8*idx,U32 len,unsigned shot){if(q->failed==(int)shot+1)return -1;if(a->pending)return 0;if(!qc84_begin(c,idx,len,shot)){q->failed=(int)shot+1;return -1;}q->preparing=(int)shot+1;return 1;}
static int qc84_cancel(CameraCache84*q,Cache18*c,CacheAsync81*a,const CacheIo81*io){if(a->pending){int r=io->poll(io->ctx);if(!r)return 0;a->pending=0;if(r<0)c->failures++;}cache23_cancel(c);q->failed=q->preparing;q->preparing=q->cancel=0;return 1;}
#endif
