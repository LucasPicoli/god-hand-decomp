/* sn-2.95.3-136 matched TU. */

#include "godhand/cGameObj.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEm00.h"
#include "godhand/cEm00Fn.h"
#include "godhand/cGameObjFn.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/rand.h"
#include "godhand/capVu0.h"
#include "godhand/sceVu0.h"
#include "godhand/libm.h"
#include "godhand/vu0.h"
#include "godhand/vecInline.h"
#include "godhand/cVec.h"

/* Restart self at phase in mode 0, then func_00129718(player, self, kind), as the end cases do
 * (0x2358A8..0x2358C8). */
static __inline__ void endPhase(cEm00 *self, cGameObj *pl, int phase, int kind)
{
    cEm00_setState(self, 0, phase, 0);
    func_00129718(pl, self, kind);
}

/* Step machine on self->step:
 * - step 0 (0x234D8C): the emNo switch (D_00439DC0, 0x234DC4) sets timerA, timerB and the
 *   motion pair; in most cases the second motion comes from the slot 8 bytes further at game
 *   level 5. Kinds 0x278/0x279 pick by playerDist and irand; 0x252 by playerDist and the 0x21A
 *   group by playerDist and unk186B, setting stepArg. Kinds 0x220..0x222 set unk580 to the flat
 *   offset from pos to the point (0, 0, -1) of the player's matrix when it is shorter than 1.5
 *   (0x235178..0x23523C). Kind 0x21C sets its weapon's state to level == 5 (0x2353E0,
 *   0x2353F0). The level switch (D_00439FC0,
 *   0x2355DC) scales timerA by 0.75, 0.8 or 0.9 (none at level 5), then func_002A8578
 *   (0x23566C) and step 1.
 * - step 1 (0x23568C): pos moves by unk580 * speedRate * 0.1, which comes off unk580; timerA
 *   counts down turning to the player, timerB counts down setting emFlags 0x800000; on
 *   moveMotion (0x235784) kinds 0x20F..0x211, 0x226 and 0x270..0x274 call func_00274FE8, the
 *   rest func_002705D8; with playerDist (squared) under 1.69, nullSpeed.z is scaled by 0.2
 *   (0x2357F0).
 * - seqFlags & 3 (0x235850): timerB = 0; when func_00270DB0, the emNo switch (D_00439FE0,
 *   0x23588C) restarts self at its end phase and returns, except kinds 0x220..0x222, 0x223,
 *   0x275/0x276 and 0x215, which go on to the tail (0x235A3C..0x235AC0).
 * - tail (0x235CD0): func_00271148 for 0x220..0x222, func_00271298 for 0x264 on seqFlags 0x10;
 *   other kinds return at level 3 and up when func_0026F1D8 is 0, seqFlags has 0x10 and
 *   func_00262AA8 returns nonzero. Then seqFlags & 3 sets timerC, and timerC clears emFlags2 0x400
 *   (0x235D60).
 * Every call first zeroes d, sets unk186A to 2 and sets emFlags2 0x400; step 0 also clears
 * unk1864, unk5F8 and unk580. The (cGameObj *) and (cObjBase *)
 * casts on self are upcasts: cEm00 starts with their fields. */
