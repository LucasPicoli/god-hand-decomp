/* sn-2.95.3-136 matched TU. */
#include "godhand/cCockPrintData.h"
#include "godhand/cCoreSave.h"
#include "godhand/cOmBase.h"
#include "godhand/cScenario.h"

/* The four work entries. */
#define COCKPRINT_COUNTER     0         /* its number steps toward gold */
#define COCKPRINT_POPUP       1
#define COCKPRINT_LABEL       2
#define COCKPRINT_LABEL2      3
#define COCKPRINT_MODE_MASK   3
#define COCKPRINT_MODE_LABEL  1         /* show the label */

/* Per-frame update of the gold counter: steps the counter's number toward self->gold (last
 * frame's saved gold less the pending popups), starts a popup for each new pickup, and fades the
 * popups. The label is hidden each frame and shown in mode 1 outside the extra game; then the
 * mode bits are cleared. */
__attribute__((section(".text.func_00143670")))
void func_00143670(cCockPrintData *self)
{
    unsigned short i;
    unsigned short n;
    unsigned short j;

    self->work[COCKPRINT_LABEL]->flags |= IDENT_FLAG_NO_DRAW;
    if (self->work[COCKPRINT_COUNTER]->number + 1000 < self->gold) {
        self->work[COCKPRINT_COUNTER]->number += 1000;
    } else if (self->work[COCKPRINT_COUNTER]->number + 100 < self->gold) {
        self->work[COCKPRINT_COUNTER]->number += 100;
    } else if (self->work[COCKPRINT_COUNTER]->number + 10 < self->gold) {
        self->work[COCKPRINT_COUNTER]->number += 10;
    } else {
        self->work[COCKPRINT_COUNTER]->number += 1;
    }
    if (self->work[COCKPRINT_COUNTER]->number > self->gold) {
        self->work[COCKPRINT_COUNTER]->number = self->gold;
    }
    if (cCoreSave_getGold(&D_00569B70) != self->gold && cCoreSave_getAddGoldNum(&D_00569B70) != 0) {
        func_002AC9B8(&self->base, self->work[COCKPRINT_POPUP], 0);
        n = 0;
        self->work[COCKPRINT_POPUP]->flags &= ~IDENT_FLAG_NO_DRAW;
        for (i = 0; i < COCKPRINT_SLOT_NUM && n < cCoreSave_getAddGoldNum(&D_00569B70); i++) {
            if (self->on[i] == 0) {
                self->on[i] = 1;
                self->posYOfs[i] = (i + 1) * 20;
                self->alpha[i] = 0x80;
                self->number[i] = cCoreSave_getAddGold(&D_00569B70, n);
                self->timer[i] = 20;
                n++;
            }
        }
    }
    self->gold = cCoreSave_getGold(&D_00569B70);
    for (j = 0; j < COCKPRINT_SLOT_NUM; j++) {
        if (self->on[j] == 1) {
            if (--self->timer[j] > 0) {
                self->gold -= self->number[j];
            } else {
                self->posYOfs[j] *= 0.5f;
                if (self->posYOfs[j] < 0.1f) {
                    self->on[j] = 0;
                }
                self->alpha[j] = self->alpha[j] * 0.8f;
            }
        }
    }
    cCoreSave_initAddGold(&D_00569B70);
    if ((self->modeQ & COCKPRINT_MODE_MASK) == COCKPRINT_MODE_LABEL &&
        D_003C2F84->extraGame == 0) {
        self->work[COCKPRINT_LABEL]->flags &= ~IDENT_FLAG_NO_DRAW;
        self->work[COCKPRINT_LABEL]->msg = 0x3010;
        self->work[COCKPRINT_LABEL2]->msg = 0x3010;
    }
    self->mode &= ~COCKPRINT_MODE_MASK;
    cIDBase_move(&self->base);
}
