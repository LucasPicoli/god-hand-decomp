/* include/godhand/cFontPkt.h - the packet func_002A4FD8 builds to upload a font texture.
 *
 * SN units only: the quadwords are SN's 128-bit long long. Field names are ours. */
#ifndef GODHAND_CFONTPKT_H
#define GODHAND_CFONTPKT_H

#include "godhand/gsPacket.h"
#include "godhand/tim2.h"

/* One upload of func_002A4FD8's packet: five quadwords of register set-up copied from the entry's
 * data, a reference to the image that follows them, then TEXFLUSH. GsLoadImagePacket's chain with
 * one quadword less of set-up. */
typedef struct FontUploadPkt {
    unsigned long dmaTag;               /* 0x00 cnt, 5 qwords */
    int vifFlush;                       /* 0x08 */
    int vifDirect;                      /* 0x0C DIRECT 5 */
    union {
        long long qw[5];                /* 128-bit in SN */
        struct {
            unsigned long gifTag[2];    /* 0x10 A+D, 4 registers */
            unsigned int bitbltbufSrc;  /* 0x20 BITBLTBUF source half */
            unsigned int bitbltbufDst;  /* 0x24 BITBLTBUF destination half */
        } r;
    } u;
    unsigned long refTag;               /* 0x60 ref to the image */
    int vifFlushImage;                  /* 0x68 */
    int vifDirectImage;                 /* 0x6C DIRECT qwc */
    unsigned long endTag;               /* 0x70 cnt, 2 qwords */
    int endVifFlush;                    /* 0x78 */
    int endVifDirect;                   /* 0x7C DIRECT 2 */
    unsigned long endGifTag[2];         /* 0x80 A+D, 1 register */
    GsAd texflush;                      /* 0x90 */
} FontUploadPkt;
typedef char FontUploadPkt_size_check[sizeof(FontUploadPkt) == 0xA0 ? 1 : -1];

/* The packet: the image, the CLUT, then the registers the text is drawn with. */
typedef struct FontTexPkt {
    FontUploadPkt image;                /* 0x000 */
    FontUploadPkt clut;                 /* 0x0A0 */
    unsigned long dmaTag;               /* 0x140 cnt, 7 qwords */
    int vifFlush;                       /* 0x148 */
    int vifDirect;                      /* 0x14C DIRECT 7 */
    unsigned long gifTag[2];            /* 0x150 A+D, 6 registers */
    GsAd texflush;                      /* 0x160 */
    GsAd alpha;                         /* 0x170 */
    GsAd test;                          /* 0x180 */
    GsAd clamp;                         /* 0x190 */
    GsTex0 tex0;                        /* 0x1A0 */
    unsigned long tex0Addr;             /* 0x1A8 */
    GsAd tex1;                          /* 0x1B0 */
} FontTexPkt;
typedef char FontTexPkt_size_check[sizeof(FontTexPkt) == 0x1C0 ? 1 : -1];

#endif
