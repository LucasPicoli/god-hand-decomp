/* sn-2.95.3-136 matched TU. */
#include "godhand/cObj.h"
#include "godhand/cModel.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/objScroll.h"
#include "godhand/lineGeom.h"

/* As gfx/cModel.c defines it. No header declares it: main has 23 local declarations in
 * several shapes, so it stays local here as there. */
extern cModelNode *cModel_getMeshPtr(cModel *self, int n);

/* The copy of D_003BD890 goes through an inline, as the cVec copy does in retail; three
 * assignments in place give 223 for 224 instructions. */
static __inline__ void objScroll_copyVec3(cVec *dst, const cVec *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* The flag tests below are inline functions because retail shifts or masks each bit in its
 * own temporary. In place, the draw-mode test gives 1 word differing, the bit-4 test 223 for
 * 224 instructions, and the bit-26/25/5 test 216 for 224 (count_diff on objScroll_init).
 * unsigned long is 64-bit under SN: retail tests these bits with dsrl; int gives srl, 1 word
 * off each. */
static __inline__ unsigned long ScrollSet_hasDrawMode3(const ScrollSet *set)
{
    unsigned long b = set->u.flagByte[1];

    return b >> 7;
}

static __inline__ int ScrollSet_hasBit26(int flags)
{
    return flags & 0x4000000;
}

static __inline__ int ScrollSet_hasBit25(int flags)
{
    return flags & 0x2000000;
}

static __inline__ unsigned long ScrollSet_isHidden(unsigned long flags)
{
    return (flags >> 4) & 1;    /* CMODEL_MESH_HIDDEN */
}

static __inline__ unsigned long ScrollSet_hasBit5(unsigned long flags)
{
    return (flags >> 5) & 1;
}

/* objScroll's init: resets the state bytes, sets up both packet buffers, applies the
 * setup record's display flags, scroll speeds, life and fade, and its start rotation, copies
 * D_003BD890 to unk310, sets texFlags bits 31 and 30, and sets bit 29 of bits[0] for setup
 * flags 26, 25 or 5. */
__attribute__((section(".text.objScroll_init")))
int objScroll_init(objScroll *self)
{
    cVec rot;

    self->unk32D = 0;
    self->mode = 0;
    self->phase = 0;
    self->step = 0;
    self->stepArg = 0;
    self->unk32C = 1;
    self->unk2F0 |= 0x800;
    self->unk32E = 0xFF;
    self->unk330 = 0xFFFF;
    func_00319CC0(self, 10);
    D_007474A0.frame++;
    func_00319CC0(self, 10);
    D_007474A0.frame--;
    func_00319E00(self);
    if (self->set->u.flags & CMODEL_MESH_FAR)
        func_0031D2F8((char *)self, 0); /* defined on char * */
    if (self->set->u.flags & 0x40000) {
        self->objFlags |= CMODEL_F_HIDDEN;
        /* (cModel *): COBJ_FIELDS starts with the cModel's fields. */
        cModel_getMeshPtr((cModel *)self, 0)->dispFlags |= 0x2000;
    }
    if (self->set->u.flags & 0x80000000) {
        cModel_getMeshPtr((cModel *)self, 0)->dispFlags |= 0x4000; /* upcast, as above */
        self->drawPrio = 1;
    }
    if (self->set->u.flags & CMODEL_MESH_SPECIAL) {
        self->drawKind = 3;
        self->id = 4;
        self->drawPrio = 1;
    }
    if (ScrollSet_hasDrawMode3(self->set)) {
        self->drawKind = 3;
        self->id = 3;
        self->drawPrio = 1;
    }
    if (self->set->u.flags & CMODEL_MESH_TO_BIT23)
        cModel_getMeshPtr((cModel *)self, 0)->dispFlags |= 0x800000; /* upcast, as above */
    self->uvSpeed[0] = F16toF32(self->set->uvSpeedU);
    self->uvSpeed[1] = F16toF32(self->set->uvSpeedV);
    self->texFlags |= 0x80000000;
    self->life = self->set->life * 10.0f;
    self->fadeLen = self->life * 15 / 100;
    self->texFlags |= 0x40000000;
    self->fadeIn = F16toF32(self->set->fadeIn);
    cVec_set4(&rot, self->set->rot[0] * 0.017453292f, self->set->rot[1] * 0.017453292f,
              self->set->rot[2] * 0.017453292f, 1.0f);
    cVec_copy3(&self->startRot, &rot);
    func_0031A0B8(self, 3);
    if (rot.x != 0.0f || rot.y != 0.0f || rot.z != 0.0f)
        func_0031A088((char *)self, 3); /* defined on char * */
    /* globals.h declares D_003BD890 as float[]; it is read here as one vector. */
    objScroll_copyVec3(&self->unk310, (const cVec *)D_003BD890);
    if (ScrollSet_isHidden(self->set->u.flags))
        cModel_getMeshPtr((cModel *)self, 0)->dispFlags |= CMODEL_NODE_HIDE; /* upcast, as above */
    {
        int fl = self->set->u.flags;

        if (ScrollSet_hasBit26(fl) || ScrollSet_hasBit25(fl) || ScrollSet_hasBit5(fl))
            self->bits[0] |= 0x20000000;
    }
    return 1;
}
