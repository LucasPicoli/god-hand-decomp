/* sn-2.95.3-136 matched TU. */

#include "godhand/EspDataBank.h"
#include "godhand/cFxModel.h"
#include "godhand/cModelMesh.h"
#include "godhand/cNode.h"
#include "godhand/espSys.h"

extern void *StoreVecFromFieldB0_2B6160(void *dst, void *self);

extern void ForwardToAllNodes_14D700(void *self, long mask, int flag);

extern float func_0031D108(unsigned int *seed);
extern int setMotionInfo(void *self, void *motion, char *motionEnd, unsigned int start,
                         float rate, float blend, int flags);
extern int moveMotion(void *self);

#define VT_UPDATE  10                   /* vtable entry 10, byte offset 0x50 */

__attribute__((section(".text.cFxModel_setup")))
int cFxModel_setup(FxModelNode *self, cEffectParam *param)
{
    cVec a;
    cVec b;
    cObjTexMotion *tex;
    int x;
    int sel;
    int k;
    long msk;
    float f;
    float fk;
    espSpawn *rec;

    self->size = param->size;
    rec = self->rec;
    self->modelNo = rec->modelNo;
    self->motionNo = rec->u.model.motionNo;
    self->effect = rec->u.model.effect;
    if (func_002F4290(self) == 0) {
        return 0;
    }
    self->flags &= ~FXMODEL_F_BIT30;
    {
        FxModelObj *m = self->model;
        StoreVecFromFieldB0_2B6160(&a, self);
        cVec_copy3(m->pos, &a);
    }
    CopyVec16From20_B62E0(&a, &self->base);
    a.z = a.x;
    cNode_setLocalScale(&self->base, &a);
    cVec_copy3(&self->model->scale, &a);
    func_002B60D0(&b, self);
    cVec_copy3(&self->model->rot, &b);
    self->model->tint.x = self->color[0];
    self->model->tint.y = self->color[1];
    self->model->tint.z = self->color[2];
    self->model->tint.w = self->color[3];
    sel = self->alphaMode;
    switch (sel) {
    case 0:
        msk = 0x8000000044L;
        break;
    case 1:
        msk = 0x8000000048L;
        break;
    case 2:
        msk = 0x80000000A1L;
        break;
    case 3:
        msk = 0x8000000041L;
        break;
    case 4:
        msk = 0x8000000068L;
        break;
    case 5:
        msk = 0x80000000A4L;
        break;
    case 6:
        msk = 0x8000000009L;
        break;
    case 7:
        msk = 0x8000000042L;
        break;
    case 8:
        msk = 0x8000000006L;
        break;
    default:
        func_002D9F68(self, D_0044F150, self->unk102, sel);
        return 0;
    }
    ForwardToAllNodes_14D700(self->model, msk, 0);
    ForwardToAllNodes_14D700(self->model, msk, 1);
    if (self->flags & FXMODEL_F_NO_ZTEST) {
        /* (cModel *): the object's cModel base */
        cObj_setMeshValue((cModel *)self->model, 0x51011L);
    }
    x = self->flags;
    if (x & FXMODEL_F_BLEND_A) {
        if (x & FXMODEL_F_BLEND_B) {
            FxModelObj *m = self->model;
            m->drawKind = 3;
            m->id = 1;
        } else {
            FxModelObj *m = self->model;
            m->drawKind = 3;
            m->id = 2;
        }
    } else if (x & FXMODEL_F_BLEND_B) {
        FxModelObj *m = self->model;
        m->drawKind = 3;
        m->id = 5;
    }
    if (self->motionNo != 0) {
        if (func_00306CC8(D_00741DC8.res, self->modelNo, self->motionNo - 1, &tex) == 0) {
            func_002D9F68(self, D_0044F178);
        }
        self->model->tex = tex;
        self->model->texOn = 1;
    }
    f = 1.0f;
    if (self->model->tex != 0) {
        f = 1.0f / (float)self->model->tex->frames;
    }
    {
        espSpawn *src = self->rec;
        self->blendRate = src->ofsX * f;
        self->rateRate = src->ofsY * f * 0.1f;
        self->blendInit = src->unk144[0] * f;
        self->blendRateRand = src->unk144[1] * f;
        self->rateRateRand = src->unk144[2] * f * 0.1f;
        self->blendRand = src->unk144[3] * f;
    }
    f = func_0031D108(&self->seed);
    self->blend = self->blendInit + self->blendRand * f;
    self->blendRate = self->blendRate + self->blendRateRand;
    self->rateRate = self->rateRate + self->rateRateRand;
    k = 0;
    if (self->model->tex != 0) {
        k = self->model->tex->frames - 1;
    }
    fk = (float)(unsigned int)k * self->blend;
    if (1.0f < self->blend) {
        self->blend = 1.0f;
    }
    if (self->blend < 0.0f) {
        self->blend = 0.0f;
    }
    setMotionInfo(self->model, self->model->tex, 0, 0, 0.0f, fk, 0);
    moveMotion(self->model);
    self->model->texFlags |= 0x08000000;
    {
        FxModelObj *m = self->model;
        cVtEnt *vt = &m->vtable[VT_UPDATE];
        /* casts: the entry's untyped method, called on the object moved by its delta */
        ((void (*)(void *))vt->pfn)((char *)m + vt->delta);
    }
    return 1;
}
