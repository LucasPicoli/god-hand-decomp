/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): rot and scale are block locals that share
 * one stack slot, as retail's do. As plain C with a scale local of its own:
 * 128 words against retail's 129. */

#include "godhand/cOmBase.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/vu0.h"

typedef struct cOm24Param {
    char unk00[0x2C];
    unsigned char type;                 /* 0x2C */
} cOm24Param;

typedef struct cOm24 {
    cOmBase base;                       /* 0x000 */
    cOm24Param *setParam;           /* 0x5E0 */
    char unk5E4[0x600 - 0x5E4];
    cDamageTake *take;                  /* 0x600 */
} cOm24;

extern int func_001BFB28(int a0);

/* cOm24's setup: a take box of the default size (2.0, 1.2, 0.2), 1 hit
 * point, and a scale that takes the model to the size its set data's type
 * picks (type 1 or 2; any other type, or no set data, keeps the default),
 * then func_001BFB28. Returns 1. */
__attribute__((section(".text.func_00198D40")))
int func_00198D40(cOm24 *self)
{
    cVec targetSize;
    cVec origSize;
    cVec hitSize;
    cVec pos;

    func_001B6FB8(&self->base);

    cVec_set4(&targetSize, 2.0f, 1.2f, 0.2f, 1.0f);
    VU0_LQC2_SQC2_MEM(4, &origSize, &targetSize);

    if (self->setParam != 0) {
        switch (self->setParam->type) {
        case 0:             /* retail's own case (slti/bnez at 0x198DBC): 8 words off without */
            break;
        case 1:
            targetSize.x = 1.0f;
            targetSize.y = 1.4f;
            targetSize.z = 0.2f;
            break;
        case 2:
            targetSize.x = 0.9f;
            targetSize.y = 0.9f;
            targetSize.z = 0.2f;
            break;
        }
    }

    cVec_set4(&hitSize, origSize.x, origSize.y, origSize.z, 1.0f);
    cVec_set4(&pos, 0.0f, hitSize.y * -0.5f, 0.0f, 1.0f);

    self->take = cDamageManage_CreateDamageTake(&D_00574380, (struct cGameObj *)self, 2);
    if (self->take != 0) {
        cVec rot;

        cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
        func_001FD9D8((cDamageUnit *)self->take, (const struct cMatrix *)self->base.mtx, &pos, &rot, &hitSize);
    }

    self->base.hpMax = 1;
    self->base.hp = 1;

    {
        cVec scale;

        VU0_SQC2_VF0_MEM(&scale, 0);
        scale.x = targetSize.x / origSize.x;
        scale.y = targetSize.y / origSize.y;
        scale.z = targetSize.z / origSize.z;
        scale.w = 1.0f;
        cVec_copy3(&self->base.scale, &scale);
    }

    func_001BFB28((int)self);
    return 1;
}

}
