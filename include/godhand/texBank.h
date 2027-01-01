/* include/godhand/texBank.h - the texture bank effects look textures up in. */
#ifndef GODHAND_TEXBANK_H
#define GODHAND_TEXBANK_H

#include "godhand/tim2.h"

extern char D_004664A0[];               /* the bank */

/* Print the bank's debug counts (0012e990.c). */
void func_00150AA8(char *self);

/* One texture's TEX0 value, one copy for each half of the double buffers. */
typedef struct TexBuf {
    long buf[2];
} TexBuf;
/* The bank's TEX0 table, at D_004664A0 + 0x3DC88: what func_00151368 reads (001347e8.c). */
extern TexBuf D_004A4128[];

/* The index of texture name in the bank, loaded if need be (00151398.c). */
int func_00151398(char *bank, unsigned int name, int type);
/* Texture id's TEX0 value for this frame (001347e8.c). */
long func_00151368(char *bank, int id);
/* *w and *h = the texture size in the TEX0 value at tex0 (00126770.c). */
void func_002D5080(long *tex0, int *w, int *h);

#define IMAGEUP_MAX  0x280              /* uploads the list can hold (0x150DFC) */

/* One image-upload packet: DMA and VIF tags, then BITBLTBUF and TRXREG copied
 * from the upload block, then the IMAGE data tag. SN long long is 128-bit. */
typedef struct ImageUpPkt {
    unsigned long tag0;                 /* 0x00 */
    int unk08;
    int vif;                            /* 0x0C */
    union {
        long long qw[5];                /* 0x10 */
        struct {
            unsigned long gifTag[2];    /* 0x10 */
            unsigned int bitbltbufSrc;  /* 0x20 */
            unsigned int bitbltbufDst;  /* 0x24 BITBLTBUF destination half */
        } r;
    } u;
    unsigned long giftag;               /* 0x60 */
    char unk68[8];
    unsigned long dataTag;              /* 0x70 */
    char unk78[4];
    int endTag;                         /* 0x7C */
    char unk80[0x40];                   /* 0x80 */
} ImageUpPkt;                           /* 0xC0 */

typedef char ImageUpPkt_dst_check[(int)&((ImageUpPkt *)0)->u.r.bitbltbufDst == 0x24 ? 1 : -1];
typedef char ImageUpPkt_giftag_check[(int)&((ImageUpPkt *)0)->giftag == 0x60 ? 1 : -1];
typedef char ImageUpPkt_dataTag_check[(int)&((ImageUpPkt *)0)->dataTag == 0x70 ? 1 : -1];
typedef char ImageUpPkt_endTag_check[(int)&((ImageUpPkt *)0)->endTag == 0x7C ? 1 : -1];
typedef char ImageUpPkt_size_check[sizeof(ImageUpPkt) == 0xC0 ? 1 : -1];

/* The image upload list: a count, then one slot per upload with a packet
 * for each frame buffer. 0x3C040 bytes up to the end of the slots. */
typedef struct ImageUpList {
    char unk00[0x3C];
    int num;                            /* 0x3C uploads queued (lw at 0x150DF8) */
    ImageUpPkt slot[IMAGEUP_MAX][2];    /* 0x40 */
} ImageUpList;

typedef char ImageUpList_num_check[(int)&((ImageUpList *)0)->num == 0x3C ? 1 : -1];
typedef char ImageUpList_slot_check[(int)&((ImageUpList *)0)->slot == 0x40 ? 1 : -1];

/* Queue one image or CLUT upload from blk. mode 0 adds dbp to the copied TBP;
 * mode 1 writes dbp | 0x10000. -1 when the list is full, or when SYS_NO_IMAGEUP
 * is set and mode is not negative; else 0. */
int ImageUpList_addBlock(ImageUpList *list, TexUpBlock *blk, int dbp, int mode, int kind);

#endif
