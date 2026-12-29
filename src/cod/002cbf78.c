#include "godhand/cSnd.h"

__attribute__((section(".text.func_002CBF78")))
cSndSeVoice *func_002CBF78(cSnd *self, cSndSeVoice *skip, short a, short b, int mode, int maxPri)
{
    cSndSeVoice *best = 0;
    cSndSeVoice *n;
    int live;                   /* retail takes the bit, then compares it with 1 (0x2CBFEC) */

    for (n = self->voiceHead; n != 0; n = n->next) {
        if (n->key0 == a && n->key1 == b && n != skip) {
            switch (mode) {
            case 0:
                live = n->flags & 1;
                if (live != 1) {
                    return n;
                }
                break;
            case 1:
                if ((n->flags & 1) != 0) {
                    return n;
                }
                break;
            case 2:
                if (n->pri <= maxPri) {
                    if (best == 0 || n->pri < best->pri) {
                        best = n;
                    }
                }
                break;
            }
        }
    }
    return best;
}
