/* sn-2.95.3-136 matched TU. */
#include "godhand/gsPacket.h"
#include "godhand/cFilterTag.h"
#include "godhand/drawQueue.h"

/* One of the screen filter's gradient passes. It copies the buffer at block 0 to the one at
 * D_003C11AC in 64 pixel strips, then draws into the work buffer from that copy in 32 pixel
 * strips, taking the copy's top byte (PSMT8H, 0x1B) as the index into a palette built from the
 * second gradient. */
__attribute__((section(".text.func_0029E2C0")))
void func_0029E2C0(char *ctx)
{
    unsigned int dstTbp;
    unsigned int srcTbp;
    int n0;
    int n1;

    /* Retail loads D_007476B0 (0x29E2C8), tests bit 0 (0x29E2DC), never uses the result, and
     * holds 0xE00 (0x29E2FC) and 0 (0x29E300) in registers. Our guess at what the two arms were
     * for: a choice of buffers by the frame's half whose values are the same in both. */
    if (D_007476B0 & 1) {
        dstTbp = FILTER_WORK_BP;
        srcTbp = 0;
    } else {
        dstTbp = FILTER_WORK_BP;
        srcTbp = 0;
    }
    PushEntryAtField10000_299868(ctx, GS_TEXFLUSH, GS_TEXFLUSH_DATA);
    PushEntryAtField10000_299868(ctx, GS_FRAME_2,
        GS_SET_FRAME(D_003C11AC >> 5, D_003C1180 / 64, 0, 0));
    PushEntryAtField10000_299868(ctx, GS_XYOFFSET_2,
        GS_SET_XYOFFSET((0x800 - D_003C1180 / 2) << 4, (0x800 - D_003C118C / 2) << 4));
    PushEntryAtField10000_299868(ctx, GS_SCISSOR_2,
        GS_SET_SCISSOR(0, D_003C1180 - 1, 0, D_003C118C - 1));
    PushEntryAtField10000_299868(ctx, GS_ALPHA_2, GS_SET_ALPHA(2, 2, 2, 0, 0));
    PushEntryAtField10000_299868(ctx, GS_ZBUF_2, GS_SET_ZBUF(0xF8, 0xA, 1));
    PushEntryAtField10000_299868(ctx, GS_TEST_2,
        GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS));
    PushEntryAtField10000_299868(ctx, GS_CLAMP_2, GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0));
    PushEntryAtField10000_299868(ctx, GS_TEX0_2,
        GS_SET_TEX0(srcTbp, D_003C1188 / 64, 0, 9, D_003C11B8, 1, 1, 0, 0, 1, 0, 2));
    PushEntryAtField10000_299868(ctx, GS_TEX1_2, 0);
    for (n0 = 0; n0 < D_003C1180 / 64; n0++) {
        PushEntryAtField10000_299868(ctx, GS_SCISSOR_2,
            GS_SET_SCISSOR(n0 * 64, n0 * 64 + 0x3F, 0, D_003C118C - 1));
        PushEntryAtField10000_299868(ctx, GS_PRIM, 0x316);
        PushEntryAtField10000_299868(ctx, GS_UV, GS_SET_UV(8, 8));
        PushEntryAtField10000_299868(ctx, GS_XYZ3,
            GS_SET_XYZ((0x800 - D_003C1180 / 2) << 4, D_00586B80 << 4, 0xFFFF));
        PushEntryAtField10000_299868(ctx, GS_UV,
            GS_SET_UV((D_003C1188 << 4) + 9, (D_003C1194 << 4) + 9));
        PushEntryAtField10000_299868(ctx, GS_XYZ2,
            GS_SET_XYZ((0x800 - D_003C1180 / 2 + D_003C1180) << 4,
                       (D_00586B80 + D_003C118C) << 4, 0xFFFF));
    }
    func_002A2ED0(&((CFILTER_TAG *)ctx)->gradient[1], D_005A0780, 1, 0);
    cFILTER_gif_tag_end(ctx);
    func_00299A28(ctx, 0x1C04, D_005A0780);
    cFILTER_gif_tag_start(ctx, 0, 0xE);
    PushEntryAtField10000_299868(ctx, GS_PRIM, 0x356);
    PushEntryAtField10000_299868(ctx, GS_TEXFLUSH, GS_TEXFLUSH_DATA);
    PushEntryAtField10000_299868(ctx, GS_FRAME_2,
        GS_SET_FRAME(dstTbp >> 5, D_003C1180 / 64, 0, 0xFF000000));
    PushEntryAtField10000_299868(ctx, GS_SCISSOR_2,
        GS_SET_SCISSOR(0, D_003C1180 - 1, 0, D_003C118C - 1));
    PushEntryAtField10000_299868(ctx, GS_TEXA, GS_SET_TEXA(0, 0, 0x80));
    PushEntryAtField10000_299868(ctx, GS_ALPHA_2, GS_SET_ALPHA(0, 1, 0, 1, 0x80));
    PushEntryAtField10000_299868(ctx, GS_TEX1_2, 0x60);
    PushEntryAtField10000_299868(ctx, GS_TEX0_2,
        GS_SET_TEX0(D_003C11AC, D_003C1180 / 64, 0x1B, 9, D_003C11B8, 1, 1, 0x1C04, 0, 0, 0, 1));
    for (n1 = 0; n1 < D_003C1180 / 32; n1++) {
        PushEntryAtField10000_299868(ctx, GS_SCISSOR_2,
            GS_SET_SCISSOR(n1 * 32, n1 * 32 + 0x1F, 0, D_003C118C - 1));
        PushEntryAtField10000_299868(ctx, GS_UV, GS_SET_UV(0, 0));
        PushEntryAtField10000_299868(ctx, GS_XYZ3,
            GS_SET_XYZ((0x800 - D_003C1180 / 2) << 4, D_00586B80 << 4, 0xFFFF));
        PushEntryAtField10000_299868(ctx, GS_UV, GS_SET_UV(D_003C1180 << 4, D_003C118C << 4));
        PushEntryAtField10000_299868(ctx, GS_XYZ2,
            GS_SET_XYZ((0x800 - D_003C1180 / 2 + D_003C1180) << 4,
                       (D_00586B80 + D_003C118C) << 4, 0xFFFF));
    }
}
