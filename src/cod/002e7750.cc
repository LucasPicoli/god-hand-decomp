/* sn-2.95.3-136 matched TU. */
/* C++: func_002B6310 returns a cVec by value. */
extern "C" {
#include "godhand/vu0.h"
#include "godhand/cOmBase.h"
#include "godhand/espLight.h"
#include "godhand/lineGeom.h"

/* Returns the node's local translation by value: retail stores it straight to the address in $a0
 * (0x2B631C). pos names the return value (a g++ extension); with a local that is returned it is
 * 16 instructions for 6. */
__attribute__((section(".text.func_002B6310")))
cVec func_002B6310(cNode *self) return pos;
{
    VU0_LQC2_SQC2_MEM(4, &pos, &self->trans);
}

/* Sets a light effect up from its spawn record: checks that it has something to do, an id and an
 * owner where it needs one, fills in a light record and adds it to the world light. Returns 0 when
 * a check fails or the owner has no first part. */
__attribute__((section(".text.func_002E7750")))
int func_002E7750(EspLight *self)
{
    cWorldLightRec rec;
    espSpawn *d;
    cOmBase *owner;

    VU0_SQC2_VF0_MEM(rec.v10, 0);
    VU0_SQC2_VF0_MEM(rec.v20, 0);
    VU0_SQC2_VF0_MEM(rec.v30, 0);
    d = self->anim.data;
    self->state = d->u.light.state;
    self->lightId = d->u.light.id;
    self->recOwner[0] = d->u.light.owner[0];
    self->recOwner[1] = d->u.light.owner[1];
    self->unk2B8 = d->ofsX;
    self->unk2D0 = d->ofsY;
    self->unk2D4 = d->unk144[0];
    self->unk2D8 = d->unk154;
    self->unk2DC = d->unk158;
    self->unk2C4 = d->u.light.unk18C;
    self->unk2C5 = d->u.light.unk18D;
    self->unk2C6 = d->u.light.unk18E;
    self->unk2C7 = d->u.light.unk18F;
    self->unk2C8 = d->u.light.unk190;
    self->unk2C9 = d->u.light.unk191;
    self->follow = d->u.light.follow;
    self->renew = d->u.light.renew;
    self->level = d->u.light.level - 1;
    self->turnY = d->u.light.turnY;
    self->unk2CB = d->u.light.unk197;
    if (!self->unk2C4 && !self->unk2C5 && !self->unk2C6 && !self->unk2C7
        && !self->follow && !self->renew) {
        func_002D9F68(self, D_0044E5D0);
        return 0;
    }
    if (self->anim.data->u.light.newId != 0)
        self->lightId = func_002D93E8(&D_00604700);
    if (self->level >= 0)
        self->unk2CE = 1;
    else
        self->unk2CE = 0;
    if (self->lightId == 0) {
        func_002D9F68(self, D_0044E5E8);
        return 0;
    }
    /* (cOmBase *): EspAnim declares the owner as a trail's. */
    owner = (cOmBase *)self->anim.owner;
    if ((self->follow || self->renew) && owner == 0) {
        func_002D9F68(self, D_0044E608);
        return 0;
    }
    rec.state = self->state;
    rec.id = self->lightId;
    /* (int): a light's key is its owner's address. */
    self->lightKey = (int)owner;
    rec.f40 = self->unk2B8;
    rec.v30[0] = self->anim.color.r;
    rec.v30[1] = self->anim.color.g;
    rec.v30[2] = self->anim.color.b;
    rec.unk04 = 0;
    rec.key = self->lightKey;
    rec.f44 = 0.0f;
    rec.f48 = 0.0f;
    {
        cVec v = func_002B6310(&self->anim.base);

        cWorldLight_CopyVec3(rec.v10, &v.x);
    }
    rec.v20[0] = self->anim.data->unk144[1];
    rec.v20[1] = self->anim.data->unk144[2];
    rec.v20[2] = self->anim.data->unk144[3];
    cVec_copy3(&self->ofs, &D_00747B00);
    if (self->follow) {
        rec.state = 1;
        rec.key = self->lightKey;
        self->unk2C9 = 0;
        {
            cVec c;

            cVec_set4(&c, self->anim.data->unk07C[0], self->anim.data->unk07C[1],
                      self->anim.data->unk07C[2], 1.0f);
            cVec_copy3(&self->ofs, &c);
        }
        {
            int frame[3]; /* for cOmBase_childAt's dead store (0x2E7A0C) */

            self->parent = cOmBase_childAt(owner, frame, 0);
        }
        if (self->parent == 0) {
            func_002D9F68(self, D_0044E620);
            return 0;
        }
        if (self->turnY == 0)
            self->turnY = 1;
    } else if (self->renew == 0) {
        self->lightKey = 0;
        rec.key = 0;
    }
    if (self->unk2C9) {
        cVec c;

        cVec_set4(&c, self->anim.data->unk07C[0], self->anim.data->unk07C[1],
                  self->anim.data->unk07C[2], 1.0f);
        cWorldLight_CopyVec3(rec.v10, &c.x);
    }
    /* (unsigned short): retail converts the float and stores a halfword (0x2E7AD0, 0x2E7AE0). */
    rec.f5E = (unsigned short)(self->unk2D0 * 100.0f);
    rec.owner[WORLDLIGHT_OWNER_IDX] = self->recOwner[0];
    rec.owner[WORLDLIGHT_OWNER_USE] = self->recOwner[1];
    rec.f5C = F32toF16(self->unk2D4);
    /* (unsigned char): retail converts the float and stores a byte (0x2E7AF4, 0x2E7B00). */
    rec.f61 = (unsigned char)(self->unk2D8 * 100.0f);
    rec.f62 = F32toF16(self->unk2DC);
    rec.flags = 0;
    if (self->unk2C4)
        rec.flags |= 0x80000000;
    if (self->unk2C5)
        rec.flags |= 0x40000000;
    else
        rec.flags &= ~0x40000000;
    if (self->unk2C6)
        rec.flags |= 0x20000000;
    else
        rec.flags &= ~0x20000000;
    if (self->unk2C7)
        rec.flags |= 0x10000000;
    else
        rec.flags &= ~0x10000000;
    if (self->unk2C8)
        rec.flags |= 0x08000000;
    else
        rec.flags &= ~0x08000000;
    if (self->follow)
        rec.flags |= 0x00040000;
    else
        rec.flags &= ~0x00040000;
    if (self->unk2C9)
        rec.flags |= 0x04000000;
    else
        rec.flags &= ~0x04000000;
    if (self->unk2C9)
        rec.flags |= 0x01000000;
    else
        rec.flags &= ~0x01000000;
    if (self->unk2CE)
        rec.flags |= 0x00100000;
    else
        rec.flags &= ~0x00100000;
    cVec_copy3(&self->rot, &D_00747B00);
    cWorldLight_CopyRec(&self->rec, &rec);
    cWorldLight_Del_LightData(&D_00604700, self->lightId, self->lightKey);
    cWorldLight_Set_LightData(&D_00604700, &rec);
    return 1;
}
}
