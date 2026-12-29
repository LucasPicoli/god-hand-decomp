/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cOmEntry.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"

/* Bits of cOmEntry.state: cOmItem::setScrCheck and setGetRangeLong set them. */
#define GET_SCR_CHECK         0x01    /* also needs a clear line to the player */
#define GET_RANGE_LONG_BIT    2       /* uses the far range */

#define GET_NEAR_SQ           4.0f
#define GET_LONG_SQ           16.0f
#define GET_SMALL_SQ          1.0f
#define GET_EYE_HEIGHT        0.5f

/* Bit number bit of flags. Retail shifts and masks the byte as a 64-bit value and compares the
 * result with 1 (0x1C2184..0x1C21A0); the helper is our guess. */
static __inline__ long flagBit(long flags, int bit)
{
    return flags >> bit & 1;
}

/* True when the player is within the item's pickup range and, if the item asks for the check,
 * nothing blocks the line between them. */
__attribute__((section(".text.func_001C20D8")))
int func_001C20D8(cOmEntry *self)
{
    cVec me;
    cVec pl;
    cVec d;
    CVEC_TEMPS;
    cGameObj *player;
    cGameObjVt *vt;
    float range;

    /* casts, here and below: cOmBase starts with cGameObj, and lockOnDelta adjusts this to the
     * class that declares lockOn */
    vt = cGameObj_vt((cGameObj *)self);
    /* cast: the delta is in bytes */
    copyVecArg(&me, vt->lockOn((char *)self + vt->lockOnDelta));
    player = Getplayer();
    vt = cGameObj_vt(player);
    /* cast: the delta is in bytes */
    copyVecArg(&pl, vt->lockOn((char *)player + vt->lockOnDelta));
    CVEC_ZERO(d);
    pl.y += GET_EYE_HEIGHT;
    /* with CVEC_SET_SUB for this and the copy, 101 instructions for 98 */
    CVEC_INIT_SUB(ret_, &me, &pl);
    cVec_copy3(&d, &ret_);
    range = GET_NEAR_SQ;
    if (flagBit(self->state, GET_RANGE_LONG_BIT) == 1) {
        range = GET_LONG_SQ;
    }
    /* two arms: retail compares both ids; with one shared arm 4 words differ (of 98) */
    switch (self->base.actorId) {
    case 0x3EC:
        range = GET_SMALL_SQ;
        break;
    case 0x3ED:
        range = GET_SMALL_SQ;
        break;
    }
    if (capVu0LengthSq(&d) < range) {
        if (!(self->state & GET_SCR_CHECK)) {
            return 1;
        }
        if (ChkLine(&me, &pl, 0, 0, 7, 0x204, 0, 0, 0, 0, 0, 0, 1) == 0) {
            return 1;
        }
    }
    return 0;
}
