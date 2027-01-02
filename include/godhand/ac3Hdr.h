/* include/godhand/ac3Hdr.h - the AC-3 frame header's constants, lookup tables and error
 * messages (CRI libsfd, func_003BA3D8 in src/cod/002b6310.c).
 *
 * The parser accepts a frame in either byte order (0B 77 or 77 0B), then
 * reads the sample-rate code (top two bits) and the frame-size code (low six
 * bits) of byte 4, or byte 5 when the bytes are swapped. The results go to the feed (sjFeedCtl.h).
 */
#ifndef GODHAND_AC3HDR_H
#define GODHAND_AC3HDR_H

#define AC3_SYNC_HI        0x0B
#define AC3_SYNC_LO        0x77
#define AC3_FSCOD_NUM      3       /* valid sample-rate codes */
#define AC3_FRMSIZ_NUM     0x26    /* valid frame-size codes */
#define AC3_FRMSIZ_STRIDE  40      /* table row length, in words */

extern int D_003FC518[AC3_FSCOD_NUM + 1]; /* sample rates in Hz, then -1 */
extern int D_003FC528[AC3_FRMSIZ_STRIDE]; /* bit rates in bits a second, then two -1 */
/* frame lengths in 16-bit words, by sample rate and frame-size code */
extern int D_003FC5C8[AC3_FSCOD_NUM][AC3_FRMSIZ_STRIDE];
extern char D_00460978[];
extern char D_004609A8[];
extern char D_004609D8[];
/* Pass msg to the error callback D_003FC7AC, when one is set (002b6310.c). */
extern void func_003B9DE0(const char *msg);

/* The AC3 converter's work record (D_003FC7B8, one slot; ac3cnv_alloc_hndl steps 0x3C bytes). */
typedef struct Ac3CnvWork {
    int used;                           /* 0x00 0 = free */
    int unk04;
    void *buf;                          /* 0x08 */
    int size;                           /* 0x0C of buf */
    char unk10[0x18 - 0x10];
    int state;                          /* 0x18 */
    int unk1C;                          /* 0x1C AC3CNV_GetNumByteCnv's first value (0x3BA858) */
    int unk20;                          /* 0x20 and its second (0x3BA868) */
    int termSupply;                     /* 0x24 1 once AC3CNV_TermSupply is called (0x3BA0B0) */
    char unk28[0x3C - 0x28];
} Ac3CnvWork;
typedef char Ac3CnvWork_size_check[sizeof(Ac3CnvWork) == 0x3C ? 1 : -1];

#endif
