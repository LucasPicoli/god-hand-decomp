/* sn-2.95.3-136 matched TU. */
/* C++: the script header is held by a class, whose one pointer retail stores on the stack and never
 * reads back (0x155558). With a plain pointer 19 words differ (of 199). */
extern "C" {

#include "godhand/cModel.h"
#include "godhand/gsPacket.h"
#include "godhand/mdlPkt.h"
#include "godhand/sceVu0.h"

#define REC_MAX  16         /* entries of a row of cModelNode.recPkt (0x155564) */

/* Set node up for data of one part: its constants to their defaults, and for each frame
 * parity the draw packet and, from q on, one packet per record (func_00155678), each one leading to
 * the next. Returns the quadword after the last, or 0 when there are more than REC_MAX records. */
__attribute__((section(".text.func_00155358")))
PktQw *func_00155358(cModelNode *node, PktQw *q, int unused)
{
    cModelNodeConst *vu;
    PktQw *pk;
    unsigned short num;
    int buf;
    int n;
    int i;
    int ztst;                   /* TEST_1 ZTST: 1 always, 2 greater or equal */

    node->uvScroll[0] = 0.0f;
    node->uvScroll[1] = 0.0f;
    node->color[0] = 1.0f;
    node->color[1] = 1.0f;
    node->color[2] = 1.0f;
    node->alpha = 1.0f;
    buf = 0;
    do {
        pk = (PktQw *)node->packet[buf];    /* cast: a draw packet is 11 quadwords */
        vu = &node->vuConst[buf];
        sceVu0UnitMatrix(vu->mtx10);
        sceVu0UnitMatrix(vu->mtx90);

        /* DMA ref of vu, and the VIF codes at its head that unpack it */
        pk[0].s.lo = DMA_ADDR(vu) | 0x3000000D;
        pk[0].s.w8 = 0;
        pk[0].s.wC = 0;
        vu->head.unk00 = 0;
        vu->head.unk04 = 0;
        vu->head.vif = 0x1000404;           /* STCYCL 4, 4 */
        vu->head.unk0C = 0x6C0C0008;        /* UNPACK V4-32, 12 quadwords to 8 */

        /* DMA cnt and VIF DIRECT of five quadwords: a GIF tag and four GS registers */
        pk[1].s.lo = 0x10000005;
        pk[1].s.w8 = 0;
        pk[1].s.wC = 0x50000005;
        pk[2].s.lo = 0x1000000000008004L;
        pk[2].s.w8 = GS_AD;
        pk[2].s.wC = 0;
        ztst = 2;
        if (node->dispFlags & CMODEL_NODE_NO_ZTEST)
            ztst = 1;
        if (node->dispFlags & CMODEL_NODE_BLEND)
            pk[3].ad.data = GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, ztst);
        else if (!(node->dispFlags & CMODEL_NODE_NO_ATEST))
            pk[3].ad.data = GS_SET_TEST(1, 6, 0x7F, 0, 0, 0, 1, ztst);
        else
            pk[3].ad.data = GS_SET_TEST(0, 6, 1, 0, 0, 0, 1, ztst);
        pk[3].ad.addr = GS_TEST_1;
        pk[4].ad.data = 0xFFFFFF3800000360L;
        pk[4].ad.addr = GS_TEX1_1;
        pk[5].ad.data = GS_SET_ALPHA(0, 1, 0, 1, 0x80);
        pk[5].ad.addr = GS_ALPHA_1;
        pk[6].ad.data = 0;
        pk[6].ad.addr = GS_CLAMP_1;

        pk[7].s.lo = 0x10000000;            /* two empty DMA cnt tags */
        pk[7].s.w8 = 0;
        pk[7].s.wC = 0;
        pk[8].s.lo = 0x10000000;
        pk[8].s.w8 = 0;
        pk[8].s.wC = 0;
        pk[9].s.lo = DMA_ADDR(q) | 0x50000000;  /* DMA call of the first record's packet */
        pk[9].s.w8 = 0;
        pk[9].s.wC = 0;

        ScrHeaderRef data(node->data);

        num = data.hdr->recNum;
        n = num & 0xFF;
        node->recNum = num;
        if (n > REC_MAX)
            return 0;
        i = 0;
        do {
            q = func_00155678(node, q, i, buf);
            node->recPkt[buf][i][3].s.lo = DMA_ADDR(q) | 0x20000000;    /* DMA next */
            node->recPkt[buf][i][3].s.w8 = 0;
            node->recPkt[buf][i][3].s.wC = 0;
            i++;
        } while (--n != 0);
        node->recPkt[buf][i - 1][3].s.lo = 0x60000000;      /* DMA ret */
        node->recPkt[buf][i - 1][3].s.w8 = 0;
        node->recPkt[buf][i - 1][3].s.wC = 0;
        pk[10].s.lo = 0x70000000;           /* DMA end */
        pk[10].s.w8 = 0;
        pk[10].s.wC = 0x11000000;           /* VIF FLUSH */
        buf++;
    } while (buf < 2);
    return q;
}

}
