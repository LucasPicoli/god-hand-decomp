/* include/godhand/cGameObjFn.h - cGameObj functions more than one unit calls.
 *
 * cGameObj.h holds the record. Many units still declare these themselves, with their own
 * parameter types. */
#ifndef GODHAND_CGAMEOBJFN_H
#define GODHAND_CGAMEOBJFN_H

#include "godhand/cGameObj.h"

/* Start effect id of kind on self with the default parameters, and record handle and killMode in
 * self as its effect number and kill mode; with an owner the effect sits on that instead. */
void InitRenderStruct_2A8608(cGameObj *self, int kind, int id, int handle, int killMode,
                             void *owner);
void func_00129718(void *player, void *self, int kind);

#endif /* GODHAND_CGAMEOBJFN_H */
