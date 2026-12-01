/* sn-2.95.3-136 matched TU. */
extern "C" {

#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/cModel.h"
#include "godhand/motion.h"
#include "godhand/cDamageManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cCollisionSolid.h"

extern void IK_InverseKinematics(void *a0, void *a1);
extern void cModel_calcParts(cModel *self);
extern void cModel_calcWorldParts(cModel *self);
extern void cParts_setRotationOrder(char *arg0, int arg1);

/* This unit's view of the NPC enemy (no class name in retail). */
typedef struct EmNpcView {
    CGAMEOBJ_FIELDS                     /* 0x000..0x5AC */
    char unk5AC[0x617 - 0x5AC];
    unsigned char unk617;               /* 0x617 */
    char unk618[0x670 - 0x618];
    cDamageTake *damageTake;            /* 0x670 */
    int hitSphere;                      /* 0x674 */
    char unk678[0x1564 - 0x678];
    float unk1564;                      /* 0x1564 set to 0.02 here */
    float unk1568;                      /* 0x1568 set to 0.0 here */
} EmNpcView;

extern int func_00277F80(char *a0);

static __inline__ void npc_setHp(EmNpcView *self, short hp)
{
    self->hp = self->hpMax = hp;
}

static __inline__ void npc_setState(EmNpcView *self, unsigned char mode, unsigned char phase,
                                    unsigned char step, unsigned char stepArg)
{
    self->mode = mode;
    self->phase = phase;
    self->step = step;
    self->stepArg = stepArg;
}

static __inline__ cOmBase *childAt(cOmBase *b, int idx)
{
    if (cOmBase_inRange(idx, 0, b->partNum) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* Initialize the derived NPC enemy: take its emNo from the room record and
 * return 0 when func_00277F80 fails; otherwise load its model and motion, solve
 * its initial pose, attach a damage-take sphere to child 1 (unless emNo ==
 * 0x230), register a solid collision sphere, store 0.02 and 0.0 at 0x1564
 * and 0x1568 and return 1. */
__attribute__((section(".text.func_00277348")))
int func_00277348(EmNpcView *self, SET_EM_DATA *data, void *parent)
{
    int res;

    self->emNo = data->seBank; /* 0x28 holds the emNo; renaming seBank is its own change */
    if (func_00277F80((char *)self) == 0) {
        return 0;
    }
    func_0028EBF0((cGameObj *)self, data, parent);
    npc_setState(self, 0, 1, 0, 0);
    res = EM_RES(self);
    func_002A8578(self, EM_RES_REC(res, 0x54), EM_RES_REC(res, 0x58), 0, 0.0f, 0, 0);
    moveMotion(self);
    cModel_calcParts((cModel *)self);
    IK_InverseKinematics(self->ik, self);
    cModel_calcWorldParts((cModel *)self);
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
    cParts_setRotationOrder((char *)self, 4);
    npc_setHp(self, 1);
    self->damageTake = 0;
    if (self->emNo != 0x230) {
        cOmBase *child;

        self->damageTake = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)self, 1);
        child = childAt((cOmBase *)self, 1);
        cVec zero;

        cVec_set4(&zero, 0.0f, 0.0f, 0.0f, 1.0f);
        self->hitSphere = cDamageUnit_AddDamageCollSphere((cDamageUnit *)self->damageTake,
            (const struct cMatrix *)child->mtx, &zero, 0.25f);
    }
    cCollisionSolidManage_CreateUnit(&D_00462FC0, (cGameObj *)self, 5, 0.2f);
    {
        cVec ofs;

        ofs.x = 0.0f;
        ofs.y = 0.5f;
        ofs.z = 0.0f;
        ofs.w = 1.0f;
        cCollisionSolidManage_CreateSphere(&D_00462FC0, (cGameObj *)self,
            (const struct cMatrix *)self->mtx, &ofs, 0.5f);
    }
    self->unk617 = 1;
    self->unk1564 = 0.02f;
    self->unk1568 = 0.0f;
    return 1;
}

}
