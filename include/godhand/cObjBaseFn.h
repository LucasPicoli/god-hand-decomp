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

/* SetSeqEffect__8cObjBase. */
void cObjBase_SetSeqEffect(cObjBase *self);
/* Move the object by its null part's speed turned by its matrix (Add_nullspeed__FP8cObjBase). */
void Add_nullspeed(cObjBase *self);

/* dst = the world position of node self, its matrix brought up to date first; returns dst
 * (0014b6f8.c). */
void *StoreVecFromFieldB0_2B6160(void *dst, void *self);

#endif /* GODHAND_COBJBASEFN_H */
