/* sn-2.95.3-136 matched TU. */

#include "godhand/cCollisionSolid.h"
#include "godhand/cDataManager.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/cModelFn.h"
extern void cParts_setRotationOrder(void *a0, int a1);

/* func_0027B810 - object/enemy Init.  MATCH (exact) under sn-2.95.3-136.
 *
 * Sets state 0x263, runs func_0027D150 (early-return 0 on failure), rebuilds
 * the model (func_0028EBF0 / func_002A8578 / moveMotion / cModel_calcParts /
 * IK / cModel_calcWorldParts), registers the collision unit + sphere, allocates
 * the damage slot when the state word moved, then spawns object 0x369, copies
 * its position from ours through the vtable slot at +0x40/+0x44, and parents it
 * as a weapon.
 *
 * Steering notes (all byte-verified by A/B on this function):
 *   - ONE 0x70-byte local rooted at sp+0 so every sqc2 $vf0 keeps an $sp base
 *     (levers: vu0-sqc2-sp-resident-base).
 *   - `int one = 1; if (one < n)` is what produces retail's `li $v1,1` +
 *     `slt $v1,$v1,$a0`; the literal `n > 1` folds to `slti`.  The variable
 *     MUST be block-scoped after the call, or cse hoovers up every other
 *     literal 1 in the function and burns a callee-saved register.
 *   - the paired `sh` needs the chained assignment to emit high-offset-first.
 *   - the two `*(s1+0x15B0)` reloads and the two `*(s1+0xF0)` reloads are
 *     DISTINCT locals; reusing one variable collapses them into one pseudo and
 *     permutes $v0/$v1/$a0 across both copy blocks.
 *   - the vtable temporaries must be declared vt, off, fn in that order.
 */
#include "godhand/vu0.h"
#include "godhand/cDamageManage.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cGameObj.h"
#include "godhand/cVec.h"

