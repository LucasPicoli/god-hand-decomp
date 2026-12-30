/* include/godhand/cOmBaseRetire.h - taking a cOmBase out of play (001b7300.c).
 * Apart from cOmBase.h: files that include that one declare this function with void * or int,
 * which a prototype there would conflict with. */
#ifndef GODHAND_COMBASERETIRE_H
#define GODHAND_COMBASERETIRE_H

#include "godhand/cOmBase.h"

/* Retire the object: unhide it, release its model and collision, drop its item and mark it gone. */
void SetField5B0Bit2ClearBit8_1B7908(cOmBase *self);

#endif
