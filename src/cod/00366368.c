/* cygnus-2.96 matched TU. */
#include "godhand/SfdYuv.h"

/* Fill the chroma blocks of the YUV tables, then the luma block in three
 * stretches, each with its own alpha: a level below black, a rising ramp and a
 * falling one. */
__attribute__((section(".text.CFT_MakeArgb8888Alp3211Tbl")))
void CFT_MakeArgb8888Alp3211Tbl(SfdYuvTab *tab, unsigned char headA, unsigned char riseA,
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
    for (i = 0; i < 48; i++) {
        /* With -1160 stored directly, 7 words differ (of 149). */
        v = -1160;
        luma[i].h0 = luma[i].h2 = luma[i].h4 = v;
        luma[i].h6 = headA;     /* not << 6, unlike the two below (0x366468) */
    }
    /* The clip is one expression: with v set in if/else arms, 8 words differ (of 149). */
    for (i = 48; i < 130; i++) {
        v = SFDYUV_CLIP_Y(i - 68.0f, 4.6363636f);
        luma[i].h0 = luma[i].h2 = luma[i].h4 = v;
        luma[i].h6 = riseA << 6;
    }
    for (i = 130; i < SFDYUV_NUM; i++) {
        v = SFDYUV_CLIP_Y(247.0f - i, 2.2972973f);
        luma[i].h0 = luma[i].h2 = luma[i].h4 = v;
        luma[i].h6 = fallA << 6;
    }
}
