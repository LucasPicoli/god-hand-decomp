/* sn-2.95.3-136 matched TU. */

#include "godhand/angle.h"
#include "godhand/cActionButton.h"
#include "godhand/cGameObj.h"
#include "godhand/cOm4f.h"
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/fpu.h"
#include "godhand/player.h"
#include "godhand/vu0.h"

#define DOOR_REACH_HEIGHT   2.0f
#define DOOR_REACH_SQ       2.25f       /* 1.5 across the ground */
#define DOOR_FACING_RANGE   1.3089969f  /* 75 degrees */

#define DOOR_BUTTON_OPEN    0x1E        /* cActionButton_set's life argument (0x1A4798) */
#define DOOR_BUTTON_CLOSE   0x1F

/* While the door is idle and unlocked, and the player stands close to it and faces it, offer the
 * action button that opens it, or closes it when it is open. Then keep the partner door in
 * step. */
__attribute__((section(".text.func_001A4650")))
void func_001A4650(cOm4f *self)
{
    cVec me;
    cVec pl;
    cVec d;
    cVec tmp_;
    float dy;

    if (cOm4f_isActive(self) == 0 && self->lock == 0) {
        /* (cGameObj *): a cOm4f starts with a cGameObj's fields. */
        CVEC_COPY(me, cGameObj_vLockOn((cGameObj *)self));
        CVEC_COPY(pl, cGameObj_vLockOn(Getplayer()));
        dy = me.y - pl.y;
        FPU_ABS_S(dy);
        me.y = pl.y;
        {
            /* Retail forms the addresses of pl, the temporary and d before the subtraction
             * (0x1A46CC to 0x1A46D4). Without to, 5 words differ of 105; without diff, 104
             * instructions for 105. */
            cVec *to = &pl;
            cVec *diff = &d;

            CVEC_INIT_SUB_SPLIT_VIA_T(*diff, tmp_, &me, to);
            if (dy < DOOR_REACH_HEIGHT && capVu0LengthSq(diff) < DOOR_REACH_SQ) {
                if (Dest_ck(&pl.x, cGameObj_vGetRot(Getplayer())->y, &me.x,
                            DOOR_FACING_RANGE) != 0) {
                    /* (int): the button keeps the handler's argument as an int. */
                    if (cOm4f_isOpen(self) == 0) {
                        cActionButton_set(&D_00568288, 4, DOOR_BUTTON_OPEN, 0,
                                          Tramp_cOm4f_setOpen_1A4B90, (int)self, 0);
                    } else {
                        /* (int): the button keeps the handler's argument as an int. */
                        cActionButton_set(&D_00568288, 4, DOOR_BUTTON_CLOSE, 0,
                                          Tramp_cOm4f_setClose_1A4BB0, (int)self, 0);
                    }
                }
            }
        }
    }
    cOm4f_syncDoor(self);
}
