/* sn-2.95.3-136 matched TU. */
#include "godhand/cCollisionSolid.h"
#include "godhand/cGameObj.h"
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"

/* A pickup item's flags: cOmItem_setScrCheck and cOmItem_setGetRangeLong set them. */
typedef struct OmItemObj {
    struct cGameObj base;
    char unk5B0[0x676 - 0x5B0];
    unsigned char getFlags;               /* 0x676 */
} OmItemObj;

#define GET_SCR_CHECK            0x01    /* also needs a clear line to the player */
#define GET_RANGE_LONG               0x04    /* uses the far range */

#define GET_NEAR_SQ           4.0f
#define GET_LONG_SQ            16.0f
#define GET_SMALL_SQ          1.0f
#define GET_EYE_HEIGHT        0.5f

/* True when the player is within the item's pickup range and, if the item asks for the check,
 * nothing blocks the line between them. */
__attribute__((section(".text.func_001C20D8")))
int func_001C20D8(OmItemObj *self)
{
    cVec me;
    cVec pl;
    cVec d;
    CVEC_TEMPS;
    cGameObj *player;
    cVec *mine;
    cVec *src;
    float range;
    long flags;
    long far;

    /* The position is taken into src and &me into mine first, as retail forms &me after the call
     * and before the load; with both written into CVEC_COPY(me, ...), 28 words differ (of 98). */
    /* cast: lockOnDelta adjusts this to the class that declares lockOn */
    src = cGameObj_vt(&self->base)->lockOn((char *)self + cGameObj_vt(&self->base)->lockOnDelta);
    mine = &me;
    CVEC_COPY(*mine, src);
    player = Getplayer();
    /* cast: lockOnDelta adjusts this to the class that declares lockOn */
    CVEC_COPY(pl, cGameObj_vt(player)->lockOn((char *)player + cGameObj_vt(player)->lockOnDelta));
    CVEC_ZERO(d);
    pl.y += GET_EYE_HEIGHT;
    /* with CVEC_SET_SUB for this and the copy, 101 instructions for 98 */
    CVEC_INIT_SUB(ret_, mine, &pl);
    cVec_copy3(&d, &ret_);
    range = GET_NEAR_SQ;
    flags = self->getFlags;
    /* GET_RANGE_LONG; a plain test of getFlags makes 96 instructions for 98 */
    far = flags >> 2 & 1;
    if (far == 1) {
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
        if (!(self->getFlags & GET_SCR_CHECK)) {
            return 1;
        }
        if (ChkLine(&me, &pl, 0, 0, 7, 0x204, 0, 0, 0, 0, 0, 0, 1) == 0) {
            return 1;
        }
    }
    return 0;
}
