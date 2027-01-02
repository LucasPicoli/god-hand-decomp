/* sn-2.95.3-136 matched TU. */
#include "godhand/cActionButton.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cSceAtManager.h"
#include "godhand/cVec.h"
#include "godhand/gameWork.h"
#include "godhand/mtx.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"
#include "godhand/vecInline.h"

#define SCEAT_TYPE_NUM  14              /* handlers in D_003C2650 (0x2C1968) */

/* 1 when the unit has frame flag bit, else 0. Returned as a byte: as an int, 168 words differ
 * (of 305). */
static __inline__ unsigned char cSceAtUnit_frame(cSceAtUnit *unit, unsigned int bit)
{
    int on = 0;

    if (unit->frameFlags & bit)
        on = 1;
    return on;
}

/* The unit's type. With unit->type in the test for types 7 and 8, its two compares become one
 * (303 for 305 instructions). */
static __inline__ int cSceAtUnit_type(cSceAtUnit *unit)
{
    return unit->type;
}

/* The bits of the system flags that mask has, in 64 bits, as func_002A87E8 and
 * cSnd_UpdateListener read the same word. Our guess: the asm shows a plain test (0x2C189C to
 * 0x2C18A8). With an int mask the compiler loads the constant later (3 words differ (of 305)). */
static __inline__ unsigned long sysFlags(const int *flags, unsigned long mask)
{
    return *flags & mask;
}

/* Once a frame: check the player against every unit's area, keep the unit's frame flags and run
 * the handlers of the units that answer to what happened. A line ahead of the player that hits
 * something moves the far point there. A unit with SCEAT_HIT_BUTTON sets the action button
 * instead. Any unit with dataC set is handled as type 2, and a type 2 unit without it is left out.
 * While SYSFLAG_SOFT_EVENT is set only types 7 and 8 run. Once one handler has returned 1, only
 * types with repeat set still run. The enter and leave flags of every unit are then worked out
 * again. Returns 1 when a handler did, else 0. */
__attribute__((section(".text.func_002C1618")))
int func_002C1618(cSceAtManager *self)
{
    cVec ahead;
    cVec pos;
    cVec hit;
    cGameObj *pl;
    cSceAtUnit *unit;
    int ret;
    unsigned int ev;
    int kind;
    int now;
    int prev;

    pl = Getplayer();
    cVec_zero(&ahead);
    cVec_zero(&pos);
    vec3_set(&ahead.x, 0.0f, 0.4f, 1.0f);
    ret = 0;    /* set here: before Getplayer, 33 words differ (of 305) */
    Tramp_func_0030A2B0_001508D8(&ahead, pl->mtx, &ahead);
    cVec_copy3(&pos, pl->pos);
    pos.y += 0.4f;
    cVec_zero(&hit);
    if (ChkLine(&pos, &ahead, &hit, 0, 7, 0x10, 0, 0, 0, 0, 0, 0, 1))
        cVec_copy3(&ahead, &hit);

    ev = SCEAT_EV_ALWAYS;
    if (D_007474A0.trg & 1)
        ev |= SCEAT_EV_TRG;
    if (D_007474A0.unk178 & 1)
        ev |= SCEAT_EV_UNK04;

    unit = cSceAtManager_getUnitList(self);
    for (;;) {
        ev &= ~(SCEAT_EV_ENTER | SCEAT_EV_LEAVE | SCEAT_EV_UNK40);
        unit = cSceAtManager_getNextUnit(self, unit);
        if (unit == 0)
            break;
        unit->frameFlags &= ~SCEAT_FRAME_ENTER;
        unit->frameFlags &= ~SCEAT_FRAME_LEAVE;
        if (func_002C0E68(unit) == 0) {
            unit->frameFlags &= ~SCEAT_FRAME_PREV;
            continue;
        }
        if (func_002C1AE0(self, unit, &ahead.x, &pos.x) == 0) {
            unit->frameFlags &= ~SCEAT_FRAME_NOW;
            prev = cSceAtUnit_frame(unit, SCEAT_FRAME_PREV);
            if (prev == 0)
                continue;
            ev |= SCEAT_EV_LEAVE;
            unit->frameFlags |= SCEAT_FRAME_LEAVE;
        } else {
            unit->frameFlags |= SCEAT_FRAME_NOW;
            if (ev & SCEAT_EV_TRG)
                unit->frameFlags |= SCEAT_FRAME_TRG;
            now = cSceAtUnit_frame(unit, SCEAT_FRAME_NOW);
            prev = cSceAtUnit_frame(unit, SCEAT_FRAME_PREV);
            if ((prev ^ now) & now) {
                ev |= SCEAT_EV_ENTER;
                unit->frameFlags |= SCEAT_FRAME_ENTER;
            }
            if (unit->frameFlags & SCEAT_FRAME_UNK26)
                ev |= SCEAT_EV_UNK40;
        }
        if (unit->type == 2 && unit->dataC == 0)
            continue;
        if (sysFlags(&D_007474A0.flags5E4, SYSFLAG_SOFT_EVENT)) {
            if (cSceAtUnit_type(unit) >= 9 || cSceAtUnit_type(unit) < 7)
                continue;
        }
        kind = 2;
        if (unit->dataC == 0)
            kind = unit->type;
        if (unit->hitKind & SCEAT_HIT_BUTTON) {
            if (func_002C1CC8(self, unit) == 1) {
                if (kind == 6)
                    cActionButton_set(&D_00568288, unit->listNo, unit->actType, 0,
                                      unit->buttonCmd.handler, unit->buttonCmd.arg, 0);
                else
                    /* casts: the unit is the callback's argument, passed as an int */
                    cActionButton_set(&D_00568288, unit->listNo, unit->actType, 0,
                                      (void (*)())D_003C2650[kind].handler, (int)unit, 2);
            }
        } else if (unit->hitKind & ev) {
            if (kind < SCEAT_TYPE_NUM && (ret == 0 || D_003C2650[kind].repeat == 1)) {
                unit->frameFlags |= SCEAT_FRAME_HANDLED;
                if (D_003C2650[kind].handler(unit, ev) == 1)
                    ret = 1;
                if (unit->hitKind & SCEAT_HIT_ONCE) {
                    if (unit->type != 2 || unit->dataC != 0)
                        cSceAtUnit_SetDisable(unit, 0);
                }
            }
        }
    }

    unit = cSceAtManager_getUnitList(self);
    while ((unit = cSceAtManager_getNextUnit(self, unit)) != 0) {
        now = cSceAtUnit_frame(unit, SCEAT_FRAME_NOW);
        prev = cSceAtUnit_frame(unit, SCEAT_FRAME_PREV);
        if ((prev ^ now) & now)
            unit->frameFlags |= SCEAT_FRAME_ENTER;
        else
            unit->frameFlags &= ~SCEAT_FRAME_ENTER;
        if ((prev ^ now) & prev)
            unit->frameFlags |= SCEAT_FRAME_LEAVE;
        else
            unit->frameFlags &= ~SCEAT_FRAME_LEAVE;
    }
    return ret;
}
