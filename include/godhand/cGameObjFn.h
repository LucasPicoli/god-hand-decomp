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

/* Look for a way from self to goal. The third argument isn't read (0x2A74E4 overwrites it). */
void func_002A74E0(cGameObj *self, const cVec *goal, int unused);
/* Put the next point of self's way in out; returns a flag. */
unsigned char func_002A7CA0(cGameObj *self, cVec *out);

/* Nonzero when something blocks the line from self's eye to dist ahead of it. */
int func_00275888(cGameObj *self, float dist);

#endif /* GODHAND_CGAMEOBJFN_H */
