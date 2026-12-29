/* include/godhand/fClamp.h - float limits for the C++ units, every value by const reference: retail
 * stores each limit to the stack and never reads it back (0x1532C0 and 0x1532F4 in func_00153158,
 * 0x14A6BC in cModel_Trans). By value, func_00153158 is 427 for 428 instructions. */
#ifndef GODHAND_FCLAMP_H
#define GODHAND_FCLAMP_H

static __inline__ float fMax(const float &a, const float &b)
{
    return a < b ? b : a;
}

static __inline__ float fMin(const float &a, const float &b)
{
    return a < b ? a : b;
}

/* a held between lo and hi. */
static __inline__ float fClamp(const float &a, const float &lo, const float &hi)
{
    return fMin(fMax(a, lo), hi);
}

#endif /* GODHAND_FCLAMP_H */
