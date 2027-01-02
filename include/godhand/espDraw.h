/* include/godhand/espDraw.h - inline helpers shared by the effect nodes' draw methods. The helpers
 * and their names are our guess. */
#ifndef GODHAND_ESPDRAW_H
#define GODHAND_ESPDRAW_H

#include "godhand/cFxTrail.h"
#include "godhand/cObjGround.h"
#include "godhand/espSys.h"
#include "godhand/espSprite.h"
#include "godhand/gsPacket.h"
#include "godhand/mdlPkt.h"

/* c with every component times k. */
static inline FxTrailColor colorScale(FxTrailColor c, float k)
{
    c.r *= k;
    c.g *= k;
    c.b *= k;
    c.a *= k;
    return c;
}

/* Flags bit 7: the owner's alpha is not applied. 64-bit because retail shifts the flags with dsrl
 * in all five draw methods that test it (0x2E1A78, 0x2E519C, 0x2EAFE4, 0x2F3508, 0x2FF158). */
static inline unsigned long noOwnerAlpha(unsigned long flags)
{
    return (flags >> 7) & 1;
}

#ifdef __cplusplus
/* Holds every component of c in [lo, hi]. */
static inline void clampColor(FxTrailColor &c, float lo, float hi)
{
    if (c.r < lo) c.r = lo;
    if (c.g < lo) c.g = lo;
    if (c.b < lo) c.b = lo;
    if (c.a < lo) c.a = lo;
    if (c.r > hi) c.r = hi;
    if (c.g > hi) c.g = hi;
    if (c.b > hi) c.b = hi;
    if (c.a > hi) c.a = hi;
}
#endif

/* 1 when the node has a link to use; a link whose owner is gone is dropped. */
static inline int linkOn(EspAnim *self)
{
    cObjLink *link = self->link;

    if (link) {
        if (link->owner->objFlags >= 0) {
            if (func_00307118(link) == 1)
                return 1;
        } else {
            self->link = 0;
        }
    }
    return 0;
}

/* Write one ST qword and return the next qword. */
static inline PktQw *pktST(PktQw *p, float s, float t)
{
    p->st.s = s;
    p->st.t = t;
    p->ad.addr = GS_ST;
    return p + 1;
}

/* Write one A+D qword and return the next qword. Retail forms the register's number before the
 * data (0x2EBB5C, 0x2EBB64), so reg comes first. */
static inline PktQw *pktAd(PktQw *p, unsigned long reg, unsigned long data)
{
    PktQw_setAd(p, data, reg);
    return p + 1;
}

/* Clear the low bit of the halfword D_0061B7A0 points to, if any, then write the next GIF tag and
 * return the qword after it. The caller's values are formed before the test: 0x2EB7EC and, in the
 * branch's delay slot, 0x2EBB34. regs is 64-bit: as unsigned int, func_002E1A08 is 23 words off. */
static inline PktQw *pktTag(PktQw *p, unsigned long lo, unsigned long regs)
{
    if (D_0061B7A0)
        *D_0061B7A0 &= 0xFFFE;
    p->s.lo = lo;
    p->s.w8 = regs;
    p->s.wC = 0;
    return p + 1;
}

#endif
