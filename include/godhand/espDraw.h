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

#ifdef __cplusplus
/* The colour c times k, and a plus b. By reference is our guess: retail keeps
 * the temporaries on the stack (0x3022D8 to 0x30244C). By value, func_00300EF8 is 1566 for 1574
 * instructions. */
static inline FxTrailColor colorScale(const FxTrailColor &c, float k)
{
    FxTrailColor r = c;

    r.r *= k;
    r.g *= k;
    r.b *= k;
    r.a *= k;
    return r;
}

static inline FxTrailColor colorAdd(const FxTrailColor &a, const FxTrailColor &b)
{
    FxTrailColor r = a;

    r.r += b.r;
    r.g += b.g;
    r.b += b.b;
    r.a += b.a;
    return r;
}

/* The colour as a class, for the key colours of func_002FC1A0: with FxTrailColor and a maker
 * function that is 538 for 514 instructions. Its scale and sum are colorScale's and colorAdd's, but
 * give an Rgba; with those two it is 538 as well. The class is our guess. */
struct Rgba : FxTrailColor {
    Rgba(const FxTrailColor &c) : FxTrailColor(c) {}
    Rgba(float r_, float g_, float b_, float a_) { r = r_; g = g_; b = b_; a = a_; }
};

static inline Rgba Rgba_scale(const Rgba &c, float k)
{
    Rgba r = c;

    r.r *= k;
    r.g *= k;
    r.b *= k;
    r.a *= k;
    return r;
}

static inline Rgba Rgba_add(const Rgba &a, const Rgba &b)
{
    Rgba r = a;

    r.r += b.r;
    r.g += b.g;
    r.b += b.b;
    r.a += b.a;
    return r;
}
#endif

/* Flags bit 7: the owner's alpha is not applied. 64-bit because retail shifts the flags with dsrl
 * in all five draw methods that test it (0x2E1A78, 0x2E519C, 0x2EAFE4, 0x2F3508, 0x2FF158). */
static inline unsigned long noOwnerAlpha(unsigned int flags)
{
    unsigned long wide = flags;

    return (wide >> 7) & 1;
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
