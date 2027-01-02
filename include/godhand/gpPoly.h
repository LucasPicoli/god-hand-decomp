/* include/godhand/gpPoly.h - the packets of the Gp quad builders (Gp_draw_polyFT4,
 * Gp_draw_polyG4) and their two vertex steps. */
#ifndef GODHAND_GPPOLY_H
#define GODHAND_GPPOLY_H

#include "godhand/gsPacket.h"
#include "godhand/sceVu0.h"
#include "godhand/tim2.h"
#include "godhand/cVecType.h"

struct cScrTexCfg;

/* A float read as its bit pattern (the Q of RGBAQ). */
typedef union FloatBits {
    float f;
    unsigned int u;
} FloatBits;

/* An A+D entry for the ST register, its data written as two floats. */
typedef struct GsAdSt {
    float s;
    float t;
    unsigned long addr;
} GsAdSt;

/* A textured vertex: its texel position, then its GS position. */
typedef struct GpPolyVtx {
    GsAdSt st;                          /* 0x00 */
    GsAd xyz;                           /* 0x10 XYZ3 for the first vertex of a strip, else XYZ2 */
} GpPolyVtx;

/* The end of a draw packet: its DMA end tag and two VIF words. */
typedef struct GpEndTag {
    unsigned long tag;                  /* 0x00 */
    unsigned int vif[2];                /* 0x08 */
} GpEndTag;

/* The textured quad packet: the texture upload, the drawing environment and
 * one GIF list of four textured vertices. */
typedef struct GpPolyFT4Pkt {
    GsLoadImagePacket upload[2];             /* 0x000 image and CLUT, from the TIM2 loaders */
    unsigned long dmaTag;               /* 0x160 */
    unsigned int vifFlush;              /* 0x168 */
    unsigned int vifDirect;             /* 0x16C */
    unsigned long envTag[2];            /* 0x170 */
    GsAd texflush;                      /* 0x180 */
    GsAd alpha;                         /* 0x190 */
    GsAd test;                          /* 0x1A0 */
    GsAd clamp;                         /* 0x1B0 */
    GsAd tex0;                          /* 0x1C0 */
    GsAd tex1;                          /* 0x1D0 */
    unsigned long primTag[2];           /* 0x1E0 */
    GsAd rgbaq;                         /* 0x1F0 */
    GpPolyVtx vtx[4];                   /* 0x200 */
    unsigned long endTag;               /* 0x280 */
    unsigned int endVif[2];             /* 0x288 */
} GpPolyFT4Pkt;                         /* 0x290 */

/* The quad packet: the drawing environment and one GIF list of four coloured vertices. */
typedef struct GpPolyG4Pkt {
    unsigned long dmaTag;               /* 0x00 */
    unsigned int vifFlush;              /* 0x08 */
    unsigned int vifDirect;             /* 0x0C */
    unsigned long envTag[2];            /* 0x10 */
    GsAd texflush;                      /* 0x20 */
    GsAd alpha;                         /* 0x30 */
    GsAd test;                          /* 0x40 */
    unsigned long primTag[2];           /* 0x50 */
    struct {
        GsAd rgbaq;
        GsAd xyz;
    } vtx[4];                           /* 0x60 */
} GpPolyG4Pkt;                          /* 0xE0 */

/* The textured sprite packet: the texture upload, the drawing environment and
 * one GIF list of the colour and the two corners with their texel positions. */
typedef struct GpTexSpritePkt {
    GsLoadImagePacket upload[2];        /* 0x000 image and CLUT, from the TIM2 loaders */
    unsigned long dmaTag;               /* 0x160 */
    unsigned int vifFlush;              /* 0x168 */
    unsigned int vifDirect;             /* 0x16C */
    unsigned long envTag[2];            /* 0x170 */
    GsAd texflush;                      /* 0x180 */
    GsAd alpha;                         /* 0x190 */
    GsAd test;                          /* 0x1A0 */
    GsAd clamp;                         /* 0x1B0 */
    GsAd tex0;                          /* 0x1C0 */
    GsAd tex1;                          /* 0x1D0 */
    unsigned long primTag[2];           /* 0x1E0 */
    GsAd rgbaq;                         /* 0x1F0 */
    GsAdSt st0;                         /* 0x200 */
    GsAd xyz0;                          /* 0x210 */
    GsAdSt st1;                         /* 0x220 */
    GsAd xyz1;                          /* 0x230 */
    unsigned long endTag;               /* 0x240 */
    unsigned int endVifFlush;           /* 0x248 */
    unsigned int endVifNop;             /* 0x24C */
} GpTexSpritePkt;                       /* 0x250 */
typedef char GpTexSpritePkt_size_check[sizeof(GpTexSpritePkt) == 0x250 ? 1 : -1];
typedef char GpTexSpritePkt_st0_check[(int)&((GpTexSpritePkt *)0)->st0 == 0x200 ? 1 : -1];
typedef char GpTexSpritePkt_endTag_check[(int)&((GpTexSpritePkt *)0)->endTag == 0x240 ? 1 : -1];

