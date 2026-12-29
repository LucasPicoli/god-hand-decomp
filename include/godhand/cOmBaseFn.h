/* include/godhand/cOmBaseFn.h - cOmBase functions that other files still declare
 * themselves with other types. */
#ifndef GODHAND_COMBASEFN_H
#define GODHAND_COMBASEFN_H

#include "godhand/cOmBase.h"

struct cDamageTake;

/* Take the hit in give off self's hp and run its damage effects (001b7380.c). */
int cOmBase_checkDamage(cOmBase *self, struct cDamageTake *give);

#endif /* GODHAND_COMBASEFN_H */
