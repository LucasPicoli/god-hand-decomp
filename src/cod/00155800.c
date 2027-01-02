/* sn-2.95.3-136 matched TU. */
#include "godhand/mdlPkt.h"

/* A GIFtag's low doubleword: NLOOP and EOP from n; hi holds PRE, PRIM, FLG and NREG, from bit
 * 46 up, so it is widened to 64 bits before the shift. */
#define GIF_TAG(n, hi)  ((n) | ((unsigned long)(hi) << 46))

/* A DMA ref tag of qwc qwords at addr: VIF STCYCL 3, 1 in the tag, the UNPACK in code. A macro in
 * a bare block: as a static inline function, 6 words differ. */
#define MDL_REF(q, qwc, addr, code)                             \
    {                                                           \
        (q)->s.lo = ((qwc) | 0x30000000) | DMA_ADDR(addr);      \
        (q)->s.w8 = 0x01000103;                                 \
        (q)->s.wC = (code);                                     \
    }

/* Write record idx's vertex packets at q and return the qword after them. Each pass sends up to 38
 * vertices and advances by 36: a DMA cnt tag, two GIF tags (triangle strip, triangle fan), DMA ref
 * tags that UNPACK the positions and the streams at ofsUv and ofsNrm, and a VIF MSCNT. A DMA end
 * tag closes the chain. buf is not read. */
__attribute__((section(".text.func_00155800")))
PktQw *func_00155800(cModelNode *self, PktQw *q, int idx, int buf)
{
    PackRef r;                  /* the pair on the stack; two plain pointers, 165 for 167 */
    char *vtx;
    char *nrm;
    char *uv;
    int cnt;
    unsigned int n;             /* unsigned: zero-extends (0x155988), srl; int, 160 for 167 */

    r.base = self->data;
    /* (int), (MdlRec *): the record is at its offset from the pack's start; with pointer addition
     * on (char *), 4 words differ */
    r.rec = (MdlRec *)(r.base->recOfs[idx] + (int)r.base);
    /* (char *), (int): the stream offsets count from the record's start; with pointer addition on
     * (char *), 3 words differ */
    vtx = (char *)(r.rec->ofsVtx + (int)r.rec);
    nrm = (char *)(r.rec->ofsNrm + (int)r.rec);
    uv = (char *)(r.rec->ofsUv + (int)r.rec);
    cnt = r.rec->nVtx;
    do {
        n = cnt;
        if (cnt >= 38) {
            n = 38;
        }
        q->s.lo = 0x10000002;           /* DMA cnt, 2 qwords */
        q->s.w8 = 0x01000404;           /* VIF STCYCL 4, 4 */
        q->s.wC = 0x6C028000;           /* UNPACK V4-32, the 2 GIF tags to TOPS + 0 */
        q++;
        /* Each tag is stored, then stored again under the flag, as retail (0x1558FC, 0x15591C);
         * written as two ternaries, 172 for 167. */
        q->s.lo = GIF_TAG(n | 0x8000, 0xC0F9); /* 3 registers, PRIM 0x7C: triangle strip */
        if (self->dispFlags & CMODEL_NODE_NO_FOG) {
            q->s.lo = GIF_TAG(n | 0x8000, 0xC0B9); /* PRIM 0x5C */
        }
        q->s.w8 = 0x412;                    /* REGS: ST, RGBAQ, XYZF2 */
        q->s.wC = 0;
        q++;
        q->s.lo = GIF_TAG(n | 0x8000, 0xC0FB); /* PRIM 0x7D: triangle fan */
        if (self->dispFlags & CMODEL_NODE_NO_FOG) {
            q->s.lo = GIF_TAG(n | 0x8000, 0xC0BB); /* PRIM 0x5D */
        }
        q->s.w8 = 0x412;
        q->s.wC = 0;
        q++;
        /* n in units of 8 vertices, rounded up; in one statement, 2 words differ */
        n += 7;
        n >>= 3;
        /* DMA ref tags (0x30000000 | qwords), each with an UNPACK. The two arms leave one store of
         * w8 in retail (0x1559C4); written once after the if, 38 words differ. */
        if (!(self->dispFlags & CMODEL_NODE_VTX16)) {
            MDL_REF(q, n * 8, vtx, (n * 8 << 16) | 0x6C008002);     /* V4-32 to TOPS + 2 */
        } else {
            MDL_REF(q, n * 4, vtx, (n * 8 << 16) | 0x6D008002);     /* V4-16 to TOPS + 2 */
        }
        q++;
        MDL_REF(q, n * 2, uv, (n * 8 << 16) | 0x6E00C003);          /* unsigned V4-8 to TOPS + 3 */
        q++;
        MDL_REF(q, n * 2, nrm, (n * 8 << 16) | 0x65008004);         /* V2-16 to TOPS + 4 */
        q++;
        q->s.lo = 0x30000000;
        q->s.w8 = 0x17000000;           /* VIF MSCNT */
        q->s.wC = 0x01000404;           /* VIF STCYCL 4, 4 */
        q++;
        cnt -= 36;
        if (!(self->dispFlags & CMODEL_NODE_VTX16)) {
            vtx += 36 * 16;
        } else {
            vtx += 36 * 8;
        }
        nrm += 36 * 4;
        uv += 36 * 4;
    } while (cnt > 0);
    q->all = 0;     /* cleared, then written (0x155A5C); without it, 165 for 167 */
    q->s.lo = 0x70000000;               /* DMA end */
    q->s.w8 = 0;
    q->s.wC = 0;
    return q + 1;
}
