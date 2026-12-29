/* cygnus-2.96 matched TU. */
/* CRI mwsfd: copy the SFD plane description into the player's layout, the third plane pointer
 * first. */
#include "godhand/mwPly.h"

__attribute__((section(".text.mwl_convYccPlaneFromSFD")))
void mwl_convYccPlaneFromSFD(SfdYccPlane *s, YccPlane *d)
{
    d->ptr[0] = s->f8;
    d->ptr[1] = s->f0;
    d->ptr[2] = s->f4;
    d->pitch[0] = s->fE;
    d->pitch[1] = s->fC;
    d->pitch[2] = s->fC;
}
