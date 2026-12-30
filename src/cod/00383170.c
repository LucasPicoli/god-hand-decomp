/* sn-2.95.3-136 */
/* func_00383170: when enabled, send each list channel's value to the list object (-0x3C0 for flagged channels
 * if any is flagged); otherwise send the master value to the main object (sn-2.95.3-136) */

#include "godhand/criAix.h"
#include "godhand/menuCtl.h"

extern int func_00383280(void *a0, MenuSndInfo *l);

__attribute__((section(".text.func_00383170")))
void func_00383170(void *a0, MenuPage *c, unsigned char enable)
{
    MenuSndInfo *l;
    int i;

    if (enable) {
        l = &c->aix;
        if (func_00383280(a0, l) != 0) {
            for (i = 0; i < l->track; i++) {
                if (l->mute[i + 1])
                    AIXP_SetTrackVol(l->ply, i, -0x3C0);
                else
                    AIXP_SetTrackVol(l->ply, i, c->level[i + 1]);
            }
        } else {
            for (i = 0; i < l->track; i++)
                AIXP_SetTrackVol(l->ply, i, c->level[i + 1]);
        }
    } else {
        /* (void *): MenuInfo keeps the player handle as an int */
        ADXT_SetOutVol((void *)c->info.handle, c->level[0]);
    }
}
