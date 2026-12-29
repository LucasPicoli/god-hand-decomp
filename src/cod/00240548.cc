/* sn-2.95.3-136 matched TU. */
/* C++ for the frame: blocks in different steps share the slots at 0x40, 0x50 and 0x60 (step 0's
 * vectors, 0x2406A0..0x2406C0; step 1's vectors and its line, 0x240798..0x2407E0 and
 * 0x240870..0x240878; step 4's line, 0x240B1C..0x240B24); built as C, 120 words differ. */
extern "C" {

#include "godhand/cCollisionSolid.h"
#include "godhand/cEm00.h"
#include "godhand/cEm00Fn.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cSnd.h"
#include "godhand/motion.h"
#include "godhand/mtx.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"
#include "godhand/cVecType.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

/* The motion record pair at pack offsets a and b. */
#define PICK_MOTION(obj, ra, rb, a, b) \
    { (ra) = EM_RES_REC(EM_RES(obj), a); (rb) = EM_RES_REC(EM_RES(obj), b); }

/* CVEC_INIT_MUL_S with the returned copy read through t_ (step 7, 0x240DF4). */
#define CVEC_INIT_MUL_S_BOUND(r, a, s)                          \
    {                                                           \
        float s_ = (s);                                         \
        cVec *a_ = (a);                                         \
        cVec *t_ = &tmp_;                                       \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        VU0_VSCALE_XYZ_MEM(&tmp_, 0, s_);                       \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

/* Called through the pointer at 0x3BF574 in the table D_003BF1C8. On entry v is zeroed
 * (0x240574), step 0 becomes step 4 for enemies 0x220..0x222 (0x240578..0x2405A0), and step 10
 * and up returns (0x2405AC).
 * Step 0 picks the first motion pair for the enemy number (0x2405CC..0x24068C), sets unk580 to
 * unk6D0 less pos (0x240698..0x2406E0), turns to unk6E0, starts the motion (0x240704) and sets
 * timer to 30 (0x24071C). Step 1 sets EMFLAG_ARMOR, EMFLAG_NO_SOLID and 0x20000 and calls
 * cEm00_armAttackGive(self, 2); while timer is above 0 it sets unk617 and counts timer down
 * (0x24073C..0x240764); it moves pos by a tenth of unk580 times speedRate and takes that off
 * unk580 (0x240794..0x240828), goes to step 2 at the motion's end (0x24082C..0x24083C), and
 * with seqFlags 0x10 a line from posA, 0.5 up, to pos that hits sets pos's height from the hit
 * and goes to step 2 (0x240860..0x240930).
 * Step 2 picks the second pair (0x240934..0x2409F4), calls func_0026E7A8 with pos (0x240A04),
 * sets unk580 again (0x240A0C..0x240A54) and starts the motion (0x240A78). Step 3, at the
 * motion's end, sets idleTimer to 150..300 frames and calls func_002705D8 (0x240A94..0x240ACC).
 * Step 4 starts the motion at 0x1BE8 with sound base + 10 (0x240B04, 0x240C14, 0x240C50) after
 * a line from (0, 1, 2) to (0, -30, 2), turned by unk6E0 about unk6D0 (0x240B2C..0x240BD0); a
 * hit puts unk6D0 on it (0x240BD8..0x240BF8). Step 5 holds hitFlash at 3 and moves on at the
 * motion's end (0x240C64..0x240C88).
 * Step 6 makes the enemy see-through at alpha 0 and sets unk580 to a third of unk6D0 less pos,
 * with timer 3 and sound base + 0x21 (0x240CB4..0x240D90). Step 7 sets the flags 0x8000000,
 * EMFLAG_ARMOR, EMFLAG_NO_SOLID and 0x20000 and hitFlash 3, and moves pos by unk580 times
 * speedRate until the timer runs out, then puts it on unk6D0 (0x240D94..0x240E88). Step 8
 * starts the motion at 0x1BF0 (0x240E8C). Step 9 raises alpha by 0.2 times speedRate, ending
 * see-through once it passes 1 (0x240ECC..0x240F1C), sets EMFLAG_ARMOR, EMFLAG_NO_SOLID and
 * 0x20000 while stepArg is not 0, and calls func_002705D8 at the motion's end (0x240F54). */
__attribute__((section(".text.func_00240548")))
void func_00240548(cEm00 *self)
{
    cVec v;
    int recA;
    int recB;
    unsigned short sel;

    CVEC_ZERO(v);
    /* >= 0x220 && <= 0x222 in that order: 5 words of 662 differ */
    if (self->step == 0 && self->emNo < 0x223 && self->emNo >= 0x220)
        self->step = 4;
    switch (self->step) {
    case 0:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            PICK_MOTION(self, recA, recB, 0x104, 0x108)
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218: case 0x245:
        case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
            PICK_MOTION(self, recA, recB, 0x884, 0x888)
            break;
        case 0x250: case 0x251:
            PICK_MOTION(self, recA, recB, 0x1964, 0x1968)
            break;
        /* 0x260 and 0x209 have their own copies of an arm, here and in step 2: shared label
         * lists are 654 for 662 instructions each */
        case 0x260:
            PICK_MOTION(self, recA, recB, 0x1964, 0x1968)
            break;
        case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270: case 0x271: case 0x272:
        case 0x273: case 0x274:
            PICK_MOTION(self, recA, recB, 0xD60, 0xD64)
            break;
        case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
            PICK_MOTION(self, recA, recB, 0x15BC, 0x15C0)
            break;
        case 0x209: case 0x21F:
            PICK_MOTION(self, recA, recB, 0x15BC, 0x15C0)
            break;
        case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225: case 0x22C:
        case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249: case 0x24C: case 0x24D:
        case 0x24E: case 0x252: case 0x25A:
            PICK_MOTION(self, recA, recB, 0x110C, 0x1110)
            break;
        case 0x223:
            PICK_MOTION(self, recA, recB, 0x2E2C, 0x2E30)
            break;
        }
        {
            CVEC_TEMPS;
            cVec *b = self->pos;
            cVec *a = &self->unk6D0;
            cVec *r = &ret_;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a, b);
            VU0_LQC2(4, &tmp_, 0);
            VU0_SQC2_MEM(4, r, 0);
            /* The three subtractions are written out: the store through r binds &ret_ in $a1
             * before the sub (0x2406A0), for the self check at 0x2406C8. Storing to ret_ by
             * name, 42 words differ (of 662); with CVEC_SET_SUB, 20. */
            cVec_copy3(&self->unk580, &ret_);
        }
        self->rot.y = self->unk6E0;
        func_002A8578(self, recA, recB, 3, 0.0f, sel, 0);
        self->timer = 30.0f;
        self->step++;
    case 1:
        /* the flag bits are set in separate statements in steps 1, 7 and 9: combined, 654 for 662
         * instructions */
        self->emFlags |= EMFLAG_ARMOR;
        cEm00_armAttackGive(self, 2);
        if (self->timer > 0.0f) {
            self->unk617 = 1;
            self->timer -= self->speedRate;
        }
        self->emFlags |= EMFLAG_NO_SOLID;
        self->emFlags |= 0x20000;
        {
            cVec step;
            CVEC_TEMPS;

            /* with cVec.h's CVEC_INIT_MUL_S, 12 words differ (of 662) */
            CVEC_INIT_MUL_S_BOUND(ret_, &self->unk580, 0.1f);
            CVEC_INIT_MUL_S(step, &ret_, self->speedRate);
            cVec_copy3(&v, &step);
        }
        CVEC_ADD_TO(*self->pos, &v);
        VU0_VSUB_XYZ_IP(&self->unk580, 0, &v);
        if (moveMotion(self))
            self->step = 2;
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        if (self->seqFlags & 0x10) {
            cVec from;
            cVec to;
            cVec hit;

            CVEC_ZERO(from);
            CVEC_ZERO(to);
            CVEC_ZERO(hit);
            cVec_copy3(&from, &self->posA);
            cVec_copy3(&to, self->pos);
            from.y += 0.5f;
            if (ChkLine(&from, &to, &hit, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1) == 1) {
                self->pos->y = hit.y;
                self->step = 2;
            }
        }
        return;
    case 2:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            PICK_MOTION(self, recA, recB, 0x10C, 0x110)
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218: case 0x245:
        case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
            PICK_MOTION(self, recA, recB, 0x88C, 0x890)
            break;
        case 0x250: case 0x251:
            PICK_MOTION(self, recA, recB, 0x196C, 0x1970)
            break;
        case 0x260:
            PICK_MOTION(self, recA, recB, 0x196C, 0x1970)
            break;
        case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270: case 0x271: case 0x272:
        case 0x273: case 0x274:
            PICK_MOTION(self, recA, recB, 0xD68, 0xD6C)
            break;
        case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
            PICK_MOTION(self, recA, recB, 0x15C4, 0x15C8)
            break;
        case 0x209: case 0x21F:
            PICK_MOTION(self, recA, recB, 0x15C4, 0x15C8)
            break;
        case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225: case 0x22C:
        case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249: case 0x24C: case 0x24D:
        case 0x24E: case 0x252: case 0x25A:
            PICK_MOTION(self, recA, recB, 0x1114, 0x1118)
            break;
        case 0x223:
            PICK_MOTION(self, recA, recB, 0x2E24, 0x2E28)
            break;
        }
        /* (char *): func_0026E7A8 takes the object as char *. */
        func_0026E7A8((char *)self, &self->pos->x);
        {
            CVEC_TEMPS;
            cVec *b = self->pos;
            cVec *a = &self->unk6D0;
            cVec *r = &ret_;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a, b);
            VU0_LQC2(4, &tmp_, 0);
            VU0_SQC2_MEM(4, r, 0);
            /* As in step 0: &ret_ in $a1 (0x240A14) for the self check at 0x240A3C. */
            cVec_copy3(&self->unk580, &ret_);
        }
        self->rot.y = self->unk6E0;
        func_002A8578(self, recA, recB, 3, 0.0f, sel, 0);
        self->step++;
    case 3:
        if (moveMotion(self)) {
            self->idleTimer = fRand0_1() * 5.0f * 30.0f + 150.0f;
            func_002705D8(self);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.5f);
        return;
    case 4:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        recA = EM_RES_REC(EM_RES(self), 0x1BE8);
        recB = EM_RES_REC(EM_RES(self), 0x1BEC);
        {
            cVec a;
            cVec b;
            cVec hit;
            float m[16] __attribute__((aligned(16)));

            CVEC_ZERO(a);
            CVEC_ZERO(b);
            CVEC_ZERO(hit);
            MtxInitRotY(m, self->unk6E0);
            CopyVec3ToField30_147C40(m, &self->unk6D0);
            /* a and b as vec3_set: 668 for 662 instructions */
            a.x = 0.0f;
            a.y = 1.0f;
            a.z = 2.0f;
            b.x = 0.0f;
            b.y = -30.0f;
            b.z = 2.0f;
            cVec_applyMatrix(&a, m);
            cVec_applyMatrix(&b, m);
            if (ChkLine(&a, &b, &hit, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1) == 1)
                cVec_copy3(&self->unk6D0, &hit);
        }
        func_002A8578(self, recA, recB, 3, 0.0f, sel, 0);
        /* (cObj *): the enemy starts with cObj's fields. */
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 10, (cObj *)self,
                           0, 0, 0, 0);
        self->step++;
    case 5:
        self->hitFlash = 3.0f;
        if (moveMotion(self))
            self->step++;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        return;
    case 6:
        self->tint.w = 0.0f;
        self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        self->rot.y = self->unk6E0;
        {
            CVEC_TEMPS;
            cVec *a = &self->unk6D0;
            cVec *b = self->pos;
            cVec *r = &ret_;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a, b);
            VU0_LQC2(4, &tmp_, 0);
            VU0_SQC2_MEM(4, r, 0);
            /* As in step 0: &ret_ in $a1 (0x240CD8) for the self check at 0x240D04. */
            cVec_copy3(&self->unk580, &ret_);
        }
        CVEC_MUL_SCALAR(self->unk580, 0.33333334f);
        self->timer = 3.0f;
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0x21, (cObj *)self,
                           0, 0, 0, 0);
        self->step++;
    case 7:
        self->emFlags |= 0x8000000 | EMFLAG_ARMOR;
        self->emFlags |= 0x20000;
        self->hitFlash = 3.0f;
        self->emFlags |= EMFLAG_NO_SOLID;
        moveMotion(self);
        {
            CVEC_TEMPS;

            /* With cVec.h's CVEC_INIT_MUL_S, 10 words differ (of 662). */
            CVEC_INIT_MUL_S_BOUND(ret_, &self->unk580, self->speedRate);
            cVec_copy3(&v, &ret_);
        }
        CVEC_ADD_TO(*self->pos, &v);
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f) {
            cVec_copy3(self->pos, &self->unk6D0);
            self->step++;
        }
        return;
    case 8:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1BF0), EM_RES_REC(EM_RES(self), 0x1BF4),
                      3, 0.0f, sel, 0);
        self->step++;
    case 9:
        self->tint.w += self->speedRate * 0.2f;
        self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        if (self->tint.w > 1.0f) {
            self->tint.w = 1.0f;
            self->objFlags &= ~GAMEOBJ_OBJ_SEE_THROUGH;
        }
        if (self->stepArg != 0) {
            self->emFlags |= 0x20000 | EMFLAG_ARMOR;
            self->emFlags |= EMFLAG_NO_SOLID;
        }
        if (moveMotion(self))
            func_002705D8(self);
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        return;
    default:
        return;
    }
}

}
