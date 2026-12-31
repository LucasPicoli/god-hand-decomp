/* sn-2.95.3-136 matched TU. */
/* Screen effect: builds and queues one GS packet; nothing when no packet room is left. Pass 1
 * draws the work buffer (page 0x70) onto the frame; passes 2 to 4 build the work buffer from the
 * frame, a copy and then copies shifted up and down, in columns of 64 pixels. */
#include "godhand/gsPacket.h"
#include "godhand/drawQueue.h"
#include "godhand/globals.h"
#include "godhand/vblank.h"

/* Build and queue the screen effect's packet; nothing when no packet room is left. */
__attribute__((section(".text.func_0030DAD8")))
void func_0030DAD8(void)
{
    /* (unsigned long *): the packet is written in 64-bit words */
    unsigned long *pkt = (unsigned long *)PostInc_D_00566E10_0015B0F0_15B0F0(0xA10);
    unsigned long *p;
    unsigned int c;

    if (pkt == 0)
        return;
    p = pkt;
    *p++ = 0x100000A0;                              /* DMAtag cnt, 0xA0 qwords */
    *p++ = 0x500000A000000000UL;                    /* VIF NOP, DIRECT 0xA0 */
    *p++ = 0x100000000000809FUL;                    /* GIFtag: 0x9F A+D pairs, EOP */
    *p++ = GS_AD;
    *p++ = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS);
    *p++ = GS_TEST_2;
    *p++ = 0x356;                                   /* textured, blended UV sprite, context 2 */
    *p++ = GS_PRIM;
    *p++ = GS_TEXFLUSH_DATA;
    *p++ = GS_TEXFLUSH;
    *p++ = GS_SET_FRAME(D_003C11AC >> 5, D_003C11A4 / 64, 0, 0);
    *p++ = GS_FRAME_2;
    *p++ = GS_SET_TEX0(0xE00, D_003C1180 / 64, 0, 9, D_003C11B8, 0, 1, 0, 0, 1, 0, 2);
    *p++ = GS_TEX0_2;
    *p++ = 0x60;                                    /* bilinear */
    *p++ = GS_TEX1_2;
    *p++ = GS_SET_CLAMP(2, 2, 1, D_003C1180 - 1, 0, D_003C118C - 1);
    *p++ = GS_CLAMP_2;
    *p++ = GS_SET_ALPHA(2, 2, 2, 0, 0x80);
    *p++ = GS_ALPHA_2;
    *p++ = GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 0x3F800000);
    *p++ = GS_RGBAQ;
    /* x0 and x1 are computed where each corner is written: retail sets the loop's counters up in
     * that order (0x30E018). With the expression written in the GS_SET_XYZ, 662 for 663
     * instructions; assigned at the top of the loop, 45 words differ (of 663). Each loop has a
     * counter of its own: with one for the function, 133 words differ. */
    {
        int i;

        for (i = 0; i < D_003C11A4 / 64; i++) {
            int x0;
            int x1;

            *p++ = GS_SET_SCISSOR(i * 64, i * 64 + 0x3F, 0, D_003C11A8 - 1);
            *p++ = GS_SCISSOR_2;
            *p++ = GS_SET_UV((i * (D_003C1180 << 4) / D_003C11A4 << 6) + 8, 8);
            *p++ = GS_UV;
            x0 = i * 64 + GS_WINDOW_CENTER;
            *p++ = GS_SET_XYZ((x0 - D_003C1180 / 2) << 4, D_00586B80 << 4,
                              0xFFFF);
            *p++ = GS_XYZ3;
            *p++ = GS_SET_UV(((i + 1) * (D_003C1180 << 4) / D_003C11A4 << 6) + 8,
                             (D_003C118C << 4) + 8);
            *p++ = GS_UV;
            x1 = (i + 1) * 64 + GS_WINDOW_CENTER;
            *p++ = GS_SET_XYZ((x1 - D_003C1180 / 2) << 4,
                              (D_00586B80 + D_003C11A8) << 4, 0xFFFF);
            *p++ = GS_XYZ2;
        }
    }
    *p++ = 0x356;
    *p++ = GS_PRIM;
    *p++ = GS_TEXFLUSH_DATA;
    *p++ = GS_TEXFLUSH;
    *p++ = GS_SET_FRAME(0x70, D_003C11A4 / 64, 0, 0);
    *p++ = GS_FRAME_2;
    *p++ = GS_SET_TEX0(D_003C11AC, D_003C11A4 / 64, 0, 9, D_003C11B8, 0, 0, 0, 0, 1, 0, 2);
    *p++ = GS_TEX0_2;
    *p++ = 0;                                       /* nearest */
    *p++ = GS_TEX1_2;
    *p++ = GS_SET_CLAMP(2, 2, 1, D_003C11A4 - 1, 0, D_003C11A8 - 1);
    *p++ = GS_CLAMP_2;
    c = D_003C3CCC;
    *p++ = GS_SET_RGBAQ(c, c, c, 0x80, 0x3F800000);
    *p++ = GS_RGBAQ;
    *p++ = GS_SET_ALPHA(0, 1, 2, 1, 0x80);
    *p++ = GS_ALPHA_2;
    {
        int i;

        for (i = 0; i < D_003C11A4 / 64; i++) {
            int x0;
            int x1;

            *p++ = GS_SET_SCISSOR(i * 64, i * 64 + 0x3F, 0, D_003C11A8 - 1);
            *p++ = GS_SCISSOR_2;
            *p++ = GS_SET_UV((i * 64 << 4) + 8, 8);
            *p++ = GS_UV;
            x0 = i * 64 + GS_WINDOW_CENTER;
            *p++ = GS_SET_XYZ((x0 - D_003C1180 / 2) << 4, D_00586B80 << 4,
                              0xFFFF);
            *p++ = GS_XYZ3;
            *p++ = GS_SET_UV(((i + 1) * 64 << 4) + 8, (D_003C11A8 << 4) + 8);
            *p++ = GS_UV;
            x1 = (i + 1) * 64 + GS_WINDOW_CENTER;
            *p++ = GS_SET_XYZ((x1 - D_003C1180 / 2) << 4,
                              (D_00586B80 + D_003C11A8) << 4, 0xFFFF);
            *p++ = GS_XYZ2;
        }
    }
    *p++ = GS_SET_ALPHA(0, 2, 2, 1, 0x80);
    *p++ = GS_ALPHA_2;
    c = (unsigned int)(0x80 - D_003C3CCC) >> 1;
    *p++ = GS_SET_RGBAQ(c, c, c, 0x80, 0x3F800000);
    *p++ = GS_RGBAQ;
    {
        int i;

        for (i = 0; i < D_003C11A4 / 64; i++) {
            int x0;
            int x1;

            *p++ = GS_SET_SCISSOR(i * 64, i * 64 + 0x3F, 0, D_003C11A8 - 1);
            *p++ = GS_SCISSOR_2;
            *p++ = GS_SET_UV((i * 64 << 4) + 8, 8);
            *p++ = GS_UV;
            x0 = i * 64 + GS_WINDOW_CENTER;
            *p++ = GS_SET_XYZ((x0 - D_003C1180 / 2) << 4,
                              (D_00586B80 << 4) - D_003C3CD0, 0xFFFF);
            *p++ = GS_XYZ3;
            *p++ = GS_SET_UV(((i + 1) * 64 << 4) + 8, (D_003C11A8 << 4) + 8);
            *p++ = GS_UV;
            x1 = (i + 1) * 64 + GS_WINDOW_CENTER;
            *p++ = GS_SET_XYZ((x1 - D_003C1180 / 2) << 4,
                              ((D_00586B80 + D_003C11A8) << 4) - D_003C3CD0, 0xFFFF);
            *p++ = GS_XYZ2;
        }
    }
    {
        int i;

        for (i = 0; i < D_003C11A4 / 64; i++) {
            int x0;
            int x1;

            *p++ = GS_SET_SCISSOR(i * 64, i * 64 + 0x3F, 0, D_003C11A8 - 1);
            *p++ = GS_SCISSOR_2;
            *p++ = GS_SET_UV((i * 64 << 4) + 8, 8);
            *p++ = GS_UV;
            x0 = i * 64 + GS_WINDOW_CENTER;
            *p++ = GS_SET_XYZ((x0 - D_003C1180 / 2) << 4,
                              (D_00586B80 << 4) + D_003C3CD0, 0xFFFF);
            *p++ = GS_XYZ3;
            *p++ = GS_SET_UV(((i + 1) * 64 << 4) + 8, (D_003C11A8 << 4) + 8);
            *p++ = GS_UV;
            x1 = (i + 1) * 64 + GS_WINDOW_CENTER;
            *p++ = GS_SET_XYZ((x1 - D_003C1180 / 2) << 4,
                              ((D_00586B80 + D_003C11A8) << 4) + D_003C3CD0, 0xFFFF);
            *p++ = GS_XYZ2;
        }
    }
    func_0031A600(D_00754C80, 9, 1, pkt);
}
