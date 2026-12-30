/* sn-2.95.3-136 matched TU. */

#include "godhand/cMessage.h"

/* Pick the mode for the window's kind, clear its step bytes, and report state 2. */
__attribute__((section(".text.ScrElem_selectModeByState")))
int ScrElem_selectModeByState(cMessageWin *self) {
    switch (self->kind) {
    case 0:
    default:
        self->unk0F = 0;
        self->mode = 3;
        self->state = 0;
        break;
    case 1:
        self->unk0F = 0;
        self->mode = 3;
        self->state = 0;
        break;
    case 2:
        self->unk0F = 0;
        self->mode = 3;
        self->state = 0;
        break;
    case 3:
        self->unk0F = 0;
        self->mode = 3;
        self->state = 0;
        break;
    case 4:
        self->unk0F = 0;
        self->mode = 4;
        self->state = 0;
        break;
    case 5:
        self->unk0F = 0;
        self->mode = 5;
        self->state = 0;
        break;
    }
    self->sub = 0;
    return 2;
}
