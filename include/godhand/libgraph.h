/* include/godhand/libgraph.h - the EE graphics library's drawing environment. */
#ifndef GODHAND_LIBGRAPH_H
#define GODHAND_LIBGRAPH_H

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

int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm);
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);

#endif
