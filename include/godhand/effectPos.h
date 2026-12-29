/* include/godhand/effectPos.h - SetEffectPos (0x306838). */
#ifndef GODHAND_EFFECTPOS_H
#define GODHAND_EFFECTPOS_H

#include "godhand/cVecType.h"

struct cObj;

/* Start effect id at pos with the default parameters and the given size;
 * returns SetEffect's result. int like its twin SetEffectParts (00306900.c);
 * no retail caller reads the result, and func_00271810 is 3 words off against
 * a void prototype (0x271CD0). */
int SetEffectPos(int kind, int id, struct cObj *owner, const cVec *pos, float size, int handle);

/* Stop owner's effects with handle id: mode 0 runs Slots_runHandlerForAll, 1
 * ForEachSlotRunHandler, 2 both. Does nothing with no owner and id -1. */
void KillEffect(const void *owner, int id, int mode);

/* Run the kill handler of owner's live effects with handle id, in the 0x100 slots of
 * D_0071B940 and in the 0x400 slots of D_0061B7C0. */
void Slots_runHandlerForAll(const struct cObj *owner, int id);
void ForEachSlotRunHandler(const struct cObj *owner, int id);

#endif /* GODHAND_EFFECTPOS_H */
