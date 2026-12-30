/* sn-2.95.3-136 matched TU. */
extern "C" {
#include "godhand/TrackSet.h"
#include "godhand/cOmBase.h"
#include "godhand/ColiseumBattle.h"
#include "godhand/bitWord.h"
#include "godhand/gameWork.h"

/* The actor id. A getter is our guess: retail makes two signed tests (slti at 0x1408CC and
 * 0x1408D8); with the field compared directly they become one unsigned test (181 for 189
 * instructions). */
static __inline__ int objId(const cOmBase *obj)
{
    return obj->actorId;
}

/* Removes each tracked object that is finished: an enemy (ids 0x200 to 0x2FF) with its dead flag
 * set, any other object that is removed, and every slot while a cutscene runs. The slots after it
 * move down one, and when the last slot is reached the draw order is rebuilt with slot 0
 * first. */
__attribute__((section(".text.func_00140860")))
void func_00140860(TrackSet *self)
{
    unsigned short i;
    unsigned short j;

    for (i = 0; i < self->count; i++) {
        int gone;

        if (objId(self->obj[i]) >= 0x200 && objId(self->obj[i]) < 0x300) {
            /* ids 0x200 to 0x2FF are enemies, cEm00s */
            if (cEmBase_checkDeadFlag((cEm00 *)self->obj[i])
                || (GAMEWORK_AT(flags5E4) & SYSFLAG_EVENT_RUNNING)) {
                gone = 1;
            } else {
                continue;
            }
        } else {
            if (TestBit(&self->obj[i]->flags0, 1) == 1
                || (GAMEWORK_AT(flags5E4) & SYSFLAG_EVENT_RUNNING)) {
                gone = 1;
            } else {
                continue;
            }
        }
        /* Always true here. Retail still tests it at run time: the flag's 1 is in v0 (0x1408F0,
         * 0x14093C) and bne at 0x140944 compares it with 1, so a variable held it. What the
         * variable meant is our guess. */
        if (gone == 1) {
            cIDBase_resetAnim(&self->slot[i].base);
            self->obj[i] = 0;
            self->unk2C0[i] = 1.0f;
            self->unk2D4[i] = 1.0f;
            self->unk2E8[i] = 1.0f;
            self->unk2FC[i] = 0;
            self->unk370[i] = 0;
            self->state[i] = 0;
            for (j = i; j < self->count; j++) {
                if (j != self->count - 1) {
                    self->obj[j] = self->obj[j + 1];
                    self->unk2C0[j] = self->unk2C0[j + 1];
                    self->unk2D4[j] = self->unk2D4[j + 1];
                    self->unk2E8[j] = self->unk2E8[j + 1];
                    self->unk2FC[j] = self->unk2FC[j + 1];
                    self->unk370[j] = self->unk370[j + 1];
                    self->unk308[j] = self->unk308[j + 1];
                    self->state[j] = self->state[j + 1];
                    cVec_copy3(&self->unk270[j], &self->unk270[j + 1]);
                } else {
                    func_00140718(self, 0, 1);
                }
            }
            self->count--;
            i--;
        }
    }
}

} /* extern "C" */
