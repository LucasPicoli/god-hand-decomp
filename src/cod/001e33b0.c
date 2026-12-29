/* sn-2.95.3-136 matched TU. */
#include "godhand/Slot1.h"
#include "godhand/gameWork.h"
#include "godhand/menuKey.h"
#include "godhand/globals.h"
#include "godhand/debugPrint.h"

/* SLOT1_END_SLOW, read as retail does (lwu, dsra 4 at 0x1E3480 and 0x1E352C). long: with an int
 * return, 164 for 160 instructions; tested in place at both uses, 10 words differ. */
static inline long Slot1_isSlowMode(const Slot1 *self)
{
    long flags = self->endFlag;

    return flags >> 4 & 1;
}

/* Slot1 debug menu: up and down pick a row, left and right toggle slow mode (row 0) or step
 * through the names (row 1); any other row value only prints. Then print both rows and the
 * cursor. */
__attribute__((section(".text.func_001E33B0")))
void func_001E33B0(Slot1 *self)
{
    if (D_007474A0.rep & MENU_KEY_UP_ALL) {
        if (--self->debugRow < 0) {
            self->debugRow = 1;
        }
    } else if (D_007474A0.rep & MENU_KEY_DOWN_ALL) {
        if (++self->debugRow >= 2) {
            self->debugRow = 0;
        }
    }
    switch (self->debugRow) {
    case 0:
        if (D_007474A0.rep & MENU_KEY_LEFTRIGHT_ALL) {
            if (Slot1_isSlowMode(self) != 0) {
                /* (int): retail loads -17 (0x1E3494); without it, 162 for 160 instructions */
                self->endFlag = (int)self->endFlag & ~SLOT1_END_SLOW;
            } else {
                self->endFlag |= SLOT1_END_SLOW;
            }
        }
        break;
    case 1:
        if (D_007474A0.rep & MENU_KEY_LEFT_ALL) {
            if (--self->debugReel < 0) {
                self->debugReel = 7;
            }
        } else if (D_007474A0.rep & MENU_KEY_RIGHT_ALL) {
            if (++self->debugReel >= 8) {
                self->debugReel = 0;
            }
        }
        break;
    }
    {
        /* The debug text's glyph height (printf_2E0D60's second argument) and so the row spacing.
         * A variable, set here: retail multiplies by a loaded 16 (0x1E35F4-0x1E3600). With 0x10 in
         * the row expression, 33 words differ; with glyphH set at the top of the function, 21. */
        int glyphH = 0x10;
        Slot1DebugNames names = D_0042B840;

        printf_2E0D60(8, glyphH, 0x20, 0x20, 0, 0, D_0042B860,
                      Slot1_isSlowMode(self) != 0 ? D_0042B870 : D_0042B7F0);
        printf_2E0D60(8, glyphH, 0x20, 0x30, 0, 0, D_0042B878, names.name[self->debugReel]);
        printf_2E0D60(8, glyphH, 0x15, self->debugRow * glyphH + 0x20, 0, 0, D_0042B888);
    }
}
