#ifndef DOJO_CAPTURE86_IDS_H
#define DOJO_CAPTURE86_IDS_H
/* Source-backed identities from Dojo EDF directory 1131/payload 734.
 * Do not use ordinal labels. Coordinates follow +X,-Y,+Z native convention.
 * This is data for the future unified integration, not a gameplay integration. */
typedef struct { int spawn[3],anchor[3]; unsigned short caught,found; unsigned char speed,green; } DojoCapture86;
static const DojoCapture86 dojo_capture86[5]={
{{12439,-2152,-11035},{10293,-2500,-15909},201,212,16,0},
{{8600,-19,4936},{9938,-29,7506},202,213,26,1},
{{-9835,-614,-6577},{-15736,-614,-11495},203,214,24,0},
{{-21050,397,6033},{-20376,150,8980},205,216,26,1},
{{-8969,-1993,-13994},{-6058,-1847,-15575},206,217,26,0}
};
#endif
