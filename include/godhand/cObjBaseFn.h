/* include/godhand/cObjBaseFn.h - cObjBase methods more than one unit calls.
 *
 * cObjBase.h holds the record. Many units still declare these themselves, with their own
 * parameter types. */
#ifndef GODHAND_COBJBASEFN_H
#define GODHAND_COBJBASEFN_H

#include "godhand/cObjBase.h"

/* Move the object by its rotated, scaled null-part speed unless frozen. */
void cObjBase_addNullSpeed(cObjBase *self, float scale);
/* Turn the object by its scaled null-part rotation speed unless frozen. */
void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);

#endif /* GODHAND_COBJBASEFN_H */
