/* sn-2.95.3-136 matched TU. */
/* C++: func_00304A48 reuses the stack of its first matrix for the vectors after it (0x304AB4,
 * 0x304AD4). As C, with the vectors as locals, it is 93 for 92 instructions. */
extern "C" {
#include "godhand/cNode.h"
#include "godhand/capVu0.h"
#include "godhand/vu0.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/espSys.h"
#include "godhand/vecInline.h"

/* Push the position away from the origin, drop it, and add it to the velocity. */
__attribute__((section(".text.func_003033A8")))
void func_003033A8(espEmitter *self)
{
    cVec p;
    cVec v;

    p.x = self->vel[0];
    p.y = self->vel[1];
    p.z = self->vel[2];
    p.w = 1.0f;
    v.x = self->unk134[0];
    v.y = self->unk134[1];
    v.z = self->unk134[2];
    v.w = 1.0f;
    if (self->unk174 != 0.0f) {
        sceVu0ScaleVectorXYZ(&p, &p, self->unk174);
    }
    {
        cVec d;

        VU0_SQC2_VF0_MEM(&d, 0);
        sceVu0Normalize(&d, &p);
        sceVu0ScaleVectorXYZ(&d, &d, self->unk170);
        capVu0AddVectorXYZ(&p, &p, &d);
    }
    p.y -= self->unk178;
    VU0_VADD_XYZ_IP(&v, 0, &p);
    self->vel[0] = p.x;
    self->vel[1] = p.y;
    self->vel[2] = p.z;
    self->unk134[1] = v.y;
    self->unk134[0] = v.z;              /* z into [0], as retail does at 0x303484 */
}

/* Count the release delay down; when it runs out, move the node into the anchor's frame and
 * detach it. */
__attribute__((section(".text.func_003034A8")))
void func_003034A8(espEmitter *self)
{
    cVec p;
    float m[4][4];
    cVec t;
    cVec r;

    if (self->parent == 0) {
        return;
    }
    if (self->unk18A < 0) {
        return;
    }
    self->unk18A -= 2;
    if (self->unk18A > 0) {
        return;
    }
    p.x = self->vel[0];
    p.y = self->vel[1];
    p.z = self->vel[2];
    p.w = 1.0f;
    self->unk18A = 0;
    MtxCopy(m, self->owner->mtx);
    VU0_SQC2_VF0_MEM(&t, 0);
    CopyVec3ToField30_147C40(m[0], &t);
    sceVu0ApplyMatrix(&p, m, &p);
    self->vel[0] = p.x;
    self->vel[1] = p.y;
    self->vel[2] = p.z;
    func_002B62F8(&t, &self->base);
    VU0_SQC2_VF0_MEM(&r, 0);
    func_00147C88(&r, CallThenReturnPlusB0_002B6420_2B61B0(self), 0);
    func_002B6230(&self->base, &t);
    cNode_setTranslationFromParent(self, &r);
    func_002B5D58(self, 0);
    self->parent = 0;
}

/* Push the node's translation away from its origin, drop it, and set it from the parent's frame. */
__attribute__((section(".text.func_00304940")))
void func_00304940(espEmitter *self)
{
    cVec p;
    cVec v;

    p.x = self->vel[0];
    p.y = self->vel[1];
    p.z = self->vel[2];
    p.w = 1.0f;
    VU0_SQC2_VF0_MEM(&v, 0);
    {
        cVec at = func_002B6310(&self->base);

        cVec_copy3(&v, &at);
    }
    if (self->unk174 != 0.0f) {
        sceVu0ScaleVectorXYZ(&p, &p, self->unk174);
    }
    {
        cVec d;

        VU0_SQC2_VF0_MEM(&d, 0);
        sceVu0Normalize(&d, &p);
        sceVu0ScaleVectorXYZ(&d, &d, self->unk170);
        capVu0AddVectorXYZ(&p, &p, &d);
    }
    p.y -= self->unk178;
    VU0_VADD_XYZ_IP(&v, 0, &p);
    self->vel[0] = p.x;
    self->vel[1] = p.y;
    self->vel[2] = p.z;
    cNode_setLocalTranslation(&self->base, &v);
}

/* Count the release delay down; when it runs out, take the node out of the holder's frame into its
 * own. */
__attribute__((section(".text.func_00304A48")))
void func_00304A48(espEmitter *self)
{
    float m[4][4];

    if (self->parent == 0) {
        return;
    }
    if (self->unk18A < 0) {
        return;
    }
    self->unk18A -= 2;
    if (self->unk18A > 0) {
        return;
    }
    self->unk18A = 0;
    MtxCopy(m, CallThenReturnPlusB0_002B6420_2B61B0(self));
    if (self->parent != 0) {
        float world[4][4];

        MtxCopy(world, self->parent->mtx);
        MtxMultiply(m[0], world[0], m[0]);
        func_002B6350(&self->base, m);
    }
    cVec scale;
    cVec rot;

    func_002B6080(&scale, self);
    VU0_SQC2_VF0_MEM(&rot, 0);
    func_00147C88(&rot, m, 0);

    cVec trans = StoreVecFromFieldB0_2B6160(self);
    cNode_setLocalScale(&self->base, &scale);
    func_002B6230(&self->base, &rot);
    cNode_setLocalTranslation(&self->base, &trans);

    cVec pos;

    vec4_set_point(&pos.x, self->vel[0], self->vel[1], self->vel[2]);

    cVec z;

    VU0_SQC2_VF0_MEM(&z, 0);
    CopyVec3ToField30_147C40(m[0], &z);
    sceVu0ApplyMatrix(&pos, m, &pos);
    self->vel[0] = pos.x;
    self->vel[1] = pos.y;
    self->vel[2] = pos.z;
    func_002B5D58(self, 0);
    self->parent = 0;
}

}
