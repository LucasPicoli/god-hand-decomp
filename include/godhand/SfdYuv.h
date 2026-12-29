/* include/godhand/SfdYuv.h - the YUV to RGB lookup tables of a Sofdec decoder (cygnus code at 0x365EC0).
 *
 * The tables hold 256 entries of four 16-bit words each, in three blocks:
 * the luma term, the blue and green terms of the blue difference, the red
 * and green terms of the red difference. The first block's fourth word is
 * an alpha ramp over the luma index, filled by CFT_MakeArgb8888AlpLumiTbl.
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_SFDYUV_H
#define GODHAND_SFDYUV_H

#define SFDYUV_NUM       256
#define SFDYUV_LUMA_BIAS 16
#define SFDYUV_CHROMA_BIAS 128
#define SFDYUV_ROUND     0.5f

/* BT.601 coefficients scaled by 64, the units the tables are kept in. */
#define SFDYUV_Y_SCALE   74.495995f
#define SFDYUV_R_V       102.144f
#define SFDYUV_B_U       129.088f
#define SFDYUV_G_U       (-25.088f)
#define SFDYUV_G_V       (-52.031998f)

typedef struct SfdYuvEnt {
    short h0, h2, h4, h6;               /* 0x00 */
} SfdYuvEnt;                            /* 8 */

typedef struct SfdYuvTab {
    SfdYuvEnt luma[SFDYUV_NUM];         /* 0x000 h0, h2, h4 = Y; h6 = ramp */
    SfdYuvEnt blue[SFDYUV_NUM];         /* 0x800 h4 = B-U, h2 = G-U */
    SfdYuvEnt red[SFDYUV_NUM];          /* 0x1000 h0 = R-V, h2 = G-V */
} SfdYuvTab;

/* A luma level clipped to 0..255, then scaled by k into the tables' 1/64 units.
 * casts: the top value (255) passes 32767 once scaled, so it goes through int before the short. */
#define SFDYUV_CLIP_Y(y, k) \
    ((y) < 0.0f ? 0 \
     : (y) > 255.0f ? (int)(255.0f * 64.0f * (k) + SFDYUV_ROUND) /* cast: see above */ \
                    : (int)((y) * 64.0f * (k) + SFDYUV_ROUND)) /* cast: see above */

extern int func_00360D50(void);

/* Fill the tables; mode 1 makes the luma ramp fall across lo..hi, any other mode makes it rise. */
void CFT_MakeArgb8888AlpLumiTbl(int mode, int lo, int hi, SfdYuvTab *tab);
/* The same tables with three fixed luma stretches; head, rise and fall are their alphas. */
void CFT_MakeArgb8888Alp3110Tbl(SfdYuvTab *tab, unsigned char headA, unsigned char riseA,
                                unsigned char fallA);
void CFT_MakeArgb8888Alp3211Tbl(SfdYuvTab *tab, unsigned char headA, unsigned char riseA,
                                unsigned char fallA);

#endif
