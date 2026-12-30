/* sn-2.95.3-136 matched TU. */
#include "godhand/menuCtl.h"

/* Return 1 when every channel level in the chosen array (panR if useB)
   equals the level of the selected channel, else 0. */
__attribute__((section(".text.MixChannel_isUniform")))
int MixChannel_isUniform(void *owner, MenuPage *mix, unsigned char useB) {
    short *level;
    int i;

    level = mix->panL;
    if (useB) {
        level = mix->panR;
    }
    for (i = 0; i < mix->aix.track; i++) {
        if (i != mix->slot - 1) {
            if (level[i + 1] != level[mix->slot]) {
                return 0;
            }
        }
    }
    return 1;
}
