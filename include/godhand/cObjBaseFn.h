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

/* The world position of node self (a cNode; each caller has its own record type around it), its
 * matrix brought up to date first (002b6160.cc). */
cVec StoreVecFromFieldB0_2B6160(void *self);

/* Attaches child 0 of obj to child 6 of the object at D_00586A7C, when both exist, and sets
 * obj's phase to 3 (00148f28.c). */
void func_002799B8(cObj *obj);

#endif /* GODHAND_COBJBASEFN_H */
