/* sn-2.95.3-136 matched TU. */

#include "godhand/DogRace.h"
#include "godhand/cModelFn.h"

/* Turn the scroll pair idx to a quarter turn each way, or with flag only set its two bits. */
__attribute__((section(".text.func_001EBE00")))
void func_001EBE00(DogRace *self, unsigned short idx, int flag) {
    int b1, b2, e;

    if ((unsigned int)idx < 5) {
        e = idx * 2 + 1;
        b1 = idx + 1;
        b2 = idx + 6;
        if (flag != 0) {
            ClrBit(&self->unk54, b1);
            SetBit(&self->unk54, b2);
        } else if (self->scroll[idx * 2] != 0 && self->scroll[e] != 0) {
            self->scroll[idx * 2]->rot.y = 1.5707964f;
            self->scroll[e]->rot.y = -1.5707964f;
            cModel_calcParts(self->scroll[idx * 2]);
            cModel_calcParts(self->scroll[e]);
            SetBit(&self->unk54, b1);
            ClrBit(&self->unk54, b2);
        }
    }
}
