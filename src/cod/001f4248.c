/* sn-2.95.3-136 matched TU. */
#include "godhand/ColiseumBattle.h"
#include "godhand/cCoreSave.h"
#include "godhand/cHeatSys.h"
#include "godhand/player.h"
#include "godhand/ColiseumEmSelect.h"

/* Shows the rules of the ring under the cursor on the status panel. If the ring can be picked
 * (func_001F4530), mode 2 with the life and heat gauges' sizes and starting amounts, then the reel
 * slots and the god items; if not, mode 1, only the frame. A level of -1 keeps the player's own
 * size, and the amount is then a percentage of it, at most 100; otherwise the level gives the size
 * and the amount is shown as it is (the heat too, though the battle takes it as a percentage then,
 * 0x1EFB64..0x1EFB80). A reel slot count (statLv) of -1 shows the player's own.
 * Both callers pass 1 as a second argument (0x1F37F4, 0x1F3B38); it isn't read. */
__attribute__((section(".text.func_001F4248")))
void func_001F4248(ColiseumEmSelect *self, int arg1)
{
    short vitalMax;
    short vital;
    short heatMax;
    short heat;
    short num;
    short god;

    if (func_001F4530(self, self->ring.ringNo, self->ring.stage) != 0) {
        if (self->ring.vitalLv != -1) {
            vitalMax = self->ring.vitalLv * 20 + 100;
            vital = self->ring.vitalPct;
        } else {
            float pct;

            vitalMax = cCoreSave_getVitalMax(&D_00569B70);
            pct = self->ring.vitalPct;
            if (pct > 100.0f) {
                pct = 100.0f;
            }
            vital = pct / 100.0f * vitalMax;
        }
        if (self->ring.heatLv != -1) {
            heatMax = self->ring.heatLv * HEATSYS_MAX_STEP + HEATSYS_MAX_BASE;
            heat = self->ring.heatPct;
        } else {
            float pct;

            heatMax = D_005CB000.max;
            pct = self->ring.heatPct;
            if (pct > 100.0f) {
                pct = 100.0f;
            }
            heat = pct / 100.0f * heatMax;
        }
        /* god is read in both arms, their common tail (one lbu in retail, 0x1F43B8); read once
         * after the choice, 6 words differ (of 120) */
        if (self->ring.statLv != -1) {
            num = self->ring.statLv;
            god = self->ring.godItemNum;
        } else {
            num = cCoreSave_getReelItem(&D_00569B70);
            god = self->ring.godItemNum;
        }
        /* (ColiseumEmDisp *): idBase is the display, still raw bytes in ColiseumEmSelect.h */
        func_001F5650((ColiseumEmDisp *)self->idBase, 2, vitalMax, vital, heatMax, heat, num, god);
    } else {
        /* the cast as above */
        func_001F5650((ColiseumEmDisp *)self->idBase, 1, 0, 0, 0, 0, 0, 0);
    }
}
