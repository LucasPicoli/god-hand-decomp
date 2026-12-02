/* sn-2.95.3-136 */
#include "godhand/cObjBase.h"
#include "godhand/effectPos.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"

/* Start an effect at pos with the default parameters and the given size;
 * returns SetEffect's result. */
__attribute__((section(".text.SetEffectPos")))
int SetEffectPos(int kind, int id, cObj *owner, const cVec *pos, float size, int handle)
{
    cEffectParam param;

    cEffectParam_init(&param);
    param.unk70 = 0;
    param.unk72 = 0;
    param.unk74 = 0;
    param.unk78 = 0;
    cVec_copy3(&param.unk20, pos);
    param.size = size;
    return SetEffect(kind, id, owner, &param, handle, EFFECT_FOLLOW_OWNER);
}
