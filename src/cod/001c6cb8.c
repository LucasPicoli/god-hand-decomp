/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmSub.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/cDoor.h"

/* This frame's shake of a move record: push is movePos as a unit vector scaled to 1/100 and turn
 * is moveRot as a unit vector scaled by CDOOR_DEG2RAD (a zero vector stays zero). Each is then
 * multiplied by its own fRand1_1() times the strength for the part of the move: vibX while time
 * <= vibFrames, else vibZ once time > length - vibPeriod, else vibY. The three branches share the
 * turn multiply (0x1C70B8). Both are zero when the record doesn't shake. */
__attribute__((section(".text.func_001C6CB8")))
void func_001C6CB8(cOmSub *self, cVec *push, cVec *turn)
{
    CVEC_TEMPS;
    float amp;

    if (self->flags & COMSUB_F_VIBRATE) {
        cVec_copy3(push, &self->movePos);
        cVec_copy3(turn, &self->moveRot);
        if (!(push->x == 0.0f && push->y == 0.0f && push->z == 0.0f))
            CVEC_SET_UNIT(*push, push);
        if (!(turn->x == 0.0f && turn->y == 0.0f && turn->z == 0.0f))
            CVEC_SET_UNIT(*turn, turn);
        CVEC_INIT_MUL_S(ret_, push, 0.01f);
        cVec_copy3(push, &ret_);
        CVEC_INIT_MUL_S(ret_, turn, CDOOR_DEG2RAD);
        cVec_copy3(turn, &ret_);
        if (self->time <= self->vibFrames) {
            CVEC_INIT_MUL_S(ret_, push, fRand1_1() * self->vibX);
            cVec_copy3(push, &ret_);
            amp = fRand1_1() * self->vibX;
        } else if (self->length - self->vibPeriod < self->time) {
            CVEC_INIT_MUL_S(ret_, push, fRand1_1() * self->vibZ);
            cVec_copy3(push, &ret_);
            amp = fRand1_1() * self->vibZ;
        } else {
            CVEC_INIT_MUL_S(ret_, push, fRand1_1() * self->vibY);
            cVec_copy3(push, &ret_);
            amp = fRand1_1() * self->vibY;
        }
        CVEC_INIT_MUL_S(ret_, turn, amp);
        cVec_copy3(turn, &ret_);
    } else {
        /* with chained assignments, 289 instructions for 287 */
        push->x = 0.0f;
        push->y = 0.0f;
        push->z = 0.0f;
        turn->x = 0.0f;
        turn->y = 0.0f;
        turn->z = 0.0f;
    }
}
