/* ee-2.9-991111 */
#include "godhand/sceMpeg.h"
#include "godhand/globals.h"

void _copyRefImage(void *dst, void *src);
void _copyAddRefImage(void *dst, void *pred, void *residual);

/* Run motion compensation for set f: the prediction steps, then the copy or
 * add of residual and prediction into the destination. */
__attribute__((section(".text._doMC")))
void _doMC(MpegDec *s, int f)
{
    int i;

    if (s->mc[f].predict) {
        for (i = 0; i < s->mc[f].num; i++) {
            s->mc[f].predA[i](s->mc[f].argA[i]);
            s->mc[f].predB[i](s->mc[f].argB[i]);
        }
    }
    if (s->mc[f].intra && s->mc[f].skipped) {
        _sceMpegError(s, D_0045E6C8);
    }
    if (s->mc[f].intra) {
        _copyRefImage(s->mc[f].dst, s->mc[f].residual);
    } else if (s->mc[f].skipped) {
        _copyRefImage(s->mc[f].dst, s->pred);
    } else {
        _copyAddRefImage(s->mc[f].dst, s->pred, s->mc[f].residual);
    }
}
