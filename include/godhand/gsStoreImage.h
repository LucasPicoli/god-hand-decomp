/* include/godhand/gsStoreImage.h - libgraph's GIF tag and its two image packets: one sends an image
 * to GS memory (sceGsSetDefLoadImage fills it in, 00395430.c), the other reads one back
 * (sceGsSetDefStoreImage, 00395618.c). */
#ifndef GODHAND_GSSTOREIMAGE_H
#define GODHAND_GSSTOREIMAGE_H

#include "godhand/eetypes.h"

typedef struct sceGifTag {
    u_long NLOOP:15;
    u_long EOP:1;
    u_long pad16:16;
    u_long ID:14;
    u_long PRE:1;
    u_long PRIM:11;
    u_long FLG:2;
    u_long NREG:4;
    u_long REGS0:4;
    u_long REGS1:4;
    u_long REGS2:4;
    u_long REGS3:4;
    u_long REGS4:4;
    u_long REGS5:4;
    u_long REGS6:4;
    u_long REGS7:4;
    u_long REGS8:4;
    u_long REGS9:4;
    u_long REGS10:4;
    u_long REGS11:4;
    u_long REGS12:4;
    u_long REGS13:4;
    u_long REGS14:4;
    u_long REGS15:4;
} sceGifTag;

typedef struct sceGsLoadImage {
    sceGifTag giftag;                   /* 0x00 A+D, 4 registers */
    u_long    bitbltbuf;                /* 0x10 register values, each followed by its address */
    long      bitbltbufaddr;            /* 0x18 */
    u_long    trxpos;                   /* 0x20 */
    long      trxposaddr;               /* 0x28 */
    u_long    trxreg;                   /* 0x30 */
    long      trxregaddr;               /* 0x38 */
    u_long    trxdir;                   /* 0x40 */
    long      trxdiraddr;               /* 0x48 */
    sceGifTag giftag2;                  /* 0x50 IMAGE, NLOOP quadwords */
} sceGsLoadImage;
typedef char sceGsLoadImage_size_check[sizeof(sceGsLoadImage) == 0x60 ? 1 : -1];

typedef struct sceGsStoreImage {
    u_int     vifcode[4];               /* 0x00 NOP, MSKPATH3, FLUSHA, DIRECT 6 */
    sceGifTag giftag;                   /* 0x10 A+D, 5 registers */
    u_long    bitbltbuf;                /* 0x20 register values, each followed by its address */
    long      bitbltbufaddr;            /* 0x28 */
    u_long    trxpos;                   /* 0x30 */
    long      trxposaddr;               /* 0x38 */
    u_long    trxreg;                   /* 0x40 */
    long      trxregaddr;               /* 0x48 */
    u_long    finish;                   /* 0x50 */
    long      finishaddr;               /* 0x58 */
    u_long    trxdir;                   /* 0x60 */
    long      trxdiraddr;               /* 0x68 */
} sceGsStoreImage;
typedef char sceGsStoreImage_size_check[sizeof(sceGsStoreImage) == 0x70 ? 1 : -1];

#define SCE_GS_BITBLTBUF (0x50)
#define SCE_GS_TRXPOS    (0x51)
#define SCE_GS_TRXREG    (0x52)
#define SCE_GS_TRXDIR    (0x53)
#define SCE_GS_FINISH    (0x61)

#define SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u_long)(sbp)         | ((u_long)(sbw) << 16) | \
    ((u_long)(spsm) << 24) | ((u_long)(dbp) << 32) | \
    ((u_long)(dbw) << 48)  | ((u_long)(dpsm) << 56))

#define SCE_GS_SET_TRXPOS(ssax, ssay, dsax, dsay, dir) \
    ((u_long)(ssax)        | ((u_long)(ssay) << 16) | \
    ((u_long)(dsax) << 32) | ((u_long)(dsay) << 48) | ((u_long)(dir) << 59))

#define SCE_GS_SET_TRXREG(rrw, rrh) \
    ((u_long)(rrw) | ((u_long)(rrh) << 32))

/* Fill the packet in for a rrw by rrh image of format dpsm; returns its size in quadwords. */
int sceGsSetDefLoadImage(sceGsLoadImage *di, short dbp, short dbw, short dpsm, short dsax,
                         short dsay, short rrw, short rrh);
/* Send the packet, then the image at srcaddr; -1 on a timeout. */
int sceGsExecLoadImage(sceGsLoadImage *lp, void *srcaddr);

/* Fill the packet in for a rrw by rrh image of format spsm; returns its size in quadwords. */
int sceGsSetDefStoreImage(sceGsStoreImage *sg, short sbp, short sbw, short spsm, short ssax,
                          short ssay, short rrw, short rrh);
/* Send the packet and store the image at dstaddr; -1 on a timeout. */
int sceGsExecStoreImage(sceGsStoreImage *sp, u_long128 *dstaddr);

#endif
