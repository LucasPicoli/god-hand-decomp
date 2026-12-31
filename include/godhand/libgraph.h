/* include/godhand/libgraph.h - the EE graphics library's drawing environment. */
#ifndef GODHAND_LIBGRAPH_H
#define GODHAND_LIBGRAPH_H

#include "godhand/gsStoreImage.h"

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

/* A frame buffer's address and width, as in the DISPFB and FRAME registers. */
typedef struct sceGsDispFb {
    u_long FBP:9;
    u_long FBW:6;
    u_long PSM:5;
    u_long pad20:12;
    u_long DBX:11;
    u_long pad43:5;
    u_long DBY:11;
    u_long pad59:5;
} sceGsDispFb;
typedef struct sceGsFrame {
    u_long FBP:9;
    u_long FBW:6;
    u_long pad15:1;
    u_long PSM:6;
    u_long pad22:10;
    u_long FBMSK:32;
} sceGsFrame;

/* A display environment. */
typedef struct sceGsDispEnv {
    u_long pmode;                   /* 0x00 */
    u_long smode2;                  /* 0x08 */
    sceGsDispFb dispfb;             /* 0x10 */
    u_long display;                 /* 0x18 */
    u_long bgcolor;                 /* 0x20 */
} sceGsDispEnv;

/* A packet that clears the screen with a sprite. */
typedef struct sceGsClear {
    u_long testa;                   /* 0x00 */
    long testaaddr;                 /* 0x08 */
    u_long prim;                    /* 0x10 */
    long primaddr;                  /* 0x18 */
    u_long rgbaq;                   /* 0x20 */
    long rgbaqaddr;                 /* 0x28 */
    u_long xyz2a;                   /* 0x30 */
    long xyz2aaddr;                 /* 0x38 */
    u_long xyz2b;                   /* 0x40 */
    long xyz2baddr;                 /* 0x48 */
    u_long testb;                   /* 0x50 */
    long testbaddr;                 /* 0x58 */
} sceGsClear;

/* A double buffer for both contexts (func_00396158 fills it in, sceGsSwapDBuff shows it). */
typedef struct sceGsDBuffDc {
    sceGsDispEnv disp[2];           /* 0x000 */
    sceGifTag giftag0;              /* 0x050 */
    sceGsDrawEnv1 draw1;            /* 0x060 */
    sceGsDrawEnv2 draw2;            /* 0x0E0 */
    sceGsClear clear;               /* 0x160 */
    sceGifTag giftag1;              /* 0x1C0 */
    sceGsDrawEnv1 draw1b;           /* 0x1D0 */
    sceGsDrawEnv2 draw2b;           /* 0x250 */
    sceGsClear clearb;              /* 0x2D0 */
} sceGsDBuffDc;
typedef char sceGsDBuffDc_giftag1_check[(int)&((sceGsDBuffDc *)0)->giftag1 == 0x1C0 ? 1 : -1];

/* The library's own state (D_003F8560): what sceGsResetGraph set and the vertical-sync callback. */
typedef struct sceGsGParam {
    short sceGsInterMode;       /* 0x0 */
    short sceGsOutMode;         /* 0x2 */
    short sceGsFFMode;          /* 0x4 */
    short sceGsVersion;         /* 0x6 */
    int (*sceGsVSCfunc)(int);   /* 0x8 */
    int sceGsVSCid;             /* 0xC the callback's interrupt handler id */
} __attribute__((aligned(8))) sceGsGParam;
typedef char sceGsGParam_size_check[sizeof(sceGsGParam) == 0x10 ? 1 : -1];

/* Wait for the next vblank; mode is not read. Returns the GS FIELD bit. */
int sceGsSyncV(int mode);

int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm);
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);
/* sceGsSetHalfOffset for context 2's xyoffset2. */
void func_003960D0(sceGsDrawEnv2 *draw, short centerx, short centery, short halfoff);

#endif
