/* sn-2.95.3-136 matched TU. */
#include "godhand/bitWord.h"
#include "godhand/cCockLastBossBar.h"
#include "godhand/cGameObj.h"
#include "godhand/gameWork.h"

/* Split a level from 0 to 2 between the two bars; the helper is our guess. */
static __inline__ void cCockLastBossBar_split(float v, float *low, float *high)
{
    if (1.0f < v) {
        *high = v - 1.0f;
        *low = 1.0f;
    } else {
        *high = 0.0f;
        *low = v;
    }
}

/* Follow the boss's hp: the bars take the new level at once, the marker behind them holds for a
 * while and then eases down to it, fading as it closes in. Nothing while the data isn't loaded,
 * there is no boss, a game flag stops the displays or the boss has no hpMax. */
__attribute__((section(".text.func_0013E970")))
void func_0013E970(cCockLastBossBar *self)
{
    float level, lower, upper, drainLower, drainUpper;

    if (self->data == 0 || self->boss == 0) {
        return;
    }
    if (TestBitOf(GAMEWORK_AT(flags), GAMEWORK_HIDE_UI_BIT)) {
        return;
    }
    if ((GAMEWORK_AT(unk58C) & GAMEWORK_58C_BIT31) || self->boss->hpMax == 0) {
        return;
    }
    if (GAMEWORK_AT(flags5E4) & SYSFLAG_SOFT_EVENT4) {
        return;
    }
    if (!(self->flags & COCKLASTBOSSBAR_F_INIT)) {
        self->drain = 1.0f;
        self->last = 1.0f;
        self->ent[0]->sclY = 1.0f;
        self->ent[2]->sclY = self->drain;
        self->ent[1]->sclY = self->drain;
        self->ent[3]->sclY = self->drain;
        self->flags |= COCKLASTBOSSBAR_F_INIT;
    }
    /* (float): both are shorts, and the ratio is a float */
    level = (float)self->boss->hp / self->boss->hpMax * 2.0f;
    if (self->last != level) {
        self->hold = COCKLASTBOSSBAR_HOLD;
    }
    self->level = level;
    if (self->hold == 0) {
        self->drainPrev = self->drain;
        self->drain = self->drain - (self->drain - level) * 0.07f;
    } else {
        self->hold--;
    }
    self->drainAlpha = (self->drain - level) / (self->drainFrom - level) * 128.0f;
    self->last = level;
    cCockLastBossBar_split(self->level, &lower, &upper);
    cCockLastBossBar_split(self->drainPrev, &drainLower, &drainUpper);
    self->ent[0]->sclY = upper;
    self->ent[2]->sclY = lower;
    self->ent[1]->sclY = drainUpper;
    self->ent[3]->sclY = drainLower;
    self->ent[1]->colorBase.c[3] = self->drainAlpha;
    self->ent[3]->colorBase.c[3] = self->drainAlpha;
    if (self->hold == COCKLASTBOSSBAR_HOLD - 1) {
        self->drainFrom = self->drain;
    }
    cIDBase_move(&self->base);
}
