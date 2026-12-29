/* cygnus-2.96 matched TU. */
#include "godhand/SfdYuv.h"

/* Fill the chroma blocks of the YUV tables, then the luma block in three
 * stretches, each with its own alpha: black, a rising ramp and a falling one. */
__attribute__((section(".text.CFT_MakeArgb8888Alp3110Tbl")))
void CFT_MakeArgb8888Alp3110Tbl(SfdYuvTab *tab, unsigned char headA, unsigned char riseA,
                                unsigned char fallA)
{
    SfdYuvEnt *luma = tab->luma;
    SfdYuvEnt *blue = tab->blue;
    SfdYuvEnt *red = tab->red;
    int i;
    short v;

    for (i = 0; i < SFDYUV_NUM; i++) {
        int c = i - SFDYUV_CHROMA_BIAS;

        blue[i].h4 = c * SFDYUV_B_U + SFDYUV_ROUND;
        blue[i].h2 = c * SFDYUV_G_U + SFDYUV_ROUND;
        blue[i].h0 = 0;
        blue[i].h6 = 0;
        red[i].h2 = c * SFDYUV_G_V + SFDYUV_ROUND;
        red[i].h0 = c * SFDYUV_R_V + SFDYUV_ROUND;
        red[i].h4 = 0;
        red[i].h6 = 0;
    }
    for (i = 0; i < 9; i++) {
        luma[i].h4 = 0;
        luma[i].h2 = 0;
        luma[i].h0 = 0;
        luma[i].h6 = headA;     /* not << 6, unlike the two below (0x366210) */
    }
    /* The clip is one expression: with v set in if/else arms, 8 words differ (of 149). */
    for (i = 9; i < 134; i++) {
        v = SFDYUV_CLIP_Y(i - 16.0f, 2.3181818f);
        luma[i].h0 = luma[i].h2 = luma[i].h4 = v;
        luma[i].h6 = riseA << 6;
    }
    for (i = 134; i < SFDYUV_NUM; i++) {
        v = SFDYUV_CLIP_Y(251.0f - i, 2.3181818f);
        luma[i].h0 = luma[i].h2 = luma[i].h4 = v;
        luma[i].h6 = fallA << 6;
    }
}
