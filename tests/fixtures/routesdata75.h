#ifndef TEST_ROUTES75_H
#define TEST_ROUTES75_H
/* Synthetic fixtures only; never use these as original flight paths. */
#define DF_COUNT63 3
static const struct {int x,y,z;} dfplace63[3]={{0,0,0},{100,200,-300},{0,0,0}};
static int routes75[3][5]={{0,4,0,17,2000},{4,4,2,31,1000},{0,0,0,0,0}};
static int routepoints75[8][3]={{100,0,0},{100,100,100},{-100,100,100},{0,0,0},{-300,200,100},{30,100,-400},{0,0,0},{100,200,-300}};
#endif