__attribute__((section(".text.func_00234D30")))
void func_00234D30(cEm00 *self)
{
    /* the frame: d at 0 (zeroed at 0x234D58), ret_ 0x10, v 0x20, tmp_ 0x30. With CVEC_TEMPS
     * for ret_ and tmp_, v after it, 12 words of 1058 differ. */
    cVec d;
    cVec ret_;
    cVec v;
    cVec tmp_;
    float rate;
    cVec *t;
    int p1;
    int p2;
    unsigned short sel;
    cGameObj *pl;

    VU0_SQC2_VF0_MEM(&d, 0);
    self->unk186A = 2;
    self->emFlags2 |= 0x400;
    switch (self->step) {
    case 0: {
        self->unk1864 = 0;
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        self->unk5F8 = 0;
        self->timerA = 0xF;
        /* as vec3_set, 1059 for 1058 instructions */
        self->unk580.x = 0.0f;
        self->unk580.y = 0.0f;
        self->unk580.z = 0.0f;
        switch (self->emNo) {
        default:
            self->timerA = 0x14;
            self->timerB = 0;
            p1 = EM_RES_REC(EM_RES(self), 0x50C);
            p2 = EM_RES_REC(EM_RES(self), 0x510);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0x514);
            break;
        case 0x202: case 0x203: case 0x213: case 0x216: case 0x217: case 0x229: case 0x22A:
        case 0x24B:
            self->timerA = 0x14;
            self->timerB = 0;
            p1 = EM_RES_REC(EM_RES(self), 0x7CC);
            p2 = EM_RES_REC(EM_RES(self), 0x7D0);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0x7D4);
            break;
        case 0x256: case 0x27E:
            self->timerA = 0x14;
            self->timerB = 0;
            p1 = EM_RES_REC(EM_RES(self), 0x2BD8);
            p2 = EM_RES_REC(EM_RES(self), 0x2BDC);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0x2BE0);
            break;
        case 0x242: case 0x243: case 0x244:
            self->timerA = 0x14;
            self->timerB = 0;
            p1 = EM_RES_REC(EM_RES(self), 0x36C4);
            p2 = EM_RES_REC(EM_RES(self), 0x36C8);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0x36CC);
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x245: case 0x24F:
            self->timerA = 0x28;
            self->timerB = 0x1E;
            p1 = EM_RES_REC(EM_RES(self), 0xC5C);
            p2 = EM_RES_REC(EM_RES(self), 0xC60);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0xC64);
            break;
        case 0x278: case 0x279:
            if (9.0f < self->playerDist) {
                self->timerA = 0x14;
                self->timerB = 0x1E;
                p1 = EM_RES_REC(EM_RES(self), 0x210C);
                p2 = EM_RES_REC(EM_RES(self), 0x2110);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                    p2 = EM_RES_REC(EM_RES(self), 0x2114);
                self->unk5F8 = 1;
            } else if (irand() & 1) {
                self->timerA = 0x28;
                self->timerB = 0x1E;
                p1 = EM_RES_REC(EM_RES(self), 0x20CC);
                p2 = EM_RES_REC(EM_RES(self), 0x20D0);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                    p2 = EM_RES_REC(EM_RES(self), 0x20D4);
            } else {
                self->timerA = 0x28;
                self->timerB = 0x1E;
                p1 = EM_RES_REC(EM_RES(self), 0x20F0);
                p2 = EM_RES_REC(EM_RES(self), 0x20F4);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                    p2 = EM_RES_REC(EM_RES(self), 0x20F8);
                self->unk5F8 = 1;
            }
            break;
        case 0x250: case 0x251:
            self->timerA = 0x28;
            self->timerB = 0x1E;
            p1 = EM_RES_REC(EM_RES(self), 0x1A58);
            p2 = EM_RES_REC(EM_RES(self), 0x1A5C);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0x1A60);
            break;
        case 0x260:
            self->timerA = 0x28;
            self->timerB = 0x1E;
            p1 = EM_RES_REC(EM_RES(self), 0x30F0);
            p2 = EM_RES_REC(EM_RES(self), 0x30F4);
            break;
        case 0x264:
            self->timerA = 0x28;
            self->timerB = 0x1E;
            p1 = EM_RES_REC(EM_RES(self), 0x33C0);
            p2 = EM_RES_REC(EM_RES(self), 0x33C4);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0x33C8);
            break;
        case 0x265:
            self->timerA = 0x28;
            self->timerB = 0x1E;
            p1 = EM_RES_REC(EM_RES(self), 0x39D0);
            p2 = EM_RES_REC(EM_RES(self), 0x39D4);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0x39D8);
            break;
        case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270: case 0x271: case 0x272:
        case 0x273: case 0x274:
            self->timerA = 0x32;
            self->timerB = 0;
            p1 = EM_RES_REC(EM_RES(self), 0xFEC);
            p2 = EM_RES_REC(EM_RES(self), 0xFF0);
            break;
        case 0x220: case 0x221: case 0x222:
            self->timerA = 0x19;
            self->timerB = 0;
            p1 = EM_RES_REC(EM_RES(self), 0x1D90);
            p2 = EM_RES_REC(EM_RES(self), 0x1D94);
            vec3_set(&d.x, 0.0f, 0.0f, -1.0f);
            sceVu0ApplyMatrix(&d, Getplayer()->mtx, &d);
            /* d -= *self->pos through v: CVEC_SET_SUB(d, &d, self->pos) takes tmp_ for v, and
             * 3 words of 1058 differ. */
            {
                cVec *a = &d;
                cVec *b = self->pos;
                cVec *r = &ret_;

                VU0_ZERO_VSUB_XYZ_MEM(&v, 0, a, b);
                VU0_LQC2(4, &v, 0);
                VU0_SQC2_MEM(4, &ret_, 0);
                if (&d != r) {
                    d.x = ret_.x;
                    d.y = ret_.y;
                    d.z = ret_.z;
                }
            }
            d.y = 0.0f;
            if (sqrtf(capVu0LengthSq(&d)) < 1.5f)
                vec3_copy(&self->unk580.x, &d.x);
            break;
        case 0x223:
            self->timerA = 0x1E;
            self->timerB = 0;
            p1 = EM_RES_REC(EM_RES(self), 0x2EEC);
            p2 = EM_RES_REC(EM_RES(self), 0x2EF0);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0x2EF4);
            break;
        case 0x275: case 0x276:
            if (self->playerDist < 4.0f) {
                p1 = EM_RES_REC(EM_RES(self), 0x2400);
                p2 = EM_RES_REC(EM_RES(self), 0x2404);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                    p2 = EM_RES_REC(EM_RES(self), 0x2408);
            } else {
                p1 = EM_RES_REC(EM_RES(self), 0x2414);
                p2 = EM_RES_REC(EM_RES(self), 0x2418);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                    p2 = EM_RES_REC(EM_RES(self), 0x241C);
            }
            self->timerB = 0;
            self->timerA = 0xF;
            break;
        case 0x214: case 0x215:
            self->timerA = 0x1E;
            self->timerB = 0;
            p1 = EM_RES_REC(EM_RES(self), 0x1B4C);
            p2 = EM_RES_REC(EM_RES(self), 0x1B50);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0x1B54);
            break;
        case 0x21C:
            self->timerA = 0x14;
            self->timerB = 0;
            p1 = EM_RES_REC(EM_RES(self), 0x1544);
            p2 = EM_RES_REC(EM_RES(self), 0x1548);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0x154C);
            if (self->weapon366 != 0) {
                if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                    Obj1D00_SetState_6_8_a1(&self->weapon366->base, 1);
                else
                    Obj1D00_SetState_6_8_a1(&self->weapon366->base, 0);
            }
            break;
        case 0x21B: case 0x22D:
            self->timerA = 0x14;
            self->timerB = 0;
            p1 = EM_RES_REC(EM_RES(self), 0x1460);
            p2 = EM_RES_REC(EM_RES(self), 0x1464);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0x1468);
            break;
        case 0x21A: case 0x21D: case 0x21E: case 0x22C: case 0x22E: case 0x22F: case 0x248:
        case 0x249: case 0x24C: case 0x24E: case 0x25A:
            if (self->playerDist < 9.0f || self->unk186B < 4) {
                self->timerA = 0x14;
                self->timerB = 0;
                p1 = EM_RES_REC(EM_RES(self), 0x1460);
                p2 = EM_RES_REC(EM_RES(self), 0x1464);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                    p2 = EM_RES_REC(EM_RES(self), 0x1468);
                self->stepArg = 0;
            } else {
                self->timerA = 0x14;
                self->timerB = 0;
                p1 = EM_RES_REC(EM_RES(self), 0x1494);
                p2 = EM_RES_REC(EM_RES(self), 0x1498);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                    p2 = EM_RES_REC(EM_RES(self), 0x149C);
                self->stepArg = 1;
            }
            break;
        case 0x252:
            if (self->playerDist < 9.0f) {
                self->timerA = 0x14;
                self->timerB = 0;
                p1 = EM_RES_REC(EM_RES(self), 0x1460);
                p2 = EM_RES_REC(EM_RES(self), 0x1464);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                    p2 = EM_RES_REC(EM_RES(self), 0x1468);
                self->stepArg = 0;
                break;
            }
            /* fallthrough */
        case 0x225: case 0x24D:
            self->timerA = 0x14;
            self->timerB = 0;
            p1 = EM_RES_REC(EM_RES(self), 0x1494);
            p2 = EM_RES_REC(EM_RES(self), 0x1498);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0x149C);
            self->stepArg = 1;
            break;
        case 0x218: case 0x246: case 0x247:
            self->timerA = 0x28;
            self->timerB = 0x1E;
            p1 = EM_RES_REC(EM_RES(self), 0x3BCC);
            p2 = EM_RES_REC(EM_RES(self), 0x3BD0);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0x3BD4);
            break;
        case 0x241:
            self->timerA = 0x28;
            self->timerB = 0x1E;
            p1 = EM_RES_REC(EM_RES(self), 0x3B2C);
            p2 = EM_RES_REC(EM_RES(self), 0x3B30);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5)
                p2 = EM_RES_REC(EM_RES(self), 0x3B34);
            break;
        }
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        default:
        case 1:
            self->timerA = self->timerA * 0.75f;
            break;
        case 2:
            self->timerA = self->timerA * 0.8f;
            break;
        case 3:
        case 4:
            self->timerA = self->timerA * 0.9f;
            break;
        case 5:
            break;
        }
        func_002A8578(self, p1, p2, 0xA, 0.0f, sel, 0);
        self->unk60C = 0.0f;
        self->timerC = 0;
        self->step++;
    }
        /* fallthrough */
    case 1:
        /* d = unk580 * speedRate * 0.1. The first product is written out to bind tmp_'s address
         * before the first load (0x23568C): with CVEC_INIT_MUL_S 9 words of 1058 differ, and
         * without the rate local 7. */
        rate = self->speedRate;
        t = &tmp_;
        VU0_LQC2_SQC2_MEM(4, &tmp_, &self->unk580);
        VU0_VSCALE_XYZ_MEM(&tmp_, 0, rate);
        VU0_LQC2_SQC2_MEM(4, &v, t);
        CVEC_INIT_MUL_S(ret_, &v, 0.1f);
        CVEC_FROM_RET(d);
        CVEC_ADD_TO(*self->pos, &d);
        VU0_VSUB_XYZ_IP(&self->unk580, 0, &d);
        if (self->timerA != 0) {
            self->timerA--;
            cGameObj_SetTgtTurn((cGameObj *)self, Getplayer()->pos,
                                self->speedRate * 0.2617994f);
        }
        if (self->timerB != 0) {
            self->timerB--;
            self->emFlags |= 0x800000;
        }
        if (moveMotion(self)) {
            switch (self->emNo) {
            default:
                func_002705D8(self);
                break;
            case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270: case 0x271:
            case 0x272: case 0x273: case 0x274:
                func_00274FE8(self);
                break;
            }
        }
        if (self->playerDist < 1.3f * 1.3f)
            self->nullSpeed.z *= 0.2f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
    if (self->seqFlags & 3) {
        self->timerB = 0;
        if (func_00270DB0(self)) {
            pl = Getplayer();
            switch (self->emNo) {
            default:
                endPhase(self, pl, 0x4D, 2);
                return;
            case 0x202: case 0x203: case 0x204: case 0x213: case 0x214: case 0x216: case 0x217:
            case 0x229: case 0x22A: case 0x24B: case 0x25B:
                endPhase(self, pl, 0x4E, 3);
                return;
            case 0x256: case 0x27E:
                cEm00_setState(self, 0, 0x5A, 0);
                self->stepArg = Rnd() & 1;
                func_00129718(pl, self, 0x13);
                pl->stepArg = self->stepArg;
                return;
            case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E: case 0x245: case 0x24F:
                endPhase(self, pl, 0x4C, 0);
                return;
            case 0x250: case 0x251: case 0x260:
                endPhase(self, pl, 0x4C, 1);
                return;
            case 0x264:
                endPhase(self, pl, 0x5D, 0x15);
                return;
            case 0x265:
                endPhase(self, pl, 0x5E, 0x17);
                return;
            case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270: case 0x271: case 0x272:
            case 0x273: case 0x274:
                endPhase(self, pl, 0x4F, 4);
                return;
            case 0x220: case 0x221: case 0x222:
                endPhase(self, pl, 0x50, 5);
                break;
            case 0x223:
                endPhase(self, pl, 0x51, 6);
                break;
            case 0x275: case 0x276:
                endPhase(self, pl, 0x53, 8);
                break;
            case 0x215:
                endPhase(self, pl, 0x52, 7);
                break;
            case 0x278:
                if (self->unk5F8)
                    endPhase(self, pl, 0x55, 0xD);
                else
                    endPhase(self, pl, 0x54, 0xC);
                return;
            case 0x279:
                if (self->unk5F8)
                    endPhase(self, pl, 0x56, 0xE);
                else
                    endPhase(self, pl, 0x54, 0xC);
                return;
            case 0x242: case 0x243: case 0x244:
                endPhase(self, pl, 0x5B, 0x14);
                return;
            case 0x21A: case 0x21B: case 0x21D: case 0x21E: case 0x225: case 0x22D: case 0x248:
            case 0x249: case 0x24C: case 0x24D: case 0x24E: case 0x252:
                if (self->stepArg == 0)
                    endPhase(self, pl, 0x58, 0x10);
                else
                    endPhase(self, pl, 0x59, 0x11);
                return;
            case 0x22C: case 0x22E: case 0x22F: case 0x25A:
                if (self->stepArg != 0)
                    endPhase(self, pl, 0x59, 0x11);
                else
                    endPhase(self, pl, 0x61, 0x1A);
                return;
            case 0x21C:
                endPhase(self, pl, 0x57, 0xF);
                return;
            case 0x218: case 0x246:
                endPhase(self, pl, 0x5F, 0x18);
                return;
            case 0x241:
                endPhase(self, pl, 0x60, 0x19);
                return;
            case 0x247:
                endPhase(self, pl, 0x62, 0x1B);
                return;
            }
        }
    }
    switch (self->emNo) {
    default:
        if (cCoreSave_getGameLevel(&D_00569B70) >= 3 && func_0026F1D8(self) == 0
            && (self->seqFlags & 0x10) && func_00262AA8(self))
            return;
        break;
    case 0x220: case 0x221: case 0x222:
        func_00271148(self);
        break;
    case 0x264:
        if (self->seqFlags & 0x10)
            func_00271298((char *)self); /* (char *): its definition takes one */
        break;
    }
    if (self->seqFlags & 3)
        self->timerC = 1;
    if (self->timerC != 0)
        self->emFlags2 &= ~0x400;
}

