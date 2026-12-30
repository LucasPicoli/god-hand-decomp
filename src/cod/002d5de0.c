/* sn-2.95.3-136 matched TU. */
#include "godhand/CustomIDWork.h"
#include "godhand/bitWord.h"
#include "godhand/capVu0.h"

/* Advance the element's position, offset, colour and scale animations by one frame. */
__attribute__((section(".text.CustomIDWork_Main")))
void CustomIDWork_Main(CustomIDWork *self)
{
    if (self->obj == 0)
        return;

    if (TestBit(&self->localFlags, CIDW_ANIM_ON_BIT)) {
        float t;

        self->localCount++;
        /* (float): both are unsigned shorts, and the ratio is a float */
        t = (float)self->localCount / self->localTotal;
        if (TestBit(&self->localFlags, CIDW_ANIM_LINEAR_BIT))
            self->obj->localPos[0] =
                self->localFrom[0] + (self->localTo[0] - self->localFrom[0]) * t;
        if (TestBit(&self->localFlags, CIDW_LOCAL_LINEAR_Y_BIT))
            self->obj->localPos[1] =
                self->localFrom[1] + (self->localTo[1] - self->localFrom[1]) * t;
        if (self->localTotal <= self->localCount)
            self->localFlags = 0;
    }

    if (TestBit(&self->offsFlags, CIDW_ANIM_ON_BIT)) {
        float t;

        if (TestBit(&self->offsFlags, CIDW_ANIM_LINEAR_BIT)
            || TestBit(&self->offsFlags, CIDW_OFFS_LINEAR_Y_BIT)) {
            self->offsCount++;
            /* (float): both are unsigned shorts, and the ratio is a float */
            t = (float)self->offsCount / self->offsTotal;
            if (TestBit(&self->offsFlags, CIDW_ANIM_LINEAR_BIT))
                self->obj->offsetPos[0] =
                    self->offsFrom[0] + (self->offsTo[0] - self->offsFrom[0]) * t;
            if (TestBit(&self->offsFlags, CIDW_OFFS_LINEAR_Y_BIT))
                self->obj->offsetPos[1] =
                    self->offsFrom[1] + (self->offsTo[1] - self->offsFrom[1]) * t;
            if (self->offsTotal <= self->offsCount)
                self->offsFlags = 0;
        } else if (TestBit(&self->offsFlags, CIDW_ANIM_SINE_BIT)
                   || TestBit(&self->offsFlags, CIDW_OFFS_SINE_Y_BIT)) {
            self->offsCount += self->offsTotal;
            if (self->offsCount >= CIDW_SINE_PERIOD)
                self->offsCount -= CIDW_SINE_PERIOD;
            if (TestBit(&self->offsFlags, CIDW_ANIM_SINE_BIT))
                self->obj->offsetPos[0] =
                    capVu0Sin(self->offsCount * CIDW_DEG_TO_RAD) * self->offsAmp[0];
            if (TestBit(&self->offsFlags, CIDW_OFFS_SINE_Y_BIT))
                self->obj->offsetPos[1] =
                    capVu0Sin(self->offsCount * CIDW_DEG_TO_RAD) * self->offsAmp[1];
        }
    }

    if (TestBit(&self->colorFlags, CIDW_ANIM_ON_BIT)) {
        float t;

        if (TestBit(&self->colorFlags, CIDW_ANIM_LINEAR_BIT)) {
            self->colorCount++;
            /* (float): both are unsigned shorts, and the ratio is a float */
            t = (float)self->colorCount / self->colorTotal;
            self->obj->color.r =
                self->colorFrom.r + (self->colorTo.r - self->colorFrom.r) * t;
            self->obj->color.g =
                self->colorFrom.g + (self->colorTo.g - self->colorFrom.g) * t;
            self->obj->color.b =
                self->colorFrom.b + (self->colorTo.b - self->colorFrom.b) * t;
            self->obj->color.a =
                self->colorFrom.a + (self->colorTo.a - self->colorFrom.a) * t;
            if (self->colorTotal <= self->colorCount)
                self->colorFlags = 0;
        } else if (TestBit(&self->colorFlags, CIDW_ANIM_SINE_BIT)) {
            self->colorCount += self->colorTotal;
            if (self->colorCount >= CIDW_SINE_PERIOD)
                self->colorCount -= CIDW_SINE_PERIOD;
            self->obj->color.r = capVu0Sin(self->colorCount * CIDW_DEG_TO_RAD)
                                  * (self->colorTo.r - self->colorFrom.r) + self->colorFrom.r;
            self->obj->color.g = capVu0Sin(self->colorCount * CIDW_DEG_TO_RAD)
                                  * (self->colorTo.g - self->colorFrom.g) + self->colorFrom.g;
            self->obj->color.b = capVu0Sin(self->colorCount * CIDW_DEG_TO_RAD)
                                  * (self->colorTo.b - self->colorFrom.b) + self->colorFrom.b;
            self->obj->color.a = capVu0Sin(self->colorCount * CIDW_DEG_TO_RAD)
                                  * (self->colorTo.a - self->colorFrom.a) + self->colorFrom.a;
        }
    }

    if (TestBit(&self->scaleFlags, CIDW_ANIM_ON_BIT)) {
        float t;

        if (TestBit(&self->scaleFlags, CIDW_ANIM_LINEAR_BIT)) {
            self->scaleCount++;
            /* (float): both are unsigned shorts, and the ratio is a float */
            t = (float)self->scaleCount / self->scaleTotal;
            self->obj->scale[0] = self->scaleX[0] + (self->scaleX[1] - self->scaleX[0]) * t;
            self->obj->scale[1] = self->scaleY[0] + (self->scaleY[1] - self->scaleY[0]) * t;
            if (self->scaleTotal <= self->scaleCount)
                self->scaleFlags = 0;
        } else if (TestBit(&self->scaleFlags, CIDW_ANIM_SINE_BIT)) {
            self->scaleCount += self->scaleTotal;
            if (self->scaleCount >= CIDW_SINE_PERIOD)
                self->scaleCount -= CIDW_SINE_PERIOD;
            self->obj->scale[0] = capVu0Sin(self->scaleCount * CIDW_DEG_TO_RAD)
                                  * (self->scaleX[1] - self->scaleX[0]) + self->scaleX[0];
            self->obj->scale[1] = capVu0Sin(self->scaleCount * CIDW_DEG_TO_RAD)
                                  * (self->scaleY[1] - self->scaleY[0]) + self->scaleY[0];
        }
    }
}
