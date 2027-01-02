/* sn-2.95.3-136 matched TU. C++: the position and the rotation matrix share the stack slot at
 * sp+0x50 (0x303780, 0x30380C); with the same code as C, 260 for 262 instructions. */
extern "C" {
#include "godhand/cGameObj.h"
#include "godhand/cNode.h"
#include "godhand/espNodeFn.h"
#include "godhand/espSys.h"
#include "godhand/fpu.h"
#include "godhand/gameWork.h"
#include "godhand/mtx.h"
#include "godhand/objField.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* The record's emitNum, 0 when it is negative. The helper is our guess. */
static __inline__ int espEmitter_num(espEmitter *self)
{
    return self->rec->emitNum > 0 ? self->rec->emitNum : 0;
}

/* How many nodes the emitter emits this frame. 0 until its time is past delay, and from the time it
 * is past emitEnd, where the emitter is also marked finished. A record with ESP_OPT_RANDOM_SKIP
 * gives 0 in half of the frames.
 * The first time through (flag 0x800000) the emitter is placed: a record with bit 7 of its first
 * byte runs the emitter's four update methods; any other takes the parent's matrix (with the
 * owner's axes for a record with flag 0x400000) times the parameters' rotation and translation, or
 * the emitter's own matrix when it has no parent, and sets its rotation and place from that.
 * Without a wait in the record it emits every frame, or, on the clock, each time the clock has
 * gone one frame on. With one it emits when emitWait has run out, and sets it again from the
 * record: emitWaitAdd is added in proportion to the time, down to 0. */
__attribute__((section(".text.func_003035D0")))
int func_003035D0(espEmitter *self)
{
    /* Converted to a whole number and back in the FPU (0x3035F4, 0x3035F8); as (float)(int),
     * 266 for 262 instructions. */
    float t = fpu_trunc(self->time);

    /* (float) here and below: the record and emitter keep whole frames. */
    if (t <= (float)self->delay)
        return 0;
    if (self->emitEnd > 0 && (float)self->emitEnd < t) { /* (float): whole frames */
        func_00302918(self);
        return 0;
    }
    if (self->rec->opt.bits & ESP_OPT_RANDOM_SKIP) {
        if ((func_0031D098(&self->seed) & 7) < 4)
            return 0;
    }
    if ((self->flags & 0x800000) == 0) {
        /* 64 bits wide: dsrl at 0x303698. As unsigned int, 1 word differs (of 262). */
        unsigned long alone = self->rec->opt.byte[0];

        if (alone >> 7) {
            /* The table holds a delta and a function; each call gets the emitter plus the delta.
             * (espEmitVt *): cNode's vt is untyped. (char *): the delta counts bytes. */
            ((espEmitVt *)self->base.vt)->upd2(
                (char *)self + ((espEmitVt *)self->base.vt)->upd2Delta);
            ((espEmitVt *)self->base.vt)->upd3(
                (char *)self + ((espEmitVt *)self->base.vt)->upd3Delta);
            ((espEmitVt *)self->base.vt)->upd0(
                (char *)self + ((espEmitVt *)self->base.vt)->upd0Delta);
            ((espEmitVt *)self->base.vt)->upd1(
                (char *)self + ((espEmitVt *)self->base.vt)->upd1Delta);
        } else {
            float m[4][4];
            cVec v;

            if (self->parent != 0) {
                float rm[4][4];
                float tm[4][4];

                if (self->rec->flags & 0x400000) {
                    MtxCopy(m, self->owner->mtx);
                    cVec_set4(&v, self->parent->mtx[12], self->parent->mtx[13],
                              self->parent->mtx[14], 1.0f);
                    m[3][0] = v.x;
                    m[3][1] = v.y;
                    m[3][2] = v.z;
                } else {
                    MtxCopy(m, self->parent->mtx);
                }
                MtxInitRotVec(rm[0], &self->param.unk10, 0);
                MtxInitTransVec(tm[0], &self->param.unk20.x);
                MtxMultiply(rm[0], tm[0], rm[0]);
                MtxMultiply(m[0], m[0], rm[0]);
            } else {
                MtxCopy(m, CallThenReturnPlusB0_002B6420_2B61B0(self));
            }
            cVec_zero(&v);
            func_00147C88(&v, m, 0);
            func_002B6230((char *)self, &v.x); /* it takes the node as bytes */
            {
                cVec pos;

                cVec_zero(&pos);
                ForwardVec3At30_147C60(&pos, m[0]);
                cNode_setLocalTranslation(&self->base, &pos);
            }
        }
        self->flags |= 0x800000;
    }
    /* Retail reads emitNum in each of the three places it returns it (0x303884, 0x3038B8,
     * 0x3039BC); without the second of them, 258 for 262 instructions. */
    if (self->rec->emitWaitAdd == 0 && self->rec->emitWait == 0) {
        if (((self->rec->flags & ESP_DATA_PAUSE) == 0 && (self->flags & 0x1000000))
            || (D_007474A0.flags5E4 & SYSFLAG_SLOWMO)) {
            func_002FA350(&self->emitClock);
            if (!(1.0f <= self->emitClock)) /* c.le.s at 0x3038A0 */
                return 0;
            self->emitClock = 0.0f;
            return espEmitter_num(self);
        }
        return espEmitter_num(self);
    }
    if (((self->rec->flags & ESP_DATA_PAUSE) == 0 && (self->flags & 0x1000000))
        || (D_007474A0.flags5E4 & SYSFLAG_SLOWMO))
        func_002FA3E0(&self->emitWait);
    else
        self->emitWait -= 1.0f;
    if (!(self->emitWait <= 0.0f)) /* c.le.s at 0x303930 */
        return 0;
    self->emitWait = (float)self->rec->emitWait; /* (float): whole frames */
    if (self->rec->emitWaitAdd != 0) {
        /* (int): only whole frames are added (0x30398C). */
        self->emitWait += (float)(int)(self->time / (float)self->emitEnd
                                       * (float)self->rec->emitWaitAdd);
        if (self->emitWait < 0.0f)
            self->emitWait = 0.0f;
    }
    return espEmitter_num(self);
}

}