__attribute__((section(".text.func_0027B810")))
int func_0027B810(char *a0)
{
    char buf[0x70];
    cGameObj *s1 = a0;
    int v0;
    int n;
    char *base;
    cVec *q;

    VU0_SQC2_VF0(buf, 0x10);
    s1->emNo = 0x263;
    *(unsigned char *)(buf + 0x31) = 0xFF;
    *(int *)(buf + 0x10) = 0;
    *(int *)(buf + 0x14) = 0;
    *(int *)(buf + 0x18) = 0;
    *(int *)(buf + 0x20) = 0;
    if (func_0027D150(s1) == 0) {
        return 0;
    }
    func_0028EBF0(s1, (struct SET_EM_DATA *)buf, 0);
    v0 = *(int *)((char *)s1 + 0x304);
    s1->mode = 0;
    s1->phase = 0;
    s1->step = 0;
    s1->stepArg = 0;
    *(int *)((char *)s1 + 0x1580) = 0;
    *(int *)((char *)s1 + 0x1584) = 0;
    func_002A8578(s1, *(int *)(v0 + 0x10) + v0, *(int *)(v0 + 0x14) + v0, 0, 0.0f, 0, 0);
    moveMotion(s1);
    cModel_calcParts((cModel *)s1); /* (cModel *): cGameObj starts with cModel's fields */
    IK_InverseKinematics((char *)s1 + 0x448, s1);
    cModel_calcWorldParts((cModel *)s1); /* (cModel *): cGameObj starts with cModel's fields */
    *(unsigned char *)((char *)s1 + 0x616) = 1;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)s1, 0);
    cParts_setRotationOrder(s1, 4);
    s1->hp = s1->hpMax = 1;
    *(int *)((char *)s1 + 0x670) = 0;
    if (s1->emNo != 0x263) {
        cVec *r;
        *(cDamageTake **)((char *)s1 + 0x670) = cDamageManage_CreateDamageTake(&D_00574380, (cGameObj *)s1, 1);
        n = s1->partNum;
        *(int *)(buf + 0x40) = n;
        {
            int one = 1;
            if (one < n) {
                base = *(char **)(*(char **)((char *)s1 + 0x278) + 4);
            } else {
                base = 0;
            }
        }
        /* (cVec *): buf is raw stack, this part of it a vector; so below */
        r = (cVec *)(buf + 0x50);
        *(int *)(buf + 0x50) = 0;
        *(int *)(buf + 0x54) = 0;
        *(int *)(buf + 0x58) = 0;
        r->w = 1.0f;
        *(int *)((char *)s1 + 0x674) = cDamageUnit_AddDamageCollSphere(
            *(cDamageUnit **)((char *)s1 + 0x670), (const struct cMatrix *)(base + 0x80), (const cVec *)r, 0.25f);
    }
    cCollisionSolidManage_CreateUnit(&D_00462FC0, (cGameObj *)s1, 5, 0.2f);
    q = (cVec *)(buf + 0x40);
    *(int *)(buf + 0x40) = 0;
    q->y = 0.5f;
    *(int *)(buf + 0x48) = 0;
    q->w = 1.0f;
    cCollisionSolidManage_CreateSphere(&D_00462FC0, (cGameObj *)s1, (const struct cMatrix *)((char *)s1 + 0x80), (const cVec *)q, 0.5f);
    v0 = *(int *)((char *)s1 + 0x304);
    /* (void *): the pack address is kept as an int here */
    cDataManager_addPinnedData(&D_005864E0, 0x369, (void *)(*(int *)(v0 + 0xC) + v0));
    {
        cGameObj *obj = CreateObj(0x369, 0xFFFF);
        *(cGameObj **)((char *)s1 + 0x15B0) = obj;
        if (obj != 0) {
            char *p2;
            char *p3;
            float *src1;
            float *src2;
            float *dst;
            float *p490;
            int *p100;

            VU0_SQC2_VF0(buf, 0x40);
            VU0_SQC2_VF0(buf, 0x60);
            {
                cGameObjVt *vt = cGameObj_vt(obj);
                vt->initial((char *)obj + vt->initialDelta);
            }
            src1 = *(float **)((char *)s1 + 0xF0);
            dst = *(float **)(*(char **)((char *)s1 + 0x15B0) + 0xF0);
            if (dst != src1) {
                dst[0] = src1[0];
                dst[1] = src1[1];
                dst[2] = src1[2];
            }
            p2 = *(char **)((char *)s1 + 0x15B0);
            src2 = *(float **)((char *)s1 + 0xF0);
            p490 = (float *)(p2 + 0x490);
            if (p490 != src2) {
                p490[0] = src2[0];
                p490[1] = src2[1];
                p490[2] = src2[2];
            }
            p3 = *(char **)((char *)s1 + 0x15B0);
            p100 = (int *)(p3 + 0x100);
            p100[0] = 0;
            p100[1] = 0;
            p100[2] = 0;
            *(int *)(buf + 0x40) = 0;
            *(int *)(buf + 0x44) = 0;
            *(int *)(buf + 0x48) = 0;
            *(int *)(buf + 0x60) = 0;
            *(int *)(buf + 0x64) = 0;
            *(int *)(buf + 0x68) = 0;
            cOmWeapon_setParent(*(cOmWeapon **)((char *)s1 + 0x15B0), (cGameObj *)s1, 0x12, (cVec *)q, (cVec *)(buf + 0x60));
            Obj1D00_ClearState_8(*(cOmBase **)((char *)s1 + 0x15B0));
        }
    }
    *(char *)((char *)s1 + 0x531) = -1;
    *(char *)((char *)s1 + 0x617) = 1;
    *(float *)((char *)s1 + 0x1564) = 0.02f;
    *(int *)((char *)s1 + 0x15B4) = 0;
    *(int *)((char *)s1 + 0x1568) = 0;
    *(int *)((char *)s1 + 0x15D4) = 0;
    return 1;
}
