/* sn-2.95.3-136 matched TU. */

#include "godhand/gsPacket.h"

/* GS register numbers used here beyond gsPacket.h. */
#define GS_UV         0x03
#define GS_TEX0_2     0x07
#define GS_CLAMP_2    0x09
#define GS_TEX1_2     0x15
#define GS_ALPHA_2    0x43
#define GS_TEST_2     0x48
#define GS_ZBUF_2     0x4F

/* The filter's work buffer, in 64-word blocks; FRAME takes it in 2048-word pages. */
#define FILTER_WORK_FBP   0xE00

extern int D_003C1188;                  /* overlay texture width */
extern int D_003C1194;                  /* overlay texture height */
extern unsigned char D_003C3CC8;        /* overlay texture base, TEX0 tbp */
extern unsigned char D_003C3CC9;        /* overlay texture pixel format, TEX0 psm */
extern int D_003C11C0;                  /* log2 of the overlay texture height, TEX0 th */

/* Filter pass: draw the overlay texture over the work buffer as a full-screen
 * sprite, one 32-pixel column at a time, alpha-blended with the context's
 * alpha byte at 0x140D8. */
__attribute__((section(".text.cFILTER_drawOverlayStrips")))
void cFILTER_drawOverlayStrips(char *ctx)
{
    int col;
    unsigned int fbp;

    /* The added term is always zero; only combine can prove it, so 0xE00 >> 5
     * stays a separate constant from FRAME's mask, as retail builds it. */
    fbp = (((unsigned int)ctx & 0xFF) >> 8) + FILTER_WORK_FBP;
    PushEntryAtField10000_299868(ctx, GS_PRIM, 0x356);
    PushEntryAtField10000_299868(ctx, GS_FRAME_2,
                                 GS_SET_FRAME(fbp >> 5, D_003C1180 / 64, 0, 0xFF000000));
    PushEntryAtField10000_299868(ctx, GS_ALPHA_2,
                                 (unsigned long)*(unsigned char *)(ctx + 0x140D8) << 32 | 0x64);
    PushEntryAtField10000_299868(ctx, GS_TEX0_2,
        GS_SET_TEX0(D_003C3CC8, D_003C1188 / 64, D_003C3CC9, 9, D_003C11C0, 0, 1, 0, 0, 1, 0, 2));
    PushEntryAtField10000_299868(ctx, GS_TEX1_2, 0x60);
    /* CLAMP: wms and wmt 2 (region clamp), maxu and maxv the texture size. */
    PushEntryAtField10000_299868(ctx, GS_CLAMP_2,
        (unsigned long)(D_003C1188 - 1) << 14 | 0xA | (unsigned long)(D_003C1194 - 1) << 34);
    PushEntryAtField10000_299868(ctx, GS_ZBUF_2, 0x8500L << 17 | 0xF8);
    PushEntryAtField10000_299868(ctx, GS_TEST_2, 0x30000);
    for (col = 0; col < D_003C1180 / 32; col++) {
        PushEntryAtField10000_299868(ctx, GS_SCISSOR_2,
            GS_SET_SCISSOR(col * 32, col * 32 + 0x1F, 0, D_003C118C - 1));
        PushEntryAtField10000_299868(ctx, GS_UV, 0);
        PushEntryAtField10000_299868(ctx, GS_XYZ3,
            GS_SET_XYZ((GS_WINDOW_CENTER - D_003C1180 / 2) << 4, D_00586B80 << 4, 0xFFFF));
        PushEntryAtField10000_299868(ctx, GS_UV, GS_SET_UV(D_003C1188 << 4, D_003C1194 << 4));
        PushEntryAtField10000_299868(ctx, GS_XYZ2,
            GS_SET_XYZ((GS_WINDOW_CENTER - D_003C1180 / 2 + D_003C1180) << 4,
                       (D_00586B80 + D_003C118C) << 4, 0xFFFF));
    }
}
