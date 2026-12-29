/* sn-2.95.3-136 matched TU. */
/* 0x002F4290, 344 bytes, effects: creates an effect node's model object from the effect data and,
 * when the node asks for one, starts an effect on it. Returns 0, with a message, when the data or
 * the object is missing or the model can't be set up (the object is then released); otherwise 1. */
#include "godhand/cObjBase.h"
#include "godhand/cObj.h"
#include "godhand/cNode.h"
#include "godhand/espSys.h"
#include "godhand/EspDataBank.h"
#include "godhand/effModelObj.h"
#include "godhand/player.h"
#include "godhand/cFxModel.h"
#include "godhand/cModelSetup.h"

/* Casts: func_002D9F68 takes the message as an int (espSys.h); model is a cGameObj *, and
 * cModel_setupModel takes a cModel *, ReleaseObj and SetEffect a cObj *. */
/* Create the node's model object and start its effect; 0 on failure, else 1. */
__attribute__((section(".text.func_002F4290")))
int func_002F4290(FxModelNode *self)
{
    cEffectParam param;
    cModelScript *script;
    char *tex;

    if (func_00306C78(D_00741DC8.res, self->modelNo, &script, &tex) == 0
        || (self->model = CreateObj(EFFOBJ_MODEL_KIND, EFFOBJ_MODEL_ID)) == 0) {
        /* (int): func_002D9F68 takes the message as an int (espSys.h) */
        func_002D9F68(self, (int)D_0044F110);
        return 0;
    }
    /* (cModel *): model is a cGameObj, which starts with cModel's fields */
    if (cModel_setupModel((cModel *)self->model, script, tex, 0, 0) == 0) {
        /* (int): func_002D9F68 takes the message as an int (espSys.h) */
        func_002D9F68(self, (int)D_0044F130);
        /* (cObj *): the object's cObj base */
        ReleaseObj((cObj *)self->model);
        return 0;
    }
    if (self->effect != 0) {
        cEffectParam_init(&param);
        param.flags = self->effFlags;
        param.unk74 = self->effect;
        param.size = self->size;
        param.unk70 = 0;
        param.unk72 = 0;
        param.unk78 = 0;
        /* (cObj *): the object's cObj base */
        SetEffect(self->effKind, self->effNo, (cObj *)self->model, &param, -1,
                  EFFECT_FOLLOW_OWNER);
    }
    return 1;
}