/* The triangle packet: the drawing environment and one GIF list of the
 * colour and three vertices. Retail allocates 0xA0 bytes (0x15B4F4). */
typedef struct GpPoly3Pkt {
    unsigned long dmaTag;               /* 0x00 */
    unsigned int vifFlush;              /* 0x08 */
    unsigned int vifDirect;             /* 0x0C */
    unsigned long envTag[2];            /* 0x10 */
    GsAd texflush;                      /* 0x20 */
    GsAd alpha;                         /* 0x30 */
    GsAd test;                          /* 0x40 */
    unsigned long primTag[2];           /* 0x50 */
    GsAd rgbaq;                         /* 0x60 */
    GsAd xyz0;                          /* 0x70 */
    GsAd xyz1;                          /* 0x80 */
    GsAd xyz2;                          /* 0x90 */
} GpPoly3Pkt;                           /* 0xA0 */
typedef char GpPoly3Pkt_size_check[sizeof(GpPoly3Pkt) == 0xA0 ? 1 : -1];
typedef char GpPoly3Pkt_rgbaq_check[(int)&((GpPoly3Pkt *)0)->rgbaq == 0x60 ? 1 : -1];

/* The flat sprite packet: the drawing environment and one GIF list of the
 * colour and the two corners with their texel positions. */
typedef struct GpFlatSpritePkt {
    unsigned long dmaTag;               /* 0x00 */
    unsigned int vifFlush;              /* 0x08 */
    unsigned int vifDirect;             /* 0x0C */
    unsigned long envTag[2];            /* 0x10 */
    GsAd test;                          /* 0x20 */
    unsigned long primTag[2];           /* 0x30 */
    GsAd rgbaq;                         /* 0x40 */
    GsAdSt st0;                         /* 0x50 */
    GsAd xyz0;                          /* 0x60 */
    GsAdSt st1;                         /* 0x70 */
    GsAd xyz1;                          /* 0x80 */
    unsigned long endTag;               /* 0x90 */
    unsigned int endVifFlush;           /* 0x98 */
    unsigned int endVifNop;             /* 0x9C */
} GpFlatSpritePkt;                      /* 0xA0 */
typedef char GpFlatSpritePkt_size_check[sizeof(GpFlatSpritePkt) == 0xA0 ? 1 : -1];
typedef char GpFlatSpritePkt_primTag_check[(int)&((GpFlatSpritePkt *)0)->primTag == 0x30 ? 1 : -1];
typedef char GpFlatSpritePkt_endTag_check[(int)&((GpFlatSpritePkt *)0)->endTag == 0x90 ? 1 : -1];

/* Queues a textured triangle strip of the n vertices v, with the texel positions s[i], t[i]
 * (0015c410.c). Returns the packet, which has a vertex for each of v, or 0. */
GpPolyFT4Pkt *func_0015C410(cVec *v, float *s, float *t, unsigned int n, unsigned int color,
                            int screen, void *tex, unsigned int tbp, int cbp,
                            struct cScrTexCfg *cfg, int kind, int prio);

/* The two helpers: with the libvu0 calls written in the builders' loops, the compiler walks a
 * pointer through the output array where retail adds i * 16 to a kept base (0x15BF3C and 0x15BF90,
 * 0x15CE1C and 0x15CE70): 452 instructions for 455, and 270 for 274. */

/* Projects one vertex to GS coordinates through the matrix. */
static __inline__ void gpProject(int *dst, float (*mtx)[4], float *src)
{
    sceVu0RotTransPers(dst, mtx, src, 0);
}

/* Converts one vertex that is already a screen position to GS fixed point. */
static __inline__ void gpToFixed(int *dst, float *src)
{
    sceVu0FTOI4Vector(dst, src);
}

#endif /* GODHAND_GPPOLY_H */
