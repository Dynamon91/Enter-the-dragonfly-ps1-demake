#ifndef ETD_QUEST_DECODE83_H
#define ETD_QUEST_DECODE83_H
#include "quest_anim.h"
#include "quest_packed83.h"
/* Shared four-frame cache. Pin requested samples before replacing unrelated entries. */
typedef struct {int8_t data[4][QA83_MAX];uint8_t key[4];uint32_t decodes,hits;} PoseCache83;
static inline int qa83_unpack(unsigned model,unsigned frame,int8_t*out){if(model>=3||frame>=12)return 0;unsigned p=qa83_offsets[model][frame],end=qa83_offsets[model][frame+1],n=qa83_stride[model],done=0;while(p<end){unsigned tag=qa83_blob[p++],len=(tag&127)+1;if(len>n-done)return 0;if(tag&128){if(len>end-p)return 0;for(unsigned j=0;j<len;j++){unsigned x=qa83_blob[p++];out[done++]=(int8_t)(x<128?(int)x:(int)x-256);}}else for(unsigned j=0;j<len;j++)out[done++]=0;}return done==n;}
static inline int qa83_prepare(PoseCache83*c,unsigned model,QuestSample idle,QuestSample talk,unsigned blend,const int8_t**out,void(*yield)(void)){if(model>=3||idle.a>=12||idle.b>=12||talk.a>=12||talk.b>=12||blend>256)return 0;unsigned frames[4]={idle.a,idle.b,talk.a,talk.b},count=blend?4:2,mask=0;int slots[4]={-1,-1,-1,-1};for(unsigned i=0;i<count;i++)for(unsigned j=0;j<4;j++)if(c->key[j]==1+model*12+frames[i]){slots[i]=j;mask|=1u<<j;c->hits++;break;}for(unsigned i=0;i<count;i++){/* Reuse a frame decoded earlier in this request. */if(slots[i]<0)for(unsigned k=0;k<i;k++)if(frames[k]==frames[i]){slots[i]=slots[k];c->hits++;break;}if(slots[i]<0){unsigned j=0;while(j<4&&(mask&(1u<<j)))j++;if(j==4)return 0;c->key[j]=0;if(!qa83_unpack(model,frames[i],c->data[j]))return 0;c->key[j]=(uint8_t)(1+model*12+frames[i]);slots[i]=j;mask|=1u<<j;c->decodes++;if(yield)yield();}out[i]=c->data[slots[i]];}return 1;}
static inline int qa83_component(const int8_t*const*p,unsigned off,QuestSample idle,QuestSample talk,unsigned blend){int a=qa_lerp(p[0][off],p[1][off],idle.w);if(!blend)return a;return qa_lerp(a,qa_lerp(p[2][off],p[3][off],talk.w),blend);}
#endif
