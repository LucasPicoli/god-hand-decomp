/* include/godhand/cftRaw.h - CRI Sofdec raw8-to-ARGB conversion records (cygnus code at 0x363528).
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_CFTRAW_H
#define GODHAND_CFTRAW_H

#include "godhand/SfdYuv.h"

#define CFT_MB_SIZE         16      /* macroblock edge in pixels */
#define CFT_MB_SRC_STEP     0x180   /* source bytes of one macroblock: 256 luma, 128 chroma */
#define CFT_MB_DST_STEP     0x400   /* ARGB bytes of one macroblock */
#define CFT_ROW_BYTES_UNIT  24      /* source bytes per stride unit of a macroblock row */

/* The input: macroblocks and the pixel width of a row of them. */
typedef struct CftSrc {
    char unk00[4];
    char *base;                 /* 0x04 */
    char unk08[4];
    int stride;                 /* 0x0C */
} CftSrc;

/* The output frame: pixel pointer and its size in pixels. */
typedef struct CftDst {
    char unk00[4];
    char *pix;                  /* 0x04 */
    int height;                 /* 0x08 */
    int width;                  /* 0x0C */
} CftDst;

/* Convert one macroblock: reads through src (0x360DE0), writes through dst (0x360F08). tab's luma,
 * blue and red entries are read at 0x360E08, 0x360E2C and 0x360E30. */
extern void cftraw_CnvMbRAW8toARGB(char *src, char *dst, SfdYuvTab *tab);

/* Convert a whole frame, macroblock by macroblock. */
extern void func_00363528(CftSrc *src, CftDst *dst, SfdYuvTab *tab);
/* func_00363528 with *tab, or the default table when *tab is 0 (003634e0.c). */
extern void CFT_Ycc420mbToArgb8888mb(CftSrc *src, CftDst *dst, SfdYuvTab **tab);

#endif
