/* include/godhand/texBank.h - the texture bank effects look textures up in. */
#ifndef GODHAND_TEXBANK_H
#define GODHAND_TEXBANK_H

#include "godhand/GsImageObj.h"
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

/* One texture the bank has loaded (func_00151398). */
typedef struct TexBankEnt {
    unsigned int name;                  /* 0x00 the texture file, as looked up; -1: free */
    unsigned int tbp;                   /* 0x04 where its images went in GS memory */
    unsigned int cbp;                   /* 0x08 where its CLUTs went */
    int index;                          /* 0x0C its first TEX0 in the table */
} TexBankEnt;

/* GS memory the bank fills: the next free addresses, in blocks of 256 bytes. */
typedef struct TexBankMem {
    unsigned int tbp;                   /* 0x00 images */
    unsigned int cbp;                   /* 0x04 CLUTs */
    int unk08;
} TexBankMem;

#define TEXBANK_NAME_MAX    150
#define TEXBANK_TEX0_MAX    450         /* printed as the limit (0x150ACC) */

/* The texture bank. The names and addresses are by kind: the type func_00151398 takes is 0 for
 * the first, 2 for the second and 1 for the third. */
typedef struct TexBankData {
    ImageUpList images;                         /* 0x00000 */
    TexBankEnt name[3][TEXBANK_NAME_MAX];       /* 0x3C040 */
    TexBankMem mem[3];                          /* 0x3DC60 */
    int unk3DC84;
    GsTex0 tex0[TEXBANK_TEX0_MAX][2];           /* 0x3DC88 one copy for each half of the double
                                                 * buffers (0x151B70); TexBuf reads the same */
    unsigned short tex0Num;                     /* 0x3F8A8 */
    unsigned char imageNum;                     /* 0x3F8AA image uploads (0x151BA8) */
    unsigned char clutNum;                      /* 0x3F8AB CLUT uploads (0x151C4C) */
} TexBankData;

typedef char TexBank_tex0_check[(int)&((TexBankData *)0)->tex0 == 0x3DC88 ? 1 : -1];
typedef char TexBank_tex0Num_check[(int)&((TexBankData *)0)->tex0Num == 0x3F8A8 ? 1 : -1];

/* Queue the upload of width x height pixels of format psm at src to block dbp of GS memory, whose
 * buffer is dbw wide (in 64-pixel units). kind picks the draw list. -1 when the list is full, or
 * when SYS_NO_IMAGEUP is set and mode is not negative; else 0. func_00151168 uploads at half the
 * width and does not read dbw. */
int func_00150F68(ImageUpList *list, int src, int psm, int dbp, int dbw, int width, int height,
                  int mode, int kind);
int func_00151168(ImageUpList *list, int src, int psm, int dbp, int dbw, int width, int height,
                  int mode, int kind);

/* Point the TEX0 value t at an image at tbp, bw wide, and a CLUT at cbp. The helper is our guess:
 * func_00151990 and func_00151FA0 take the same steps. */
static __inline__ void TexBank_setTex0(GsTex0 *t, unsigned int tbp, int bw, unsigned int cbp)
{
    t->TBP0 = tbp;
    t->TBW = bw;
    t->TCC = 1;
    t->CPSM = GS_PSM_CT32;
    t->CSM = 0;
    t->CSA = 0;
    t->CLD = 1;
    t->CBP = cbp;
}

/* Load a TIM2 file into the bank: every picture, or the one picture of a half-width file
 * (00151990.c). *tbpp and *cbpp are the next free GS blocks and move past what is queued. */
void func_00151990(TexBankData *bank, Tim2FileHdr *tim, unsigned int *tbpp,
                   unsigned int *cbpp, int type);
void func_00151CC0(TexBankData *bank, Tim2FileHdr *tim, unsigned int *tbpp, unsigned int *cbpp,
                   int type);
/* The same for a texture upload file (still asm) and for a pack of TIM2 pictures (00151fa0.c). */
void func_00151688(TexBankData *bank, TexUpFile *file, unsigned int *tbpp, unsigned int *cbpp,
                   int type);
void func_00151FA0(TexBankData *bank, Tim2Pack *pack, unsigned int *tbpp, unsigned int *cbpp,
                   int type);

#endif
