/* sn-2.95.3-136 matched TU. */
#include "godhand/ColiseumBattle.h"
#include "godhand/cDamageGive.h"
#include "godhand/cSnd.h"
#include "godhand/effectPos.h"
#include "godhand/globals.h"
#include "godhand/vu0.h"

/* While giveNext is below 6, takes give[giveNext]. When it is set, plays effect 0x57 of group 0
 * and sounds 0xD2 and 0xD3 at pos, moves the give's volumes by pos, sets dir as its hit vector
 * and flashes it. Either way giveNext goes up. */
__attribute__((section(".text.func_001EFED0")))
void func_001EFED0(ColiseumBattle *self, cVec *pos, cVec *dir)
{
    if (self->giveNext < 6) {
        if (self->give[self->giveNext] != 0) {
            cVec at;

            SetEffectPos(0, 0x57, 0, pos, 1.0f, -1);
            VU0_LQC2_SQC2_MEM(4, &at, pos); /* with CVEC_COPY, 11 words differ (of 74) */
            cSnd_SeCall(&D_005FEE00, 2, 0xD2, &at.x, 0, 0);
            cSnd_SeCall(&D_005FEE00, 2, 0xD3, &at.x, 0, 0);
            /* (cDamageUnit *): a give starts with the unit's fields. */
            cDamageUnit_SetDamageCollOffset((cDamageUnit *)self->give[self->giveNext], pos);
            cDamageGive_SetDmgGiveHitVec(self->give[self->giveNext], dir);
            /* (char *): the definition takes the unit so. */
            cDamageUnit_SetDamageCollFlashActive((char *)self->give[self->giveNext], 1, 1);
        }
        self->giveNext++;
    }
}
