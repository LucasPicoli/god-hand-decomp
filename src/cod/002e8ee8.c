/* sn-2.95.3-136 matched TU. */

#include "godhand/GsImageObj.h"
#include "godhand/cFilterTag.h"
#include "godhand/drawQueue.h"
#include "godhand/espSys.h"
#include "godhand/gsPacket.h"

/* A screen position as a GS window one; a short, as retail loads the screen size for it (lh,
 * 0x2E91F4). The helper is our guess: it keeps "add 0x800, then take away half the screen's size".
 * Without it the constants fold together, 600 for 584 instructions. */
static inline int toWindow(short pos)
{
    return pos + GS_WINDOW_CENTER;
}

/* Adds the buffer at 0x3900, or at 0x3B00 with useSecond, scaled by the node's alpha, to the frame
 * in the filter's work buffer: one strip over the whole screen. A split node ignores useSecond and
 * draws two strips over the left half instead: it adds 0x3B00 over the bottom 224 rows and copies
 * 0x3900, scaled the same way but not blended, over the top 224 rows. The packet is queued in list
 * kind at priority prio; nothing is drawn when the packet heap is full. */
__attribute__((section(".text.func_002E8EE8")))
void func_002E8EE8(esp06 *self, int kind, int prio, int useSecond)
{
    DmaTag *tag;
    unsigned long *p;
    unsigned long *q;
    unsigned long *g;
    unsigned long rgbaq;
    unsigned int tbp, tbp2;
    int qwc;
    unsigned char alpha;

    qwc = 0x15;
    if (self->split != 0) {
        tbp = 0x3B00;
        tbp2 = 0x3900;
        qwc = 0x1F;
    } else {
        tbp = useSecond ? 0x3B00 : 0x3900;
        tbp2 = 0;
    }
    alpha = self->anim.color.a * 128.0f;
    p = PostInc_D_00566E10_0015B0F0_15B0F0(qwc << 4);
    if (p == 0) {
        return;
    }
    /* cast: the same packet, seen as its DMA tag */
    tag = (DmaTag *)p;
    p[1] = 0;
    /* cast: retail writes the tag's id as a word (sw); as a doubleword 1 word differs */
    *(unsigned int *)p = DMATAG_CNT;
    p += 2;
    *p++ = 0;
    *p++ = VIF_DIRECT(5);
    *p++ = GIFTAG_NREG1 | GIFTAG_EOP | 4;
    *p++ = GS_AD;
    *p++ = GS_SET_FRAME(FILTER_WORK_BP / 32, D_003C1180 / 64, GS_PSM_CT32, 0xFF000000);
    *p++ = GS_FRAME_1;
    *p++ = GS_SET_ZBUF(0xF8, GS_PSM_Z16S, 1);
    *p++ = GS_ZBUF_1;
    *p++ = GS_SET_TEST(0, 5, 0, 0, 0, 0, 1, GS_ZTST_ALWAYS);
    *p++ = GS_TEST_1;
    /* cast: func_002FA4F0 takes the cursor as a byte pointer */
    func_002FA4F0((unsigned char **)&p, 5);
    /* Each strip is taken whole and filled by index, in retail's order: colours, positions, UVs
     * (vertex by vertex, 298 words differ). As struct members, 462 for 584 instructions. */
    if (self->split == 0) {
        *p++ = 0;
        *p++ = VIF_FLUSH | VIF_DIRECT(9);
        g = p;
        p += GS_STRIP_DWORDS;
        g[GS_STRIP_GIFTAG] = GS_STRIP_GIFTAG_VALUE;
        g[GS_STRIP_REGS] = GS_STRIP_REG_LIST;
        g[GS_STRIP_PRIM] = GS_SET_PRIM(GS_PRIM_TRISTRIP, 1, 1, 0, 1, 0, 1, 0, 0);
        g[GS_STRIP_TEX0] = GS_SET_TEX0(tbp, 2, GS_PSM_CT32, 7, 7, 1, 0, 0, 0, 0, 0, 1);
        /* no variable for the colour in this arm: through rgbaq in both, 574 for 584 */
        g[GS_STRIP_RGBAQ(0)] = GS_SET_RGBAQ(alpha, alpha, alpha, 0x80, GS_Q_ONE);
        g[GS_STRIP_RGBAQ(1)] = GS_SET_RGBAQ(alpha, alpha, alpha, 0x80, GS_Q_ONE);
        g[GS_STRIP_RGBAQ(2)] = GS_SET_RGBAQ(alpha, alpha, alpha, 0x80, GS_Q_ONE);
        g[GS_STRIP_RGBAQ(3)] = GS_SET_RGBAQ(alpha, alpha, alpha, 0x80, GS_Q_ONE);
        g[GS_STRIP_XYZ(0)] = GS_SET_XYZ((toWindow(0) - D_003C1180 / 2) << 4,
                                        (toWindow(0) - D_003C118C / 2) << 4, 0);
        g[GS_STRIP_XYZ(1)] = GS_SET_XYZ((toWindow(D_003C1180) - D_003C1180 / 2) << 4,
                                        (toWindow(0) - D_003C118C / 2) << 4, 0);
        g[GS_STRIP_XYZ(2)] = GS_SET_XYZ((toWindow(0) - D_003C1180 / 2) << 4,
                                        (toWindow(D_003C118C) - D_003C118C / 2) << 4, 0);
        g[GS_STRIP_XYZ(3)] = GS_SET_XYZ((toWindow(D_003C1180) - D_003C1180 / 2) << 4,
                                        (toWindow(D_003C118C) - D_003C118C / 2) << 4, 0);
        g[GS_STRIP_UV(0)] = GS_SET_UV(8, 8);
        g[GS_STRIP_UV(1)] = GS_SET_UV((0x7F << 4) + 8, 8);
        g[GS_STRIP_UV(2)] = GS_SET_UV(8, (0x70 << 4) + 8);
        g[GS_STRIP_UV(3)] = GS_SET_UV((0x7F << 4) + 8, (0x70 << 4) + 8);
        /* one step of 16 bytes: with *p++ for each, 586 for 584 */
        q = p;
        p += 2;
        q[0] = GS_STRIP_END_TAG;
        q[1] = 0;
    } else {
        rgbaq = GS_SET_RGBAQ(alpha, alpha, alpha, 0x80, GS_Q_ONE);
        *p++ = 0;
        *p++ = VIF_FLUSH | VIF_DIRECT(9);
        g = p;
        p += GS_STRIP_DWORDS;
        g[GS_STRIP_GIFTAG] = GS_STRIP_GIFTAG_VALUE;
        g[GS_STRIP_REGS] = GS_STRIP_REG_LIST;
        g[GS_STRIP_PRIM] = GS_SET_PRIM(GS_PRIM_TRISTRIP, 1, 1, 0, 1, 0, 1, 0, 0);
        g[GS_STRIP_TEX0] = GS_SET_TEX0(tbp, 2, GS_PSM_CT32, 7, 7, 1, 0, 0, 0, 0, 0, 1);
        g[GS_STRIP_RGBAQ(0)] = rgbaq;
        g[GS_STRIP_RGBAQ(1)] = rgbaq;
        g[GS_STRIP_RGBAQ(2)] = rgbaq;
        g[GS_STRIP_RGBAQ(3)] = rgbaq;
        g[GS_STRIP_XYZ(0)] = GS_SET_XYZ((toWindow(0) - D_003C1180 / 2) << 4,
                                        (toWindow((float)D_003C118C - 224.0f) -
                                         D_003C118C / 2) << 4, 0);
        g[GS_STRIP_XYZ(1)] = GS_SET_XYZ((toWindow(D_003C1180 / 2) - D_003C1180 / 2) << 4,
                                        (toWindow((float)D_003C118C - 224.0f) -
                                         D_003C118C / 2) << 4, 0);
        g[GS_STRIP_XYZ(2)] = GS_SET_XYZ((toWindow(0) - D_003C1180 / 2) << 4,
                                        (toWindow(D_003C118C) - D_003C118C / 2) << 4, 0);
        g[GS_STRIP_XYZ(3)] = GS_SET_XYZ((toWindow(D_003C1180 / 2) - D_003C1180 / 2) << 4,
                                        (toWindow(D_003C118C) - D_003C118C / 2) << 4, 0);
        g[GS_STRIP_UV(0)] = GS_SET_UV(8, 8);
        g[GS_STRIP_UV(1)] = GS_SET_UV((0x7F << 4) + 8, 8);
        g[GS_STRIP_UV(2)] = GS_SET_UV(8, (0x70 << 4) + 8);
        g[GS_STRIP_UV(3)] = GS_SET_UV((0x7F << 4) + 8, (0x70 << 4) + 8);
        q = p;
        p += 2;
        q[0] = GS_STRIP_END_TAG;
        q[1] = 0;
        *p++ = 0;
        *p++ = VIF_FLUSH | VIF_DIRECT(9);
        g = p;
        p += GS_STRIP_DWORDS;
        g[GS_STRIP_GIFTAG] = GS_STRIP_GIFTAG_VALUE;
        g[GS_STRIP_REGS] = GS_STRIP_REG_LIST;
        g[GS_STRIP_PRIM] = GS_SET_PRIM(GS_PRIM_TRISTRIP, 1, 1, 0, 0, 0, 1, 0, 0);
        g[GS_STRIP_TEX0] = GS_SET_TEX0(tbp2, 2, GS_PSM_CT32, 7, 7, 1, 0, 0, 0, 0, 0, 1);
        g[GS_STRIP_RGBAQ(0)] = rgbaq;
        g[GS_STRIP_RGBAQ(1)] = rgbaq;
        g[GS_STRIP_RGBAQ(2)] = rgbaq;
        g[GS_STRIP_RGBAQ(3)] = rgbaq;
        g[GS_STRIP_XYZ(0)] = GS_SET_XYZ((toWindow(0) - D_003C1180 / 2) << 4,
                                        (toWindow(0) - D_003C118C / 2) << 4, 0);
        g[GS_STRIP_XYZ(1)] = GS_SET_XYZ((toWindow(D_003C1180 / 2) - D_003C1180 / 2) << 4,
                                        (toWindow(0) - D_003C118C / 2) << 4, 0);
        g[GS_STRIP_XYZ(2)] = GS_SET_XYZ((toWindow(0) - D_003C1180 / 2) << 4,
                                        (toWindow(224) - D_003C118C / 2) << 4, 0);
        g[GS_STRIP_XYZ(3)] = GS_SET_XYZ((toWindow(D_003C1180 / 2) - D_003C1180 / 2) << 4,
                                        (toWindow(224) - D_003C118C / 2) << 4, 0);
        g[GS_STRIP_UV(0)] = GS_SET_UV(8, 8);
        g[GS_STRIP_UV(1)] = GS_SET_UV((0x7F << 4) + 8, 8);
        g[GS_STRIP_UV(2)] = GS_SET_UV(8, (0x70 << 4) + 8);
        g[GS_STRIP_UV(3)] = GS_SET_UV((0x7F << 4) + 8, (0x70 << 4) + 8);
        q = p;
        p += 2;
        q[0] = GS_STRIP_END_TAG;
        q[1] = 0;
    }
    *p++ = 0;
    *p++ = VIF_DIRECT(4);
    *p++ = GIFTAG_NREG1 | GIFTAG_EOP | 3;
    *p++ = GS_AD;
    *p++ = GS_SET_FRAME(FILTER_WORK_BP / 32, D_003C1180 / 64, GS_PSM_CT32, 0);
    *p++ = GS_FRAME_1;
    *p++ = GS_SET_ZBUF(0xF8, GS_PSM_Z16S, 0);
    *p++ = GS_ZBUF_1;
    *p++ = 0;
    *p++ = GS_TEXFLUSH;
    /* (char *): the packet's length is taken in bytes, then in quadwords */
    tag->qwc = (((char *)p - (char *)tag) >> 4) - 1;
    func_0031A650(D_00754C80, kind, prio, tag, 0);
}

