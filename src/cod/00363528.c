/* cygnus-2.96 matched TU. */
#include "godhand/cftRaw.h"

/* Convert a frame of YCbCr 4:2:0 macroblocks to ARGB8888 macroblocks. */
__attribute__((section(".text.func_00363528")))
void func_00363528(CftSrc *src, CftDst *dst, SfdYuvTab *tab)
{
    int i;
    int j;
    /* Retail loads src->base ahead of the row loop (0x363580) and again in the latch (0x3635EC).
     * That the first load starts s off, as d starts at the output's pixels, is our guess: every
     * row sets s again. */
    char *s = src->base;
    char *d = dst->pix;
    int rows = dst->height / CFT_MB_SIZE;
    int cols = dst->width / CFT_MB_SIZE;

    for (i = 0; i < rows; i++) {
        s = src->base + src->stride * i * CFT_ROW_BYTES_UNIT;
        for (j = 0; j < cols; j++) {
            cftraw_CnvMbRAW8toARGB(s, d, tab);
            s += CFT_MB_SRC_STEP;
            d += CFT_MB_DST_STEP;
        }
    }
}
