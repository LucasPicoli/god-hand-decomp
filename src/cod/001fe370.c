/* sn-2.95.3-136 matched TU. */
#include "godhand/cDamageManage.h"

/* Releases the live give and take records of the pools that belong to owner.
 * Record pointers: writing self->give[i] and self->take[i] at each use is 50 for 46 instructions.
 * unsigned i: with int i it is 45 for 46 instructions (retail bounds the take loop with sltiu,
 * 0x1FE400). */
__attribute__((section(".text.func_001FE370")))
void func_001FE370(cDamageManage *self, struct cGameObj *owner)
{
    unsigned int i;

    for (i = 0; i < CDAMAGE_GIVE_MAX; i++) {
        cDamageGive *give = &self->give[i];

        if (give->live != 0 && give->owner == owner) {
            cDamageManage_ReleaseDamageGive(self, give);
        }
    }
    for (i = 0; i < CDAMAGE_TAKE_MAX; i++) {
        cDamageTake *take = &self->take[i];

        if (take->live != 0 && take->owner == owner) {
            ClearAndResetFields_1FE278(self, take);
        }
    }
}
