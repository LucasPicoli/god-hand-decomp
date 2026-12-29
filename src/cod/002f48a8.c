/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 [as=sn]: cObjBlend_stepBlendAndSync, advances the object's blend value and its rate, restarts the
 * motion node's texture motion at that blend, then syncs the node position, scale and colour (the
 * same tail as func_002E6868). */
#include "godhand/cObjSimple.h"
#include "godhand/cNode.h"
#include "godhand/cFxModel.h"
#include "godhand/cObjGround.h"

#define LINK_SCALES          2          /* link flags bit: the link's factor scales the fade */

extern void func_002FBED0(void *self);
extern void *StoreVecFromFieldB0_2B6160(void *dst, void *self);
extern int setMotionInfo(void *self, void *motion, char *motionEnd, unsigned int start,
                         float rate, float blend, int flags);
extern int moveMotion(void *self);

static inline int linkOn(FxModelNode *self)
{
    cObjLink *q = self->link;
    if (q) {
        if (q->owner->objFlags >= 0) {
            if (func_00307118(q) == 1)
                return 1;
        } else {
            self->link = 0;
        }
    }
    return 0;
}

__attribute__((section(".text.cObjBlend_stepBlendAndSync")))
void cObjBlend_stepBlendAndSync(FxModelNode *self)
{
    cVec v;
    cVec w;
    FxModelObj *o;
    cObjTexMotion *tex;
    int last;
    float scale;
    cObjLink *q;

    func_002FBED0(self);
    last = 0;
    self->blend = self->blend + self->blendRate;
    self->blendRate = self->blendRate + self->rateRate;
    if (1.0f < self->blend)
        self->blend = 1.0f;
    if (self->blend < 0.0f)
        self->blend = 0.0f;
    /* A volatile read of model: retail does not reuse this load for setMotionInfo. */
    tex = (*(FxModelObj * volatile *)&self->model)->tex;
    if (tex != 0)
        last = tex->frames - 1;
    {
        float t = (float)(unsigned int)last * self->blend;
        setMotionInfo(self->model, self->model->tex, 0, 0, 0.0f, t, 0);
    }
    moveMotion(self->model);
    o = self->model;
    StoreVecFromFieldB0_2B6160(&v, self);
    cVec_copy3(o->pos, &v);
    CopyVec16From20_B62E0(&v, &self->base);
    v.z = v.x;
    cNode_setLocalScale(&self->base, &v);
    func_002B60D0(&w, self);
    cVec_copy3(&self->model->rot, &w);
    cVec_copy3(&self->model->scale, &v);
    self->model->tint.x = self->color[0];
    self->model->tint.y = self->color[1];
    self->model->tint.z = self->color[2];
    self->model->tint.w = self->color[3];
    scale = 1.0f;
    if (self->fadeLen) {
        int a = self->fadeLen;
        scale = (float)(a - self->fadePos) / (float)a;
    }
    if (linkOn(self) == 1) {
        q = self->link;
        if ((q->flags >> 1) & 1)
            scale *= q->factor;
    }
    self->model->tint.w *= scale;
}
