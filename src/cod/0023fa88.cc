/* sn-2.95.3-136 matched TU. */
/* SN C++ for the block-scoped vector temporaries: step 9's reuse step 8's stack slots at 0x40 and
 * 0x50 (0x240288..0x2402A0, 0x2403A0..0x2403B0). Compiled as plain C, 684 for 688 instructions. */
extern "C" {

#include "godhand/cCollisionSolid.h"
#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"
#include "godhand/cObjBase.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cSnd.h"
#include "godhand/motion.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"

/* d = *a - *b; CVEC_SET_SUB with the difference stored through r_ and copied by cVec_copy3:
 * retail holds &ret_ in a register for the self check (0x23FD5C). CVEC_SET_SUB here: 8 words of
 * 688 differ. */
#define SET_SUB_COPY(d, a, b)                                   \
    {                                                           \
        cVec *a_ = (a);                                         \
        cVec *b_ = (b);                                         \
        cVec *r_ = &ret_;                                       \
                                                                \
        VU0_ZERO_VSUB_XYZ_MEM(&tmp_, 0, a_, b_);                \
        VU0_LQC2(4, &tmp_, 0);                                  \
        VU0_SQC2_MEM(4, r_, 0);                                 \
        cVec_copy3(&(d), &ret_);                                \
    }

/* r = *a * s through tmp_, read back through t_. CVEC_INIT_MUL_S, which has no t_, differs by
 * 23 words of 688 for step 3's first product and by 10 in step 9. */
#define MUL_S_T(r, a, s)                                        \
    {                                                           \
        float s_ = (s);                                         \
        cVec *t_ = &tmp_;                                       \
        cVec *a_ = (a);                                         \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &tmp_, 0);                              \
        VU0_VSCALE_XYZ_MEM(&tmp_, 0, s_);                       \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

/* The motion record pair at pack offsets a and b. */
#define PICK_MOTION(obj, ra, rb, a, b) \
    { (ra) = EM_RES_REC(EM_RES(obj), a); (rb) = EM_RES_REC(EM_RES(obj), b); }

/* The enemy phase table's entry for CEM00_PHASE_JUMP (0x3BF56C). Every call zeroes v, sets
 * hitFlash to 3 with stepArg, and makes step 0 step 6 for enemies 0x220..0x222 (0x23FAAC..
 * 0x23FAF4); step 12 and up returns. Each even step falls into the next.
 * Step 0 starts the first motion pair for the enemy number; step 1 sets unk617 and moves on when
 * the motion ends.
 * Step 2 starts the second pair, without its second record when stepArg is set, sets unk590 to
 * unk6D0 plus (0, 0, -1.2) turned by unk6E0, less pos, takes timer and timer2 from its height,
 * zeroes that height and turns to unk6E0 (0x23FD08..0x23FDE8). Step 3 moves pos up by timer2 and
 * along a tenth of unk590, which shrinks by the same amount; when timer2 runs out, with stepArg,
 * once pos is below unk6D0.y it puts it there and goes to step 4 (0x23FF2C..0x23FF60), else a
 * line from posA, 0.5 up, to pos that hits sets pos.y to the hit's and goes to step 4
 * (0x23FF64..0x240024). While timer2 lasts it sets unk617 (0x240028).
 * Step 4 starts the third pair like step 2. Step 5, at the motion's end: with stepArg and
 * unk1650 12 it goes to mode 0, phase 0x78 (0x240158..0x240180), else calls func_002705D8.
 * Step 6 starts the motion at 0x1BE8 with sound 10; step 7 holds hitFlash at 3 and moves on at
 * the motion's end. Step 8 makes the enemy see-through at alpha 0, turns to unk6E0 and sets
 * unk580 to a third of unk6D0 less pos, with timer 3 and sound 0x21 (0x240264..0x240340); step 9
 * holds hitFlash at 3 and moves pos by unk580 until the timer runs out, then puts it on unk6D0.
 * Step 10 starts the motion at 0x1BF0; step 11 raises alpha by 0.2 * speedRate a frame, ends
 * see-through once it passes 1 (0x24047C..0x2404CC), and calls func_002705D8 at the motion's
 * end. Steps 3, 9 and, with stepArg, 5 and 11 set emFlags bits, EMFLAG_ARMOR and
 * EMFLAG_NO_SOLID among them. */
__attribute__((section(".text.func_0023FA88")))
void func_0023FA88(cEm00 *self)
{
    cVec v;
    int recA;
    int recB;
    unsigned short sel;

    CVEC_ZERO(v);
    if (self->stepArg != 0)
        self->hitFlash = 3.0f;
    /* >= 0x220 && <= 0x222 in that order: 5 words of 688 differ */
    if (self->step == 0 && self->emNo < 0x223 && self->emNo >= 0x220)
        self->step = 6;
    switch (self->step) {
    case 0:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            PICK_MOTION(self, recA, recB, 0xF4, 0xF8)
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218: case 0x245:
        case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
            PICK_MOTION(self, recA, recB, 0x874, 0x878)
            break;
        case 0x250: case 0x251:
            PICK_MOTION(self, recA, recB, 0x1954, 0x1958)
            break;
        /* retail has a second copy of the 0x250 arm, here and in steps 2 and 4: one shared label
         * list in all three is 676 for 688 instructions */
        case 0x260:
            PICK_MOTION(self, recA, recB, 0x1954, 0x1958)
            break;
        case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270: case 0x271: case 0x272:
        case 0x273: case 0x274:
            PICK_MOTION(self, recA, recB, 0xD50, 0xD54)
            break;
        case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
            PICK_MOTION(self, recA, recB, 0x15AC, 0x15B0)
            break;
        /* a second copy of the arm above: one label list in all three steps is 676 for 688 */
        case 0x209: case 0x21F:
            PICK_MOTION(self, recA, recB, 0x15AC, 0x15B0)
            break;
        case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225: case 0x22C:
        case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249: case 0x24C: case 0x24D:
        case 0x24E: case 0x252: case 0x25A:
            PICK_MOTION(self, recA, recB, 0x10FC, 0x1100)
            break;
        case 0x223:
            PICK_MOTION(self, recA, recB, 0x2E14, 0x2E18)
            break;
        }
        func_002A8578(self, recA, recB, 3, 0.0f, sel, 0);
        self->step++;
    case 1:
        self->unk617 = 1;
        if (moveMotion(self))
            self->step++;
        /* (cObjBase *): the enemy starts with cObjBase's fields. */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        return;
    case 2:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        switch (self->emNo) {
        default:
            PICK_MOTION(self, recA, recB, 0xFC, 0x100)
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x218: case 0x245:
        case 0x246: case 0x247: case 0x24F: case 0x278: case 0x279:
            PICK_MOTION(self, recA, recB, 0x87C, 0x880)
            break;
        case 0x250: case 0x251:
            PICK_MOTION(self, recA, recB, 0x195C, 0x1960)
            break;
        case 0x260:
            PICK_MOTION(self, recA, recB, 0x195C, 0x1960)
            break;
        case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270: case 0x271: case 0x272:
        case 0x273: case 0x274:
            PICK_MOTION(self, recA, recB, 0xD58, 0xD5C)
            break;
        case 0x205: case 0x206: case 0x207: case 0x208: case 0x224: case 0x241:
            PICK_MOTION(self, recA, recB, 0x15B4, 0x15B8)
            break;
        case 0x209: case 0x21F:
            PICK_MOTION(self, recA, recB, 0x15B4, 0x15B8)
            break;
        case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E: case 0x225: case 0x22C:
        case 0x22D: case 0x22E: case 0x22F: case 0x248: case 0x249: case 0x24C: case 0x24D:
        case 0x24E: case 0x252: case 0x25A:
            PICK_MOTION(self, recA, recB, 0x1104, 0x1108)
            break;
        case 0x223:
            PICK_MOTION(self, recA, recB, 0x2E1C, 0x2E20)
            break;
        }
        if (self->stepArg != 0)
            recB = 0;
        func_002A8578(self, recA, recB, 3, 0.0f, sel, 0);
        {
            float m[16] __attribute__((aligned(16)));
            CVEC_TEMPS;
            cVec *p;

            MtxInitRotY(m, self->unk6E0);
            p = &v;     /* retail keeps &v in $s0 (0x23FD24): without p, 193 words of 688 differ */
            /* v as vec3_set: 4 words of 688 differ */
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -1.2f;
            sceVu0ApplyMatrix(p, m, p);
            CVEC_ADD_TO(v, &self->unk6D0);
            SET_SUB_COPY(self->unk590, &v, self->pos);
        }
        {
            float t = (self->unk590.y + 0.5f) * 0.007352941f;   /* 1/136, 0x23FDAC */

            self->unk590.y = 0.0f;
            self->rot.y = self->unk6E0;
            self->step++;
            self->timer = t;
            self->timer2 = t * 16.0f;
        }
    case 3:
        /* the flag bits are set in separate statements here and in steps 5, 9 and 11: combined,
         * 678 for 688 instructions */
        self->emFlags |= 0x20000 | EMFLAG_ARMOR;
        self->emFlags |= EMFLAG_NO_SOLID;
        moveMotion(self);
        self->pos->y += self->timer2 * self->speedRate;
        {
            /* without t0, 6 words of 688 differ; without s, 689 for 688 instructions */
            float t0 = self->timer;
            float s = self->speedRate;

            cVec ret_;
            cVec mid;
            cVec tmp_;

            self->timer2 -= t0 * s;
            MUL_S_T(mid, &self->unk590, 0.1f);
            CVEC_INIT_MUL_S(ret_, &mid, s);
            cVec_copy3(&v, &ret_);
        }
        CVEC_ADD_TO(*self->pos, &v);
        VU0_VSUB_XYZ_IP(&self->unk590, 0, &v);
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.2f);
        if (self->timer2 <= 0.0f) {
            if (self->stepArg != 0) {
                if (self->pos->y < self->unk6D0.y) {
                    self->pos->y = self->unk6D0.y;
                    self->step = 4;
                }
                return;
            }
            {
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
                    self->step = 4;
                }
            }
            return;
        }
        self->unk617 = 1;
        return;
    case 4:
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
        if (self->stepArg != 0)
            recB = 0;
        func_002A8578(self, recA, recB, 3, 0.0f, sel, 0);
        self->step++;
    case 5:
        if (self->stepArg != 0) {
            self->emFlags |= 0x20000 | EMFLAG_ARMOR;
            self->emFlags |= EMFLAG_NO_SOLID;
        }
        if (moveMotion(self)) {
            if (self->stepArg != 0 && self->unk1650 == 12) {
                cEm00_setState(self, 0, 0x78, 0);
                return;
            }
            func_002705D8(self);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        return;
    case 6:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1BE8), EM_RES_REC(EM_RES(self), 0x1BEC),
                      3, 0.0f, sel, 0);
        /* (cObj *): the enemy starts with cObj's fields. */
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 10, (cObj *)self,
                           0, 0, 0, 0);
        self->step++;
    case 7:
        self->hitFlash = 3.0f;
        if (moveMotion(self))
            self->step++;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        return;
    case 8:
        self->tint.w = 0.0f;
        self->objFlags |= GAMEOBJ_OBJ_SEE_THROUGH;
        Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        self->rot.y = self->unk6E0;
        {
            CVEC_TEMPS;

            SET_SUB_COPY(self->unk580, &self->unk6D0, self->pos);
        }
        CVEC_MUL_SCALAR(self->unk580, 0.33333334f);
        self->timer = 3.0f;
        cSnd_SeCall_2CBA48(&D_005FEE00, 1, GetSeqSEBase(self) + 0x21, (cObj *)self,
                           0, 0, 0, 0);
        self->step++;
    case 9:
        self->emFlags |= 0x8000000 | EMFLAG_ARMOR;
        self->emFlags |= 0x20000;
        self->hitFlash = 3.0f;
        self->emFlags |= EMFLAG_NO_SOLID;
        moveMotion(self);
        {
            CVEC_TEMPS;

            MUL_S_T(ret_, &self->unk580, self->speedRate);
            cVec_copy3(&v, &ret_);
        }
        CVEC_ADD_TO(*self->pos, &v);
        self->timer -= self->speedRate;
        if (self->timer <= 0.0f) {
            cVec_copy3(self->pos, &self->unk6D0);
            self->step++;
        }
        return;
    case 10:
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        func_002A8578(self, EM_RES_REC(EM_RES(self), 0x1BF0), EM_RES_REC(EM_RES(self), 0x1BF4),
                      3, 0.0f, sel, 0);
        self->step++;
    case 11:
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
