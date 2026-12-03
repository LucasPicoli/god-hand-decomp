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

#endif /* GODHAND_EFFECTPOS_H */
