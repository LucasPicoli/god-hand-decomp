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

/* Shared spin settings of an effect node. */
typedef struct FxParam {
    char unk00[0x1C0];
    float spinDamp;                     /* 0x1C0 */
    float spin[3];                      /* 0x1C4 per step, in thousandths */
} FxParam;

/* The object an effect node is released from. */
typedef struct FxAnchor {
    char unk00[0x80];
    float mtx[4][4];                    /* 0x80 */
} FxAnchor;

/* An effect node that drifts away from its origin and falls. */
typedef struct cFxDrift {
    cNode base;                         /* 0x000 */
    char unkF4[0xC];
    FxParam *param;                     /* 0x100 */
    FxAnchor *holder;                   /* 0x104 object holding the node until release */
    FxAnchor *anchor;                   /* 0x108 */
    char unk10C[0x10];
    float pos[3];                       /* 0x11C */
    float rot[3];                       /* 0x128 */
    float vel[3];                       /* 0x134 */
    char unk140[0x30];
    float speed;                        /* 0x170 push away from the origin */
    float spread;                       /* 0x174 scales the position before the push, 0: none */
    float fall;                         /* 0x178 drop per step */
    char unk17C[0xE];
    short delay;                        /* 0x18A frames until release, counts down by 2 */
} cFxDrift;

/* Set a point: x, y, z and w = 1. */
static __inline__ void vecSet(cVec *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
    d->w = 1.0f;
}

/* Push the position away from the origin, drop it, and add it to the velocity. */
__attribute__((section(".text.func_003033A8")))
void func_003033A8(cFxDrift *self)
{
    cVec p;
    cVec v;

    p.x = self->pos[0];
    p.y = self->pos[1];
    p.z = self->pos[2];
    p.w = 1.0f;
    v.x = self->vel[0];
    v.y = self->vel[1];
    v.z = self->vel[2];
    v.w = 1.0f;
    if (self->spread != 0.0f) {
        sceVu0ScaleVectorXYZ(&p, &p, self->spread);
    }
    {
        cVec d;

        VU0_SQC2_VF0_MEM(&d, 0);
        sceVu0Normalize(&d, &p);
        sceVu0ScaleVectorXYZ(&d, &d, self->speed);
        capVu0AddVectorXYZ(&p, &p, &d);
    }
    p.y -= self->fall;
    VU0_VADD_XYZ_IP(&v, 0, &p);
    self->pos[0] = p.x;
    self->pos[1] = p.y;
    self->pos[2] = p.z;
    self->vel[1] = v.y;
    self->vel[0] = v.z;                 /* z into vel[0], as retail does at 0x303484 */
}

/* Count the release delay down; when it runs out, move the node into the anchor's frame and
 * detach it. */
__attribute__((section(".text.func_003034A8")))
void func_003034A8(cFxDrift *self)
{
    cVec p;
    float m[4][4];
    cVec t;
    cVec r;

    if (self->holder == 0) {
        return;
    }
    if (self->delay < 0) {
        return;
    }
    self->delay -= 2;
    if (self->delay > 0) {
        return;
    }
    p.x = self->pos[0];
    p.y = self->pos[1];
    p.z = self->pos[2];
    p.w = 1.0f;
    self->delay = 0;
    MtxCopy(m, self->anchor->mtx);
    VU0_SQC2_VF0_MEM(&t, 0);
    CopyVec3ToField30_147C40(m[0], &t);
    sceVu0ApplyMatrix(&p, m, &p);
    self->pos[0] = p.x;
    self->pos[1] = p.y;
    self->pos[2] = p.z;
    func_002B62F8(&t, (char *)self);
    VU0_SQC2_VF0_MEM(&r, 0);
    func_00147C88(&r, CallThenReturnPlusB0_002B6420_2B61B0(self), 0);
    func_002B6230((char *)self, (float *)&t);
    cNode_setTranslationFromParent(self, &r);
    func_002B5D58(self, 0);
    self->holder = 0;
}

/* Push the node's translation away from its origin, drop it, and set it from the parent's frame. */
__attribute__((section(".text.func_00304940")))
void func_00304940(cFxDrift *self)
{
    cVec p;
    cVec v;

    p.x = self->pos[0];
    p.y = self->pos[1];
    p.z = self->pos[2];
    p.w = 1.0f;
    VU0_SQC2_VF0_MEM(&v, 0);
    {
        cVec at = func_002B6310(&self->base);

        cVec_copy3(&v, &at);
    }
    if (self->spread != 0.0f) {
        sceVu0ScaleVectorXYZ(&p, &p, self->spread);
    }
    {
        cVec d;

        VU0_SQC2_VF0_MEM(&d, 0);
        sceVu0Normalize(&d, &p);
        sceVu0ScaleVectorXYZ(&d, &d, self->speed);
        capVu0AddVectorXYZ(&p, &p, &d);
    }
    p.y -= self->fall;
    VU0_VADD_XYZ_IP(&v, 0, &p);
    self->pos[0] = p.x;
    self->pos[1] = p.y;
    self->pos[2] = p.z;
    cNode_setLocalTranslation(&self->base, &v);
}

/* Count the release delay down; when it runs out, take the node out of the holder's frame into its
 * own. */
__attribute__((section(".text.func_00304A48")))
void func_00304A48(cFxDrift *self)
{
    float m[4][4];

    if (self->holder == 0) {
        return;
    }
    if (self->delay < 0) {
        return;
    }
    self->delay -= 2;
    if (self->delay > 0) {
        return;
    }
    self->delay = 0;
    MtxCopy(m, CallThenReturnPlusB0_002B6420_2B61B0(self));
    if (self->holder != 0) {
        float world[4][4];

        MtxCopy(world, self->holder->mtx);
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
    /* (char *): func_002B6230 takes the node as bytes. */
    func_002B6230((char *)self, &rot.x);
    cNode_setLocalTranslation(&self->base, &trans);

    cVec pos;

    vecSet(&pos, self->pos[0], self->pos[1], self->pos[2]);

    cVec z;

    VU0_SQC2_VF0_MEM(&z, 0);
    CopyVec3ToField30_147C40(m[0], &z);
    sceVu0ApplyMatrix(&pos, m, &pos);
    self->pos[0] = pos.x;
    self->pos[1] = pos.y;
    self->pos[2] = pos.z;
    func_002B5D58(self, 0);
    self->holder = 0;
}

}
