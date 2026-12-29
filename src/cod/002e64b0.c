/* sn-2.95.3-136 matched TU. */
#include "godhand/cModel.h"
#include "godhand/cNode.h"
#include "godhand/espSpawn.h"
#include "godhand/cObjSimple.h"
#include "godhand/cOmBase.h"
#include "godhand/espSys.h"
#include "godhand/vecInline.h"
#include "godhand/vu0.h"
#include "godhand/cVecType.h"
#include "godhand/cObjGround.h"
#include "godhand/cModelMesh.h"

#define GROUND_EST_MAGIC  0x545345      /* "EST": first word of a valid effect data block */
#define GROUND_NONE       (-1)          /* cObjGround.gndKind/wallKind: no effect */

/* The emitter's spawn request; only the scale at 0x40 is read here (0x2E64C4). */
typedef struct espSpawnReq {
    char unk00[0x40];
    float scale;                        /* 0x40 */
} espSpawnReq;

/* Declared here: cNode.h has no prototype and main's units declare it with their own types. */
extern void *StoreVecFromFieldB0_2B6160(void *dst, void *self);

/* Set up the ground effect object from its parameter block: copy the settings, check the
 * ground and wall effect numbers against the EST data, run func_002E63C0, and place the motion
 * node at the object with its colour. Returns 0 when groundMode is 3 or more, wallMode 4 or
 * more, disabled is set, an EST block is missing or bad, a kind is GROUND_NONE with its c5 or c6
 * byte 0, func_002E63C0 returns 0, or mot is 0; else 1. req is the request at the emitter's
 * 0x1A0, as func_003041B8 passes it (0x304778). */
__attribute__((section(".text.func_002E64B0")))
int func_002E64B0(cObjGround *self, espSpawnReq *req)
{
    int *est;
    cObjSimple *mot;
    cVec v;
    cVec rot;

    self->f2E8 = req->scale;
    self->modelNo = self->param->modelNo;
    self->groundMode = self->param->groundMode;
    self->wallMode = self->param->wallMode;
    self->disabled = self->param->disabled;
    if (self->groundMode >= 3) {
        return 0;
    }
    if (self->wallMode >= 4) {
        return 0;
    }
    if (self->disabled) {
        return 0;
    }
    cVec_set4(&self->ofs, self->param->ofsX, self->param->ofsY, 0.0f, 1.0f);
    VU0_VSCALE_XYZ_MEM(&self->ofs, 0, 0.1f);
    self->gndKind = self->param->gndKind;
    self->gndNo = self->param->gndNo;
    self->wallKind = self->param->wallKind;
    self->wallNo = self->param->wallNo;
    self->fadeInit = self->param->fadeInit;
    self->c5 = self->param->c5;
    self->c6 = self->param->c6;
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
    if (self->alpha <= 0 && self->param->keepAlpha == 0) {
        self->alpha = 0xFF;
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
