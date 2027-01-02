/* sn-2.95.3-136 matched TU. */
#include "godhand/gsPacket.h"
#include "godhand/cFilterTag.h"
#include "godhand/drawQueue.h"

/* Draw the texture over the work buffer in 64 pixel wide strips, each a full-screen sprite cut by
 * the scissor. The helper is our guess: retail has the same loop three times (0x29DCD8, 0x29DF18,
 * 0x29E158). */
static __inline__ void drawStrips(char *ctx)
{
    int i;

    for (i = 0; i < D_003C1180 / 64; i++) {
        PushEntryAtField10000_299868(ctx, GS_SCISSOR_2,
            GS_SET_SCISSOR(i * 64, i * 64 + 0x3F, 0, D_003C118C - 1));
        PushEntryAtField10000_299868(ctx, GS_UV, GS_SET_UV(8, 8));
        PushEntryAtField10000_299868(ctx, GS_XYZ3,
            GS_SET_XYZ((0x800 - D_003C1180 / 2) << 4, D_00586B80 << 4, 0xFFFF));
        PushEntryAtField10000_299868(ctx, GS_UV,
            GS_SET_UV((D_003C1188 << 4) + 9, (D_003C1194 << 4) + 9));
        PushEntryAtField10000_299868(ctx, GS_XYZ2,
            GS_SET_XYZ((0x800 - D_003C1180 / 2 + D_003C1180) << 4,
                       (D_00586B80 + D_003C118C) << 4, 0xFFFF));
    }
}

/* One of the screen filter's gradient passes, done one colour channel at a time. It builds a
 * palette from the fourth gradient, then draws the buffer at block 0 into the work buffer three
 * times, taking its top byte (PSMT8H, 0x1B) as the index into the palette. func_00299BA0 moves
 * the channel each draw needs into the palette's alpha, and FRAME's mask keeps the other bits. */
__attribute__((section(".text.func_0029DA70")))
void func_0029DA70(char *ctx)
{
    CFILTER_TAG *filter = (CFILTER_TAG *)ctx;   /* cast: the draw context is the filter */
    float q;
    unsigned int dstTbp;
    unsigned int srcTbp;

    /* Retail loads D_007476B0 (0x29DA78), tests bit 0 (0x29DA8C), never uses the result, holds
     * 0xE00 (0x29DAAC) and 0 (0x29DAB0) in registers, and shifts the 0xE00 down to FRAME's page
     * at run time (0x29DAF8). Without the test, 518 for 530 instructions. Our guess at what the
     * two arms were for: a choice of buffers by the frame's half whose values are the same in
     * both. */
    if (D_007476B0 & 1) {
        dstTbp = FILTER_WORK_BP;
        srcTbp = 0;
    } else {
        dstTbp = FILTER_WORK_BP;
        srcTbp = 0;
    }
    filter->bufIndex = 0;
    PushEntryAtField10000_299868(ctx, GS_TEXFLUSH, GS_TEXFLUSH_DATA);
    func_002A2ED0(&filter->gradient[3], D_005A0780, 1, 0x80808080);
    cFILTER_gif_tag_end(ctx);
    func_00299BA0(ctx, 0x1C04, D_005A0780, 0);
    cFILTER_gif_tag_start(ctx, 0, 0xE);
    q = 1.0f;
    /* Q goes through a float register (0x29DB40, 0x29DB58); the cast reads its bits. */
    PushEntryAtField10000_299868(ctx, GS_RGBAQ,
        GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, *(unsigned int *)&q));
    PushEntryAtField10000_299868(ctx, GS_ZBUF_2, GS_SET_ZBUF(0xF8, 0xA, 1));
    PushEntryAtField10000_299868(ctx, GS_PRIM, 0x356);
    PushEntryAtField10000_299868(ctx, GS_FRAME_2,
        GS_SET_FRAME(dstTbp >> 5, D_003C1180 / 64, 0, 0xFFFFFF00));
    PushEntryAtField10000_299868(ctx, GS_SCISSOR_2,
        GS_SET_SCISSOR(0, D_003C1180 - 1, 0, D_003C118C - 1));
    PushEntryAtField10000_299868(ctx, GS_ALPHA_2, GS_SET_ALPHA(1, 2, 0, 2, 0));
    PushEntryAtField10000_299868(ctx, GS_CLAMP_2,
        GS_SET_CLAMP(2, 2, 0, D_003C1180 - 1, 0, D_003C118C - 1));
    PushEntryAtField10000_299868(ctx, GS_TEX0_2,
        GS_SET_TEX0(srcTbp, D_003C1188 / 64, 0x1B, 9, D_003C11B8, 1, 1, 0x1C04, 0, 0, 0, 1));
    PushEntryAtField10000_299868(ctx, GS_TEX1_2, 0);
    drawStrips(ctx);
    cFILTER_gif_tag_end(ctx);
    func_00299BA0(ctx, 0x1C04, D_005A0780, 1);
    cFILTER_gif_tag_start(ctx, 0, 0xE);
    PushEntryAtField10000_299868(ctx, GS_PRIM, 0x356);
    PushEntryAtField10000_299868(ctx, GS_FRAME_2,
        GS_SET_FRAME(dstTbp >> 5, D_003C1180 / 64, 0, 0xFFFF00FF));
    PushEntryAtField10000_299868(ctx, GS_TEX0_2,
        GS_SET_TEX0(srcTbp, D_003C1188 / 64, 0x1B, 9, D_003C11B8, 1, 1, 0x1C04, 0, 0, 0, 1));
    drawStrips(ctx);
    cFILTER_gif_tag_end(ctx);
    func_00299BA0(ctx, 0x1C04, D_005A0780, 2);
    cFILTER_gif_tag_start(ctx, 0, 0xE);
    PushEntryAtField10000_299868(ctx, GS_PRIM, 0x356);
    PushEntryAtField10000_299868(ctx, GS_FRAME_2,
        GS_SET_FRAME(dstTbp >> 5, D_003C1180 / 64, 0, 0xFF00FFFF));
    PushEntryAtField10000_299868(ctx, GS_TEX0_2,
        GS_SET_TEX0(srcTbp, D_003C1188 / 64, 0x1B, 9, D_003C11B8, 1, 1, 0x1C04, 0, 0, 0, 1));
    drawStrips(ctx);
    filter->bufIndex ^= 1;
}
