/* sn-2.95.3-136 matched TU. */
#include "godhand/mdlPkt.h"

/* Build record idx's packet at q and note it for buffer buf: the VIF set-up of the record's TEX0,
 * then a call into the vertex body from func_00154E98, whose end tag becomes a return tag. The body
 * returns to q[3], left unwritten here: func_00154A90 writes that tag (0x154CFC, 0x154D44). */
__attribute__((section(".text.func_00154DA0")))
PktQw *func_00154DA0(cModelNode *self, PktQw *q, int idx, int buf)
{
    PackRef r;          /* the pair on the stack; two plain pointers, 46 words differ */
    PktQw *top;         /* the call tag; q[-4] in its place, 64 for 61 */

    self->recPkt[buf][idx] = q;
    q->s.lo = 0x10000002;               /* DMA cnt, 2; the call tag below replaces it, but
                                         * without this store, 58 for 61 */
    q->s.w8 = 0x11000000;               /* VIF FLUSH */
    q->s.wC = 0x50000002;               /* VIF DIRECT, 2 qwords */
    q[1].s.lo = 0x1000000000008001L;    /* GIFtag: one A+D register, end of packet */
    q[1].s.w8 = 0xE;                    /* REGS: A+D */
    q[1].s.wC = 0;
    r.base = self->data;
    /* the record is at its offset from the pack's start; the sum is on (int), because with pointer
     * addition 11 words differ */
    r.rec = (MdlRec *)(r.base->recOfs[idx] + (int)r.base);
    q[2].ad.data = D_00747BB8[self->texBank + r.rec->texNo].q[0];
    q[2].ad.addr = 6;                   /* TEX0_1 */
    top = q;
    q += 4;
    top->s.lo = DMA_ADDR(q) | 0x50000002;   /* DMA call of the body that follows */
    q = func_00154E98(self, q, idx, buf);
    q[-1].all = 0;      /* cleared, then written (0x154E74); without it, 60 for 61 */
    q[-1].s.lo = 0x60000000;            /* DMA ret, over the body's end tag */
    q[-1].s.w8 = 0;
    q[-1].s.wC = 0;
    return q;
}
