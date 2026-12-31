/* sn-2.95.3-136 matched TU. */
#include "godhand/cGameObj.h"
#include "godhand/cNode.h"
#include "godhand/mtx.h"
#include "godhand/vu0.h"
#include "godhand/espSys.h"
#include "godhand/gameWork.h"
#include "godhand/espSpawn.h"
#include "godhand/espNodeFn.h"
#include "godhand/cCamera.h"
#include "godhand/cVec.h"

/* Reached through slot 0x44FCBC of the emitter table D_0044FC98; no jal.
 * A ring emitter's frame: grow the ring radius, follow the parent without
 * its scale, count its age, then emit this frame's particles around the ring.
 * Returns at once when flags has 0x4000000 (0x3041FC). Returns after life
 * ends (0x304314). Returns after the parent-detach path when flags has
 * 0x40000000 (0x304478, 0x3044B4). */
__attribute__((section(".text.espEmitter_updateRing")))
void espEmitter_updateRing(espEmitter *self)
{
    int n;
    float step;

    if (self->flags & 0x4000000)
        return;
    self->flags |= 0x800000;
    self->flags |= 0x1000000;
    if (self->flags2 & 0x40)
        self->flags &= ~0x1000000;
    if (self->rec->flags & ESP_DATA_PAUSE)
        self->flags &= ~0x1000000;
    if (self->owner != 0 && self->owner->objFlags < 0) {
        self->unk18A = 0;
        /* func_00302918 takes int *; the emitter's flags sit at 0x114. */
        func_00302918((int *)self);
    }
    if (((self->rec->flags & ESP_DATA_PAUSE) == 0 && (self->flags & 0x1000000))
        || (D_007474A0.flags5E4 & SYSFLAG_SLOWMO))
        func_002FA350(&self->age);
    else
        self->age += 1.0f;
    /* (float): life is unsigned short (0x3042EC cvt.s.w). */
    if (self->life != 0 && (float)self->life <= self->age) {
        /* func_00302918 takes int *; the emitter's flags sit at 0x114. */
        func_00302918((int *)self);
        return;
    }
    /* (float): delay is short (0x30431C lh, 0x304328 cvt.s.w). */
    if ((float)self->delay <= self->time) {
        self->ringR += self->ringVel;
        self->ringVel = (self->ringVel + self->ringAcc) * self->ringDamp;
        /* The table holds a delta and a function; this is the emitter plus that delta.
         * (char *): the delta is a byte offset added to the emitter (0x304370). */
        ((espEmitVt *)self->base.vt)->upd2((char *)self + ((espEmitVt *)self->base.vt)->upd2Delta);
        ((espEmitVt *)self->base.vt)->upd3((char *)self + ((espEmitVt *)self->base.vt)->upd3Delta);
        ((espEmitVt *)self->base.vt)->upd0((char *)self + ((espEmitVt *)self->base.vt)->upd0Delta);
        ((espEmitVt *)self->base.vt)->upd1((char *)self + ((espEmitVt *)self->base.vt)->upd1Delta);
        if (self->parent != 0) {
            float pm[4][4];
            float m[4][4];
            cVec scale;
            float sm[4][4];

            MtxCopy(m, CallThenReturnPlusB0_002B6420_2B61B0(self));
            MtxCopy(pm, self->parent->mtx);
            VU0_SQC2_VF0_MEM(&scale, 0);
            MtxGetScaleVec(&scale, pm[0]);
            scale.x = 1.0f / scale.x;
            scale.y = 1.0f / scale.y;
            scale.z = 1.0f / scale.z;
            MtxInitScaleVec(sm, &scale);
            MtxMultiply(pm[0], pm[0], sm[0]);
            MtxMultiply(m[0], pm[0], m[0]);
            func_002B6350(&self->base, m);
        }
    }
    if (self->flags & 0x40000000) {
        if (func_002B5E58(&self->base) == 0) {
            /* func_002B5E50 returns the parent as int; func_002B5CF0 takes void *. */
            func_002B5CF0(self, (void *)func_002B5E50(self));
            func_003005D8(self);
        }
        return;
    }
    if (((self->rec->flags & ESP_DATA_PAUSE) == 0 && (self->flags & 0x1000000))
        || (D_007474A0.flags5E4 & SYSFLAG_SLOWMO))
        func_002FA350(&self->time);
    else
        self->time += 1.0f;
    n = func_003035D0(self);
    {
        float base[4][4];
        cVec rot;
        cVec trans;
        float rm[4][4];
        float tm[4][4];
        float wm[4][4];
        float out[4][4];

        MtxCopy(base, CallThenReturnPlusB0_002B6420_2B61B0(self));
        cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
        /* (float): n is int; retail converts it for the divide. */
        step = 6.2831855f / (float)n;
        /* Retail takes the 1.0 arm when sizeTo is 0 (0x304588) or the frames match (0x304598). */
        if (self->rec->emit.sizeTo != 0.0f && self->emitEnd != self->delay) {
            float t;

            /* (float): emitEnd and delay are shorts; the difference is converted. */
            t = self->time / (float)(self->emitEnd - self->delay);
            self->sizeRate = (1.0f - t) + self->rec->emit.sizeTo * t;
        } else
            self->sizeRate = 1.0f;
        cVec_set4(&trans, 0.0f, 0.0f, 0.0f, 1.0f);
        if (self->ringAxis == 0)
            trans.z = self->ringR;
        else if (self->ringAxis == 1)
            trans.x = self->ringR;
        else if (self->ringAxis == 2)
            trans.y = self->ringR;
        while (n-- > 0) {
            EspAnim *esp;

            func_002B6350(&self->base, base);
            MtxCopy(wm, CallThenReturnPlusB0_002B6420_2B61B0(self));
            MtxInitRotVec(rm[0], &rot, 0);
            MtxInitTransVec(tm[0], &trans.x);
            MtxMultiply(rm[0], rm[0], tm[0]);
            MtxMultiply(wm[0], wm[0], rm[0]);
            func_002B6350(&self->base, wm);
            MtxCopy(out, CallThenReturnPlusB0_002B6420_2B61B0(self));
            if (self->ringAxis == 0) {
                rot.y += step;
                rot.y = Adjust_theta(rot.y);
            } else if (self->ringAxis == 1) {
                rot.z += step;
                rot.z = Adjust_theta(rot.z);
            } else if (self->ringAxis == 2) {
                rot.x += step;
                rot.x = Adjust_theta(rot.x);
            }
            esp = PullEsp(self->rec->espNo);
            if (esp != 0) {
                float size = self->param.size;

                self->param.size = size * self->sizeRate;
                /* The table holds a delta and a function; this is the emitter plus that delta.
                 * (char *): the delta is a byte offset added to the emitter. */
                ((espEmitVt *)self->base.vt)->add(
                    (char *)self + ((espEmitVt *)self->base.vt)->addDelta, esp);
                self->param.size = size;
                /* (char *): the delta is a byte offset added to the particle. */
                if (((espEmitVt *)esp->base.vt)->emit(
                        (char *)esp + ((espEmitVt *)esp->base.vt)->emitDelta,
                        &self->param.color) == 0)
                    UpdateObjByIndexedOp_2FBE50(esp);
                {
                    /* Retail loads rec, then unk103, then lock (0x3047A0-0x3047AC). Our guess. */
                    signed char lock = self->rec->lock;

                    if (esp->unk103 == 0 || lock == -1)
                        /* (char *): the delta is a byte offset added to the particle. */
                        ((espEmitVt *)esp->base.vt)->upd3(
                            (char *)esp + ((espEmitVt *)esp->base.vt)->upd3Delta);
                    else
                        func_002FCD60(esp);
                }
            }
        }
        func_002B6350(&self->base, base);
    }
}
