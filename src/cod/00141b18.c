/* sn-2.95.3-136 matched TU. */

#include "godhand/cIDScreen4.h"
#include "godhand/cCoreSave.h"
#include "godhand/cIDBase.h"

/* Set up the bar: build the four displays, collect the entry pointers of the first three,
 * restart the animation of the main one and of the last, mark four entries and store the game level. */
__attribute__((section(".text.cIDScreen4_initialize")))
void cIDScreen4_initialize(cCockPlBar *self)
{
    unsigned short i;
    cIDBaseObj *pc;

    cIDBase_initialize(&self->base, 1, 0);
    cIDBase_initialize(&self->gauge, 1, 0xC);
    cIDBase_initialize(&self->frame, 1, 1);
    cIDBase_initialize(&self->extra, 1, 0x14);
    for (i = 0; i < PLBAR_ENT_NUM; i++) {
        cIDBase_initIDWork(self, i);
        self->ent[i] = cIDBase_getIDWork(&self->base, i);
    }
    for (i = 0; i < PLBAR_GAUGE_ENT_NUM; i++) {
        cIDBase_initIDWork(&self->gauge, i);
        self->gaugeEnt[i] = cIDBase_getIDWork(&self->gauge, i);
    }
    for (i = 0; i < PLBAR_FRAME_ENT_NUM; i++) {
        cIDBase_initIDWork(&self->frame, i);
        self->frameEnt[i] = cIDBase_getIDWork(&self->frame, i);
    }
    cIDBase_restartAnim(&self->base);
    self->base.playing = 1;
    pc = &self->extra;
    cIDBase_restartAnim(pc);
    pc->playing = 1;
    self->ent[12]->flags |= IDENT_FLAG_ANIM_DONE;
    self->ent[13]->flags |= IDENT_FLAG_ANIM_DONE;
    self->ent[14]->flags |= IDENT_FLAG_ANIM_DONE;
    self->ent[15]->flags |= IDENT_FLAG_ANIM_DONE;
    self->level = cCoreSave_getGameLevel(&D_00569B70);
    self->unk26D = 1;
    self->unk26C = 0;
}
