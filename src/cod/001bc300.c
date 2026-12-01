/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmDoor.h"
#include "godhand/cOmBase.h"
#include "godhand/cCamera.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/ColiseumBattle.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

extern int Dest_ck(float *from, float *to, float cur, float max);

/* While shut: once an actor has touched the door for 5 frames, start it
 * opening (DOOR_OPEN_NEAR or DOOR_OPEN_FAR by which side of the closed
 * heading the actor is on). While open: close it, unless the player or an
 * enemy is within size[0] + 0.7 of it and, by Dest_ck, within 100 degrees
 * either side of the heading closedHeading - 90 degrees. */
__attribute__((section(".text.func_001BC300")))
void func_001BC300(cOmDoor *self)
{
    /* In retail's stack order: the offset from the player, the offset from an
     * enemy (first the player's difference, copied out to toPlayer), then each
     * enemy's difference before it is copied out. Declared in the other order:
     * 42 words off. */
    cVec toPlayer __attribute__((aligned(16)));
    cVec toEm __attribute__((aligned(16)));
    cVec tmp __attribute__((aligned(16)));
    /* lwu, as retail reads it; the field tested directly: 1 word off. */
    long flags = self->flags620;

    if ((flags & DOOR_FLAG_OPEN) == 0) {
        if (self->toucher != 0 && self->touchTime >= 5) {
            float yaw = Adjust_theta(self->base.rot.y - DOOR_ANGLE_90);
            float d = Turn_dest(&self->base.pos->x, yaw,
                                &self->toucher->pos->x, 3.1415927f);
            if (d >= 0.0f)
                cOmDoor_setOpen(self, DOOR_OPEN_NEAR, 0);
            else
                cOmDoor_setOpen(self, DOOR_OPEN_FAR, 0);
        }
        return;
    }
    {
        float rad = self->size[0] + 0.7f;
        float r2 = rad * rad;
        float yaw;
        int canClose;
        ColiseumEmNode *node;

        VU0_ZERO_VSUB_XYZ_TO(&toEm, 0, self->base.pos, Getplayer()->pos);
        CVEC_COPY(toPlayer, &toEm);
        yaw = Adjust_theta(self->closedHeading + -DOOR_ANGLE_90);
        if (capVu0LengthSq(&toPlayer) < r2) {
            if (Dest_ck(&self->base.pos->x, &Getplayer()->pos->x, yaw, DOOR_ANGLE_100) == 1)
                return;
        }
        canClose = 1;
        node = D_005869F0;
        /* Retail tests the list head once before the loop and the next link at
         * its bottom (0x1BC474, 0x1BC4E8); a while or for loop is 144 words
         * against 142, 18 off. */
        if (node != 0) do {
            ColiseumEm *em = node->em;

            VU0_ZERO_VSUB_XYZ_TO(&tmp, 0, self->base.pos, em->pos);
            CVEC_COPY(toEm, &tmp);
            if (capVu0LengthSq(&toEm) < r2) {
                if (Dest_ck(&self->base.pos->x, &em->pos->x, yaw, DOOR_ANGLE_100) == 1) {
                    canClose = 0;
                    break;
                }
            }
        } while ((node = node->next) != 0);
        /* == 1, as retail tests it (0x1BC4F0); if (canClose):
         * 7 words off. */
        if (canClose == 1) {
            cOmDoor_setClose(self, 0);
        }
    }
}
