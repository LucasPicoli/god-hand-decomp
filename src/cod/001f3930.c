/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cSnd.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/ColiseumEmSelect.h"

/* sn-2.95.3-136 matched TU. */

extern void ColiseumUi_StartFade(void *a0, int a1);
extern void func_001F44E0(void *a0);
extern void func_001F4068(void *a0, unsigned short a1, void *a2, int a3);

extern void MarkObj_setPulse(void *a0, int a1);

__attribute__((section(".text.func_001F3930")))
void func_001F3930(ColiseumEmSelect *self)
{
    switch (self->step) {
    case 0:
        ColiseumUi_StartFade(self, 0);
        self->step = self->step + 1;
        break;
    case 1:
        if ((D_0074748C >> 2) & 1) {
            func_001F44E0(self);
            self->step = self->step + 1;
        }
        break;
    case 2: {
        GameWork *g = &D_007474A0;
        long pad = g->rep;

        if (pad & 0x3300003000000L) {
            int i;

            if (pad & 0x1100001000000L) {
                self->cursor--;
                if (self->cursor < 0)
                    self->cursor = self->num - 1;
                if (self->cursor != self->num - 1) {
                    self->slot--;
                    if (self->slot < 0) {
                        self->top = self->cursor;
                        self->slot = 0;
                    }
                } else {
                    self->slot = 6;
                    self->top = self->num - 7;
                }
            } else if (pad & 0x2200002000000L) {
                self->cursor++;
                if (self->cursor >= self->num)
                    self->cursor = 0;
                if (self->cursor != 0) {
                    self->slot++;
                    if (self->slot >= 7) {
                        self->slot = 6;
                        self->top = self->cursor - 6;
                    }
                } else {
                    self->slot = 0;
                    self->top = 0;
                }
            }
            for (i = 0; i < 7; i++)
                func_001F4068(self, i, &D_003BE8B0[self->top + i], 1);
            self->ring = D_003BE8B0[self->cursor];
            func_001F4248(self, 1);
            /* (ColiseumEmDisp *): the display is the object at idBase */
            CustomIDWork_placeByIndex((ColiseumEmDisp *)self->idBase, self->slot, 1);
            func_001F55C0(self->idBase, self->num, 7, self->top);
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, 0x15F, -1, -1, 0, 0);
        } else if (g->trg & 0x20000000) {
            ColiseumUi_StartFade(self, 1);
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, 0x161, -1, -1, 0, 0);
            self->step = self->step + 1;
        } else if (g->trg & 0x10000000) {
            if (func_001F4530(self, self->ring.ringNo, self->ring.stage) != 0) {
                cCoreSave_setBonus(&D_00569B70, self->cursor);
                D_00586AA4 = self->ring.unk06;
                MarkObj_setPulse(self->idBase, 0);
                ColiseumUi_StartFade(self, 1);
                cSnd_SeCall_2CB8A0(&D_005FEE00, 0, 0x15E, -1, -1, 0, 0);
                self->step = self->step + 2;
            }
        }
        break;
    }
    case 3:
        if ((D_0074748C >> 2) & 1) {
            self->step = 0;
            self->vtIndex = 1;
            self->unk0C = 0;
        }
        break;
    case 4:
        if ((D_0074748C >> 2) & 1) {
            self->step = 0;
            self->vtIndex = 2;
            self->unk0C = 0;
        }
        break;
    }
    /* (ColiseumEmDisp *): idBase is the display, kept as bytes */
    func_001F4700((ColiseumEmDisp *)self->idBase);
    func_001F4758(self->idBase);
}
