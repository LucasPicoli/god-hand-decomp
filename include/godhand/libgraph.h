/* include/godhand/libgraph.h - the EE graphics library's drawing environment. */
#ifndef GODHAND_LIBGRAPH_H
#define GODHAND_LIBGRAPH_H

/* The scissor area's last column and row, from a SCISSOR register value. (int): retail works the
 * size out in 32 bits (dsll32, dsra32 at 0x39606C to 0x396078). */
#define GS_SCISSOR_X1(scissor) ((int)(((scissor) >> 16) & 0x7FF))
/* (int): as for X1 */
#define GS_SCISSOR_Y1(scissor) ((int)(((scissor) >> 48) & 0x7FF))

/* A drawing environment for GS context 1: eight register values, each followed by its GIF A+D
 * address, as sceGsSetDefDrawEnv fills them in. */
typedef struct sceGsDrawEnv1 {
    unsigned long frame1;           /* 0x00 */
    unsigned long frame1addr;       /* 0x08 */
    unsigned long zbuf1;            /* 0x10 */
    long zbuf1addr;                 /* 0x18 */
    unsigned long xyoffset1;        /* 0x20 */
    long xyoffset1addr;             /* 0x28 */
    unsigned long scissor1;         /* 0x30 */
    long scissor1addr;              /* 0x38 */
    unsigned long prmodecont;       /* 0x40 */
    long prmodecontaddr;            /* 0x48 */
    unsigned long colclamp;         /* 0x50 */
    long colclampaddr;              /* 0x58 */
    unsigned long dthe;             /* 0x60 */
    long dtheaddr;                  /* 0x68 */
    unsigned long test1;            /* 0x70 */
    long test1addr;                 /* 0x78 */
} sceGsDrawEnv1;
typedef char sceGsDrawEnv1_size_check[sizeof(sceGsDrawEnv1) == 0x80 ? 1 : -1];
typedef char sceGsDrawEnv1_xyoffset1_check[(int)&((sceGsDrawEnv1 *)0)->xyoffset1 == 0x20 ? 1 : -1];
typedef char sceGsDrawEnv1_scissor1_check[(int)&((sceGsDrawEnv1 *)0)->scissor1 == 0x30 ? 1 : -1];

/* The same record for GS context 2. */
typedef struct sceGsDrawEnv2 {
    unsigned long frame2;           /* 0x00 */
    unsigned long frame2addr;       /* 0x08 */
    unsigned long zbuf2;            /* 0x10 */
    long zbuf2addr;                 /* 0x18 */
    unsigned long xyoffset2;        /* 0x20 */
    long xyoffset2addr;             /* 0x28 */
    unsigned long scissor2;         /* 0x30 */
    long scissor2addr;              /* 0x38 */
    unsigned long prmodecont;       /* 0x40 */
    long prmodecontaddr;            /* 0x48 */
    unsigned long colclamp;         /* 0x50 */
    long colclampaddr;              /* 0x58 */
    unsigned long dthe;             /* 0x60 */
    long dtheaddr;                  /* 0x68 */
    unsigned long test2;            /* 0x70 */
    long test2addr;                 /* 0x78 */
} sceGsDrawEnv2;
typedef char sceGsDrawEnv2_size_check[sizeof(sceGsDrawEnv2) == 0x80 ? 1 : -1];
typedef char sceGsDrawEnv2_xyoffset2_check[(int)&((sceGsDrawEnv2 *)0)->xyoffset2 == 0x20 ? 1 : -1];
typedef char sceGsDrawEnv2_scissor2_check[(int)&((sceGsDrawEnv2 *)0)->scissor2 == 0x30 ? 1 : -1];

/* The library's own state (D_003F8560): what sceGsResetGraph set and the vertical-sync callback. */
typedef struct sceGsGParam {
    short sceGsInterMode;       /* 0x0 */
    short sceGsOutMode;         /* 0x2 */
    short sceGsFFMode;          /* 0x4 */
    short sceGsVersion;         /* 0x6 */
    int (*sceGsVSCfunc)(int);   /* 0x8 */
    int sceGsVSCid;             /* 0xC the callback's interrupt handler id */
} sceGsGParam;
typedef char sceGsGParam_size_check[sizeof(sceGsGParam) == 0x10 ? 1 : -1];

int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm);
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);
/* sceGsSetHalfOffset for context 2's xyoffset2. */
void func_003960D0(sceGsDrawEnv2 *draw, short centerx, short centery, short halfoff);

#endif
