/* sn-2.95.3-136: func_00141CE8, player bar reset: restart the animations, show the parts for the
 * game level and the god-item count, and reset the heat gauge values. */
#include "godhand/player.h"
#include "godhand/cCoreSave.h"
#include "godhand/cIDBase.h"
#include "godhand/cIDScreen4.h"

#define IDENT_FLAG_1000   0x00001000

__attribute__((section(".text.func_00141CE8")))
void func_00141CE8(cCockPlBar *self)
{
    int i;
    int n;
    cIDBaseObj *extra = &self->extra;
    cIDBaseObj *gauge = &self->gauge;
    cIDBaseObj *frame = &self->frame;

    self->flags = 0;
    cIDBase_restartAnim(&self->base);
    self->base.playing = 1;
    cIDBase_restartAnim(extra);
    extra->playing = 1;
    self->ent[12]->flags |= IDENT_FLAG_NO_DRAW;
    self->ent[13]->flags |= IDENT_FLAG_NO_DRAW;
    self->ent[14]->flags |= IDENT_FLAG_NO_DRAW;
    self->ent[15]->flags |= IDENT_FLAG_NO_DRAW;
    cIDBase_restartAnim(gauge);
    gauge->playing = 1;
    cIDBase_restartAnim(frame);
    frame->playing = 0;
    self->levelProgress = 0.0f;
    self->level = cCoreSave_getGameLevel(&D_00569B70);
    if (self->level == 4)
        self->level = 3;
    else if (self->level == 5)
        self->level = 4;
    self->level--;
    self->ent[self->level + PLBAR_LEVEL_ENT]->flags &= ~IDENT_FLAG_NO_DRAW;
    func_002AC9B8(&self->base, self->ent[self->level + PLBAR_LEVEL_ENT], 0);
    self->frameEnt[7]->flags |= IDENT_FLAG_NO_DRAW;
    self->frameEnt[8]->flags |= IDENT_FLAG_NO_DRAW;
    self->frameEnt[9]->flags |= IDENT_FLAG_NO_DRAW;
    self->ent[12]->flags |= IDENT_FLAG_ANIM_DONE;
    self->ent[13]->flags |= IDENT_FLAG_ANIM_DONE;
    self->ent[14]->flags |= IDENT_FLAG_ANIM_DONE;
    self->ent[15]->flags |= IDENT_FLAG_ANIM_DONE;
    self->frameEnt[6]->flags |= IDENT_FLAG_1000;
    self->frameEnt[6]->sclX = 0.75f;
    self->frameEnt[6]->sclY = 0.75f;
    self->godItemNum = cCoreSave_getGodItemNum(&D_00569B70);
    n = cCoreSave_getGodItemNum(&D_00569B70);
    for (i = 0; i < PLBAR_GOD_ITEM_NUM; i++) {
        if (i < n)
            self->gaugeEnt[i]->flags &= ~IDENT_FLAG_NO_DRAW;
        else
            self->gaugeEnt[i]->flags |= IDENT_FLAG_NO_DRAW;
    }
    self->heat = cHeatSys_GetHeatRatio(&D_005CB000);
    self->heatShown = cHeatSys_GetHeatRatio(&D_005CB000);
    self->gaugeEnt[PLBAR_HEAT_MARK_ENT]->flags |= IDENT_FLAG_NO_DRAW;
    self->gaugeEnt[PLBAR_HEAT_MARK_ENT + 1]->flags |= IDENT_FLAG_NO_DRAW;
    self->gaugeEnt[PLBAR_HEAT_MARK_ENT + 2]->flags |= IDENT_FLAG_NO_DRAW;
    self->gaugeEnt[PLBAR_HEAT_MARK_ENT + 3]->flags |= IDENT_FLAG_NO_DRAW;
    self->gaugeEnt[PLBAR_HEAT_MARK_ENT + 4]->flags |= IDENT_FLAG_NO_DRAW;
    self->gaugeEnt[PLBAR_HEAT_MARK_ENT + 5]->flags |= IDENT_FLAG_NO_DRAW;
    self->ent[17]->flags |= IDENT_FLAG_NO_DRAW;
    self->ent[6]->flags |= IDENT_FLAG_NO_DRAW;
    {
        cIDBaseObj *b = &self->frame;

        func_002AC9B8(&self->base, self->ent[11], 1);
        self->ent[11]->colorBase.c[3] = 0;
        func_002AC9B8(b, self->frameEnt[2], 1);
        self->frameEnt[2]->colorBase.c[3] = 0;
        func_002AC9B8(b, self->frameEnt[10], 1);
        self->frameEnt[10]->colorBase.c[3] = 0;
        func_002AC9B8(b, self->frameEnt[11], 1);
        self->frameEnt[11]->colorBase.c[3] = 0x80;
    }
    self->unk26F = 0;
}
