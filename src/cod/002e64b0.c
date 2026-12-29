/* sn-2.95.3-136 matched TU. */
#include "godhand/espSys.h"
#include "godhand/cObjGround.h"
#include "godhand/cModel.h"
#include "godhand/cNode.h"
#include "godhand/espSpawn.h"
#include "godhand/cObjSimple.h"
#include "godhand/cOmBase.h"
#include "godhand/espSys.h"
#include "godhand/vecInline.h"
#include "godhand/vu0.h"
#include "godhand/cVecType.h"
#include "godhand/cModelMesh.h"
#include "godhand/cObjBaseFn.h"

#define GROUND_EST_MAGIC  0x545345      /* "EST": first word of a valid effect data block */
#define GROUND_NONE       (-1)          /* cObjGround.gndKind/wallKind: no effect */

/* Declared here: cNode.h has no prototype and main's units declare it with their own types. */

/* Set up the ground effect object from its parameter block: copy the settings, check the
 * ground and wall effect numbers against the EST data, run func_002E63C0, and place the motion
 * node at the object with its colour. Returns 0 when groundMode is 3 or more, wallMode 4 or
 * more, disabled is set, an EST block is missing or bad, a kind is GROUND_NONE with its c5 or c6
 * byte 0, func_002E63C0 returns 0, or mot is 0; else 1. req is the request at the emitter's
 * 0x1A0, as func_003041B8 passes it (0x304778). */
__attribute__((section(".text.func_002E64B0")))
int func_002E64B0(cObjGround *self, cEffectParam *param)
{
    int *est;
    cObjSimple *mot;
    cVec v;
    cVec rot;

    self->f2E8 = param->size;
    self->modelNo = self->data->modelNo;
    self->groundMode = self->data->ground.groundMode;
    self->wallMode = self->data->ground.wallMode;
    self->disabled = self->data->ground.disabled;
    if (self->groundMode >= 3) {
        return 0;
    }
    if (self->wallMode >= 4) {
        return 0;
    }
    if (self->disabled) {
        return 0;
    }
    cVec_set4(&self->ofs, self->data->ofsX, self->data->ofsY, 0.0f, 1.0f);
    VU0_VSCALE_XYZ_MEM(&self->ofs, 0, 0.1f);
    self->gndKind = self->data->ground.gndKind;
    self->gndNo = self->data->ground.gndNo;
    self->wallKind = self->data->ground.wallKind;
    self->wallNo = self->data->ground.wallNo;
    self->fadeInit = self->data->ground.fadeInit;
    self->c5 = self->data->ground.c5;
    self->c6 = self->data->ground.c6;
    if (self->gndKind != GROUND_NONE) {
        est = func_00306030(D_007419A0, self->gndKind, self->gndNo + 1);
        if (est == 0) {
            /* (int): func_002D9F68 takes the message as an int (espSys.h) */
            func_002D9F68(self, (int)D_0044E438, self->gndKind, self->gndNo);
            return 0;
        }
        if (*est != GROUND_EST_MAGIC) {
            /* (int): func_002D9F68 takes the message as an int (espSys.h) */
            func_002D9F68(self, (int)D_0044E460, self->gndKind, self->gndNo);
            return 0;
        }
    } else if (self->c5 == 0) {
        /* (int): func_002D9F68 takes the message as an int (espSys.h) */
        func_002D9F68(self, (int)D_0044E498, self->c5);
        return 0;
    }
    if (self->wallKind != GROUND_NONE) {
        est = func_00306030(D_007419A0, self->wallKind, self->wallNo + 1);
        if (est == 0) {
            /* (int): func_002D9F68 takes the message as an int (espSys.h) */
            func_002D9F68(self, (int)D_0044E4B8, self->wallKind, self->wallNo);
            return 0;
        }
        if (*est != GROUND_EST_MAGIC) {
            /* (int): func_002D9F68 takes the message as an int (espSys.h) */
            func_002D9F68(self, (int)D_0044E4E0, self->wallKind, self->wallNo);
            return 0;
        }
    } else if (self->c6 == 0) {
        /* (int): func_002D9F68 takes the message as an int (espSys.h) */
        func_002D9F68(self, (int)D_0044E518, self->c6);
        return 0;
    }
    if (self->life <= 0 && self->data->unk293 == 0) {
        self->life = 0xFF;
        self->ground |= GROUND_FADE;
    }
    if (self->fadeInit) {
        self->ground |= GROUND_FADE;
    }
    /* (char *): func_002E63C0 takes the object as bytes */
    if (func_002E63C0((char *)self) == 0) {
        return 0;
    }
    mot = self->mot;
    if (mot == 0) {
        return 0;
    }
    self->flags &= ~0x40000000;
    StoreVecFromFieldB0_2B6160(&v, self);
    vec3_copy(&mot->pos->x, &v.x);
    CopyVec16From20_B62E0(&v, &self->base);
    v.z = v.x;
    cNode_setLocalScale(&self->base, &v);
    vec3_copy(&self->mot->scale.x, &v.x);
    func_002B60D0(&rot, &self->base);
    vec3_copy(&self->mot->rot.x, &rot.x);
    self->mot->tint.x = self->color[0];
    self->mot->tint.y = self->color[1];
    self->mot->tint.z = self->color[2];
    self->mot->tint.w = self->color[3];
    if (self->flags & 0x80000) {
        /* cObj_setMeshValue takes long: with an int parameter, 237 for 238 instructions */
        cObj_setMeshValue((cModel *)self->mot, 0x51011L);
    }
    self->mot->texFlags |= 0x8000000;
    CVCALL_FN(self->mot, 10, void (*)(void *))(CVCALL_THIS(self->mot, 10));
    return 1;
}
