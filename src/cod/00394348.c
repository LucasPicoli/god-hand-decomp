/* sn-2.95.3-136 matched TU. */

#include "godhand/regTbl.h"

__attribute__((section(".text.unpatch_sym_uses")))
int unpatch_sym_uses(RegReloc *a0, int count, int kind) {
    unsigned int i;
    for (i = (unsigned int)(count - 1); i != 0xFFFFFFFFu; i--) {
        unsigned int w;
        w = a0->info;
        if ((w >> 8) == (unsigned int)kind) {
            if (patch_394328(a0->where, w & 0xFF) == 0) {
                return 0;
            }
        }
        a0++;
    }
    return 1;
}
