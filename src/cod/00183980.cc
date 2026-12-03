/* sn-2.95.3-136 matched TU. */
extern "C" {

/* SN C++ (the 001abe80.cc form): sibling blocks share stack slots as
 * retail's do, and the range test takes const int &. As plain C with a
 * by-value test: 532 words against retail's 538. */

#include "godhand/cOmBase.h"
#include "godhand/cOl40.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cGrid.h"
#include "godhand/cObjBase.h"
#include "godhand/espSys.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

extern const cCollBoxFaces D_00422D00;
extern const short D_00422F70[7];
extern char D_005CAE50[];
extern char D_003C3FF8[];

extern void func_001851C0(void *arg0, unsigned int arg1);
extern void func_001852E8(void *arg0, unsigned int arg1);
extern void func_00185690(void *arg0, int arg1);
extern void func_00185A20(void *arg0, unsigned int arg1);
extern void func_00185CB8(void *arg0, int arg1);
extern void cOmBase_setDispMode(cOmBase *self, int mode);
extern void cOmBase_setDispModeLayers1E(cOmBase *self, int mode);
extern void func_00185910(void *arg0, int arg1);
extern void SetMeshLayerAndPlayEffect(void *arg0, int arg1);
extern void cOmBase_setDispModeLayers2E(cOmBase *self, int mode);
extern void espSys_effDataRegist(void *self, int id, void *data);
extern void cObjBase_KageInit(cObjBase *self, char *work, void *shadowData);

static __inline__ void setVital(cOmBase *b, int n)
{
    b->hpMax = n;
    if (n >= b->hpMax) {
        b->hp = b->hpMax;
    } else {
        b->hp = n;
    }
}

static __inline__ void setPartHp(cOl40 *self, unsigned int idx, short hp)
{
    if (idx < 7) {
        self->partHpMax[idx] = hp;
        self->partHp[idx] = hp;
    }
}

static __inline__ cOmBase *getShakePart(cOmBase *b)
{
    if (cOmBase_inRange(OL40_SHAKE_PART, 0, b->partNum)) {
        return b->children[OL40_SHAKE_PART];
    }
    return 0;
}

/* cOl40's setup: seven take boxes, the scroll-collision box, the shadow, hit
 * points for the object and its seven parts from D_00422F70, the parts'
 * display states, effect data 0x298, and part 5's shake rest pose when the
 * object has a part 5. Returns 1. */
__attribute__((section(".text.func_00183980")))
int func_00183980(cOl40 *self)
{
    cVec baseSize;
    unsigned int i;

    func_001B6FB8(&self->base);
    cVec_set4(&baseSize, 2.2f, 1.8f, 5.0f, 1.0f);

    {
        cVec size;
        cVec ofs;
        cVec rot;

        {
            cVec_set4(&size, baseSize.x, baseSize.y, baseSize.z, 1.0f);
            cVec_set4(&ofs, 0.0f, 0.0f, 0.0f, 1.0f);
            self->take[0] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
            if (self->take[0] != 0) {
                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[0], (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take[0]->flags |= 1;
            }
        }
        {
            cVec_set4(&size, baseSize.x, baseSize.y, 1.5f, 1.0f);
            cVec_set4(&ofs, 0.0f, 0.0f, 1.75f, 1.0f);
            self->take[1] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
            if (self->take[1] != 0) {
                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[1], (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take[1]->flags |= 1;
            }
        }
        {
            cVec_set4(&size, baseSize.x, baseSize.y, 1.2f, 1.0f);
            cVec_set4(&ofs, 0.0f, 0.0f, -1.9f, 1.0f);
            self->take[2] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
            if (self->take[2] != 0) {
                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[2], (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take[2]->flags |= 1;
            }
        }
        {
            cVec_set4(&size, 0.5f, baseSize.y, 2.3f, 1.0f);
            cVec_set4(&ofs, -0.85f, 0.0f, -0.15f, 1.0f);
            self->take[3] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
            if (self->take[3] != 0) {
                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[3], (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take[3]->flags |= 1;
            }
        }
        {
            cVec_set4(&size, 0.5f, baseSize.y, 2.3f, 1.0f);
            cVec_set4(&ofs, 0.85f, 0.0f, -0.15f, 1.0f);
            self->take[4] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
            if (self->take[4] != 0) {
                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[4], (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take[4]->flags |= 1;
            }
        }
        {
            cVec_set4(&size, baseSize.x - 0.2f, 1.0f, 1.2f, 1.0f);
            cVec_set4(&ofs, 0.0f, 1.0f, 0.9f, 1.0f);
            self->take[5] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
            if (self->take[5] != 0) {
                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[5], (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take[5]->flags |= 1;
            }
        }
        {
            cVec_set4(&size, baseSize.x - 0.2f, 1.0f, 1.7f, 1.0f);
            cVec_set4(&ofs, 0.0f, 1.0f, -0.5f, 1.0f);
            self->take[6] = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
            if (self->take[6] != 0) {
                cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
                func_001FD9D8((cDamageUnit *)self->take[6], (const struct cMatrix *)self->base.mtx, &ofs, &rot, &size);
                self->take[6]->flags |= 1;
            }
        }

        {
            cCollBoxFaces faces;

            cVec_set4(&size, baseSize.x, 20.0f, baseSize.z, 1.0f);
            VU0_VADDX_XYZ_MEM(&size, 0, 0.1f);
            cVec_set4(&ofs, 0.0f, 10.0f, 0.0f, 1.0f);
            cVec_set4(&rot, 0.0f, 0.0f, 0.0f, 1.0f);
            faces = D_00422D00;
            func_0012EAD8(D_005CAE50, self, self->base.mtx, &ofs, &rot, &size,
                          &faces.face[0], &faces.face[1], &faces.face[2],
                          &faces.face[3], &faces.face[4], &faces.face[5]);
        }
    }

    self->base.objFlags |= CMODEL_F_HIDDEN;
    self->base.flags2 |= 0x1588;
    cObjBase_KageInit((cObjBase *)self, self->shadowWork[0], D_003C3FF8);
    {
        /* Read before the kageFlags store: setVital(&self->base, D_00422F70[0])
         * is 10 words off. */
        int n = D_00422F70[0];

        self->base.kageFlags |= 0x20000000;
        setVital(&self->base, n);
    }
    {
        unsigned int j;

        for (j = 0; j < 7; j++) {
            setPartHp(self, j, D_00422F70[j]);
        }
    }

    func_001851C0(self, 0);
    func_001852E8(self, 0);
    func_00185690(self, 0);
    func_00185A20(self, 0);
    func_00185CB8(self, 0);
    cOmBase_setDispMode(&self->base, 0);
    cOmBase_setDispModeLayers1E(&self->base, 0);
    func_00185910(self, 0);
    SetMeshLayerAndPlayEffect(self, 0);
    cOmBase_setDispModeLayers2E(&self->base, 0);

    for (i = 0; i < 7; i++) {
        self->unk654[i] = 0;
        self->unk65B[i] = 0;
    }

    espSys_effDataRegist(D_007419A0, 0x298, (void *)(*(int *)((char *)self->base.pack + 0xC) + (int)self->base.pack));

    if (getShakePart(&self->base) != 0) {
        cVec tmp;
        cOmBase *c = getShakePart(&self->base);

        cVec_set4(&tmp, c->mtxLocal[12], c->mtxLocal[13], c->mtxLocal[14], 1.0f);
        cVec_copy3(&self->shakePos, &tmp);
        c = getShakePart(&self->base);
        CVEC_COPY(tmp, &c->rot);
        cVec_copy3(&self->shakeRot, &tmp);
    }

    return 1;
}

}
