/* sn-2.95.3-136: the player's walk-to-target step (its entry in the player's state table
 * D_003BD0F0 is at 0x3BD254): start the walk motion and turn to the target, then advance until the
 * player stalls or reaches the target, and push the null speed. */
#include "godhand/cGameObj.h"
#include "godhand/cEm00.h"
#include "godhand/pl00.h"
#include "godhand/vecInline.h"
#include "godhand/cObjBase.h"
#include "godhand/motion.h"
#include "godhand/capVu0.h"
#include "godhand/cObjBaseFn.h"

extern int moveMotion(void *a0);

#define WALK_STALL_FRAMES  2            /* stalled frames in a row that end the walk */

__attribute__((section(".text.func_00114AC0")))
void func_00114AC0(pl00 *self)
{
    float r;
    float d;

    switch (self->base.step) {
    case 0:
        self->comboSlot = 0;
        self->comboSet = 0;
        func_002A8578(self, EM_RES_REC(EM_RES(&self->base), 0x48),
                      EM_RES_REC(EM_RES(&self->base), 0x4C), 3, 0.0f, 0, 0);
        cGameObj_SetTgtTurn(&self->base, &self->base.unk580, 3.1415927f);
        self->stepCount = 0;
        self->unk1590.x = 99999.9f;
        self->unk1590.y = 99999.9f;
        self->unk1590.z = 99999.9f;
        self->base.step += 1;
    case 1:
        self->base.motionFlags |= 8;
        moveMotion(self);
        d = capVu0MagnitudeSqXZ(&self->unk1590.x, &self->base.posA.x);
        r = self->unk1588 * 0.5f;
        if (d < r * r) {
            if (++self->stepCount >= WALK_STALL_FRAMES) {
                self->base.mode = 0;
                self->base.phase = 0;
                self->base.step = 0;
                self->base.stepArg = 0;
            }
        } else {
            self->stepCount = 0;
        }
        vec3_copy(&self->unk1590.x, &self->base.posA.x);
        d = capVu0MagnitudeSqXZ(&self->base.pos->x, &self->base.unk580.x);
        if (d < 4.0f) {
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        self->base.nullSpeed.x = 0.0f;
        self->base.nullSpeed.y = 0.0f;
        /* retail stores the distance-based speed, then overwrites it with 2.0 */
        self->base.nullSpeed.z = d > 6.25f ? 2.0f : 1.0f;
        self->base.nullSpeed.z = 2.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
}
