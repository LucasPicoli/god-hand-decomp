/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cObjBase.h"
#include "godhand/cGameObj.h"
#include "godhand/cCoreSave.h"
#include "godhand/cCamera.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/rand.h"

extern void InitRenderStruct_2A8608(cGameObj *a0, int a1, int a2, int a3, int t0, void *t1);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);
extern int irand(void);

/* An attack. It sets CEM00_FLAG2_ATTACKING each frame. Step 0 sets the
 * attack's motion parameters and picks its motion for the enemy type (at
 * random for some, the level 5 alternate for most), the turn time and the
 * effect it starts with, then scales the turn time by the level. Step 1 sets
 * EMFLAG_RUSH while timer2 counts down, turns toward the player while the
 * turn time runs, and when the motion ends func_002705D8 picks the next
 * action. After the step, func_00260B30 runs while unk1864 is 0; from the
 * first frame with seqFlags bit 1 or 2 (timerC) CEM00_FLAG2_ATTACKING is
 * cleared again. */
__attribute__((section(".text.func_0022FAE0")))
void func_0022FAE0(cEm00 *self)
{
    int mode = 3;
    int fxKind = FX_KIND_NONE;
    int fxNo = 1;
    int fxMode = 0;
    void *fxFollow = 0;
    unsigned short sel;
    int recA;
    int recB;
    float angle;
    cVec *from;

    self->unk186A = 2;
    self->emFlags2 |= CEM00_FLAG2_ATTACKING;
    CheckSlotsShort2FEAndSetByte1864_262A10(self);
    switch (self->step) {
    case 0:
        self->unk1864 = 0;
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self);
        self->timer2 = 0.0f;
        self->timerA = 0x19;
        switch (self->emNo) {
        case 0x214:
        case 0x215:
            if (self->stepArg != 0 && fRand0_1() < 0.75f) {
                StoreMotionParamsBoth_2609A8(self, 0x14, 2, 0x3E, -1, 0);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recA = EM_RES_REC(EM_RES(self), 0x1B30);
                    recB = EM_RES_REC(EM_RES(self), 0x1B34);
                } else {
                    recA = EM_RES_REC(EM_RES(self), 0x1B38);
                    recB = EM_RES_REC(EM_RES(self), 0x1B3C);
                }
                self->timerA = 0x19; /* stored again, as retail does (0x22FB80 first); without it 8 words off */
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x14, 0xC, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x1B40);
                recB = EM_RES_REC(EM_RES(self), 0x1B44);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x1B48);
                }
                self->timerA = 0x14;
            }
            break;
        case 0x20C:
        case 0x24F:
            /* unsigned: retail divides with divu */
            switch ((unsigned int)irand() % 3) {
            case 0:
            default: /* unreachable; without it 17 words off */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0x13, 0x3E, 0, 0xF0);
                recA = EM_RES_REC(EM_RES(self), 0x1F5C);
                recB = EM_RES_REC(EM_RES(self), 0x1F60);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x1F64);
                }
                break;
            case 1:
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x1F3C);
                recB = EM_RES_REC(EM_RES(self), 0x1F44);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x1F44);
                }
                break;
            case 2:
                StoreMotionParams_2609E0(self, 0xF, 0, 0x3D, 0, 0xF0);
                Set_Fields_1884_1894_2609F8(self, 0xF, 0, 0x3E, 0, 0xF0);
                recA = EM_RES_REC(EM_RES(self), 0x1EE0);
                recB = EM_RES_REC(EM_RES(self), 0x1EE4);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x1EE8);
                }
                self->timerA = 0x14; /* retail's store (0x22FDD4), overwritten below; without it 20 words off */
                break;
            }
            /* retail sets the turn time again after the pick */
            self->timerA = 0x19;
            break;
        case 0x20E:
            StoreMotionParams_2609E0(self, 0x14, 2, 0x3E, -1, 0);
            Set_Fields_1884_1894_2609F8(self, 0x14, 2, 0x3E, -1, 0);
            recA = EM_RES_REC(EM_RES(self), 0x3000);
            recB = EM_RES_REC(EM_RES(self), 0x3004);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                recB = EM_RES_REC(EM_RES(self), 0x3008);
            }
            self->timerA = 0x32;
            break;
        case 0x278:
            if (irand() & 1) {
                StoreMotionParamsBoth_2609A8(self, 0x28, 0xB, 0x42, 0, 0xF5);
                recA = EM_RES_REC(EM_RES(self), 0xCE4);
                recB = EM_RES_REC(EM_RES(self), 0xCE8);
                self->timerA = 0xA;
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0xCEC);
                    self->timerA = 8;
                }
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x28, 0x29, 0x3E, 0, 0xF6);
                recA = EM_RES_REC(EM_RES(self), 0x200C);
                recB = EM_RES_REC(EM_RES(self), 0x2010);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x2014);
                }
            }
            break;
        case 0x279:
            /* unsigned: retail divides with divu */
            switch ((unsigned int)irand() % 3) {
            case 0:
            default: /* unreachable; without it 19 words off */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0x1B, 0x3E, 0, 0xF5);
                recA = EM_RES_REC(EM_RES(self), 0x2054);
                recB = EM_RES_REC(EM_RES(self), 0x2058);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x205C);
                }
                self->timerA = 0xF;
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    self->timerA = 0xC;
                }
                break;
            case 1:
                StoreMotionParamsBoth_2609A8(self, 0x28, 0xA, 0x43, 0, 0xF5);
                recA = EM_RES_REC(EM_RES(self), 0x203C);
                recB = EM_RES_REC(EM_RES(self), 0x2040);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x2044);
                }
                self->timerA = 0x19;
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    self->timerA = 0x16;
                }
                break;
            case 2:
                StoreMotionParamsBoth_2609A8(self, 0x28, 0xA, 0x3E, 0, 0xF5);
                recA = EM_RES_REC(EM_RES(self), 0x2048);
                recB = EM_RES_REC(EM_RES(self), 0x204C);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x2050);
                }
                self->timerA = 0xF;
                break;
            }
            break;
        case 0x218:
        case 0x246:
            if (irand() & 1) {
                StoreMotionParamsBoth_2609A8(self, 0x28, 0xB, 0x42, 0, 0xF5);
                recA = EM_RES_REC(EM_RES(self), 0xCE4);
                recB = EM_RES_REC(EM_RES(self), 0xCE8);
                self->timerA = 0xA;
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0xCEC);
                    self->timerA = 8;
                }
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x28, 0x29, 0x3E, 0, 0xF6);
                recA = EM_RES_REC(EM_RES(self), 0x3B48);
                recB = EM_RES_REC(EM_RES(self), 0x3B4C);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x3B50);
                }
            }
            break;
        case 0x256:
            /* unsigned: retail divides with divu */
            switch ((unsigned int)irand() % 3) {
            case 0:
            default: /* unreachable; without it 28 words off */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x2A3C);
                recB = EM_RES_REC(EM_RES(self), 0x2A40);
                if (self->emFlags2 & 0x04000000) { /* the bit cEm00.h's unk174C/unk1750 notes describe */
                    recB = EM_RES_REC(EM_RES(self), 0x2A44);
                }
                self->timerA = 0x14;
                break;
            case 1:
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x2A30);
                recB = EM_RES_REC(EM_RES(self), 0x2A34);
                if (self->emFlags2 & 0x04000000) { /* the bit cEm00.h's unk174C/unk1750 notes describe */
                    recB = EM_RES_REC(EM_RES(self), 0x2A38);
                }
                self->timerA = 0xA;
                break;
            case 2:
                StoreMotionParamsBoth_2609A8(self, 0x3C, 0xA, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x2670);
                recB = EM_RES_REC(EM_RES(self), 0x2674);
                self->timerA = 0x1E;
                break;
            }
            break;
        case 0x27E:
            /* unsigned: retail divides with divu */
            switch ((unsigned int)irand() % 3) {
            case 0:
            default: /* unreachable; without it 31 words off */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x2A3C);
                recB = EM_RES_REC(EM_RES(self), 0x2A44);
                self->timerA = 0x14;
                break;
            case 1:
                StoreMotionParamsBoth_2609A8(self, 0x1E, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x2A30);
                recB = EM_RES_REC(EM_RES(self), 0x2A34);
                if (self->emFlags2 & 0x04000000) { /* the bit cEm00.h's unk174C/unk1750 notes describe */
                    recB = EM_RES_REC(EM_RES(self), 0x2A38);
                }
                self->timerA = 0xA;
                break;
            case 2:
                StoreMotionParamsBoth_2609A8(self, 0x3C, 0xA, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x2670);
                recB = EM_RES_REC(EM_RES(self), 0x2674);
                self->timerA = 0x16;
                break;
            }
            break;
        case 0x275:
        case 0x276:
            if (self->emFlags2 & 0x80) { /* raw bit: stays a number until a reader shows its meaning */
                StoreMotionParamsBoth_2609A8(self, 0x28, 3, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x22EC);
                recB = EM_RES_REC(EM_RES(self), 0x22F0);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x22F4);
                }
                self->timerA = 0xF;
            } else {
                recA = EM_RES_REC(EM_RES(self), 0x2324);
                recB = EM_RES_REC(EM_RES(self), 0x2328);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x232C);
                }
                StoreMotionParamsBoth_2609A8(self, 0x3C, 0xA, 0x3E, -1, 0);
                self->timerA = 0x1B;
            }
            break;
        case 0x223:
            if (irand() & 1) {
                StoreMotionParamsBoth_2609A8(self, 0x3C, 0x2D, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x2DAC);
                recB = EM_RES_REC(EM_RES(self), 0x2DB0);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x2DB4);
                }
                /* the same three stores in both arms, as retail has them; one shared tail is 11 words off */
                self->timerA = 0x23;
                mode = 0xA;
                self->timer2 = 35.0f;
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x3C, 0x2C, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x2D88);
                recB = EM_RES_REC(EM_RES(self), 0x2D8C);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x2D90);
                }
                self->timerA = 0x23;
                mode = 0xA;
                self->timer2 = 35.0f;
            }
            break;
        case 0x209:
        case 0x21F:
            fxFollow = self->weapon375;
            StoreMotionParamsBoth_2609A8(self, 0x32, 0x18, 0x3E, -1, 0);
            fxMode = 2;
            fxKind = 0x61;
            recA = EM_RES_REC(EM_RES(self), 0x34A0);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                fxNo = 8;
                recB = EM_RES_REC(EM_RES(self), 0x34A8);
            } else {
                fxNo = 7;
                recB = EM_RES_REC(EM_RES(self), 0x34A4);
            }
            self->timerA = 0x1E;
            break;
        case 0x225:
        case 0x24D:
            StoreMotionParamsBoth_2609A8(self, 0x1E, 2, 0x3E, 0, 0xF0);
            recA = EM_RES_REC(EM_RES(self), 0x3D04);
            recB = EM_RES_REC(EM_RES(self), 0x3D08);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                recB = EM_RES_REC(EM_RES(self), 0x3D0C);
            }
            self->timerA = 0x1E;
            break;
        case 0x22B:
            /* unsigned: retail divides with divu */
            switch ((unsigned int)irand() % 3) {
            case 0:
            default: /* unreachable; without it 39 words off */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x260);
                recB = EM_RES_REC(EM_RES(self), 0x264);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x268);
                }
                self->timerA = 0x14;
                break;
            case 1:
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x26C);
                recB = EM_RES_REC(EM_RES(self), 0x270);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x274);
                }
                self->timerA = 0x14;
                break;
            case 2:
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x278);
                recB = EM_RES_REC(EM_RES(self), 0x27C);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x280);
                }
                self->timerA = 0x14;
                break;
            }
            break;
        case 0x24A:
            if (irand() & 1) {
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x290);
                recB = EM_RES_REC(EM_RES(self), 0x294);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x298);
                }
                self->timerA = 0xF;
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x3C, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x2C4);
                recB = EM_RES_REC(EM_RES(self), 0x2C8);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x2CC);
                }
                self->timerA = 0x14;
            }
            break;
        case 0x228:
            StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
            recA = EM_RES_REC(EM_RES(self), 0x284);
            recB = EM_RES_REC(EM_RES(self), 0x288);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                recB = EM_RES_REC(EM_RES(self), 0x28C);
            }
            self->timerA = 0x1E;
            break;
        case 0x23A:
            switch (irand() & 1) {
            case 0:
            default: /* unreachable; without it 50 words off */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x718);
                recB = EM_RES_REC(EM_RES(self), 0x71C);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x720);
                }
                self->timerA = 0x1E;
                break;
            case 1:
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x70C);
                recB = EM_RES_REC(EM_RES(self), 0x710);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x714);
                }
                self->timerA = 0x1E;
                break;
            }
            break;
        case 0x25B:
            /* unsigned: a signed switch is 58 words off */
            switch ((unsigned int)irand() & 3) {
            case 0:
            default: /* unreachable; without it 56 words off */
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x718);
                recB = EM_RES_REC(EM_RES(self), 0x71C);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x720);
                }
                self->timerA = 0x1E;
                break;
            case 1:
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x70C);
                recB = EM_RES_REC(EM_RES(self), 0x710);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x714);
                }
                self->timerA = 0x1E;
                break;
            case 2:
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x290);
                recB = EM_RES_REC(EM_RES(self), 0x294);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x298);
                }
                self->timerA = 0xF;
                break;
            case 3:
                StoreMotionParamsBoth_2609A8(self, 0x3C, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x2C4);
                recB = EM_RES_REC(EM_RES(self), 0x2C8);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x2CC);
                }
                self->timerA = 0x14;
                break;
            }
            break;
        default:
            StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
            recA = EM_RES_REC(EM_RES(self), 0x718);
            recB = EM_RES_REC(EM_RES(self), 0x71C);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                recB = EM_RES_REC(EM_RES(self), 0x720);
            }
            self->timerA = 0x1E;
            break;
        case 0x24B:
            if (irand() & 1) {
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x718);
                recB = EM_RES_REC(EM_RES(self), 0x71C);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x720);
                }
                self->timerA = 0x1E;
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
                recA = EM_RES_REC(EM_RES(self), 0x70C);
                recB = EM_RES_REC(EM_RES(self), 0x710);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x714);
                }
                self->timerA = 0x1E;
            }
            break;
        case 0x241:
            StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
            recA = EM_RES_REC(EM_RES(self), 0x3A78);
            recB = EM_RES_REC(EM_RES(self), 0x3A7C);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                recB = EM_RES_REC(EM_RES(self), 0x3A80);
            }
            self->timerA = 0x32;
            break;
        case 0x265:
            if (self->emFlags2 & 0x20000000) { /* raw bit: stays a number until a reader shows its meaning */
                StoreMotionParamsBoth_2609A8(self, 0x50, 0x38, 0x3E, 0, 0x123);
                recA = EM_RES_REC(EM_RES(self), 0x3908);
                recB = EM_RES_REC(EM_RES(self), 0x390C);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x3910);
                }
            } else {
                StoreMotionParamsBoth_2609A8(self, 0x50, 0x39, 0x3E, 0, 0xF0);
                recA = EM_RES_REC(EM_RES(self), 0x380C);
                if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                    recB = EM_RES_REC(EM_RES(self), 0x3814);
                    if (self->unk744 != 0) {
                        ForwardAnimParamPairByIndex_27EA50(self->unk744, 0xF);
                    }
                } else {
                    recB = EM_RES_REC(EM_RES(self), 0x3810);
                    if (self->unk744 != 0) {
                        ForwardAnimParamPairByIndex_27EA50(self->unk744, 0x10);
                    }
                }
            }
            self->timerA = 0x1E;
            self->timer2 = 30.0f;
            break;
        case 0x22C:
        case 0x25A:
            StoreMotionParamsBoth_2609A8(self, 0x28, 0, 0x3E, -1, 0);
            recA = EM_RES_REC(EM_RES(self), 0x120C);
            recB = EM_RES_REC(EM_RES(self), 0x1210);
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                recB = EM_RES_REC(EM_RES(self), 0x1214);
            }
            self->timerA = 0x23;
            break;
        }
        func_002A8578(self, recA, recB, mode, 0.0f, sel, 0);
        if (fxKind_isSet(fxKind)) {
            InitRenderStruct_2A8608((cGameObj *)self, fxKind, fxNo, 0, fxMode, fxFollow);
        }
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        case 1:
        default:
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
        self->timerC = 0;
        self->timer = self->rot.y;
        self->step++;
        /* fallthrough */
    case 1:
        if (0.0f < self->timer2) {
            self->emFlags |= EMFLAG_RUSH;
            self->timer2 -= self->speedRate;
        }
        if (self->timerA != 0) {
            self->timerA--;
            from = self->pos; /* bound: &self->pos->x at the call is 5 words off */
            angle = Turn_dest(&from->x, self->timer, &Getplayer()->pos->x, self->speedRate * 0.19634955f);
            self->timer += angle;
            self->timer = Adjust_theta(self->timer);
            self->rot.y += angle;
            self->rot.y = Adjust_theta(self->rot.y);
        }
        if (moveMotion(self) != 0) {
            func_002705D8(self);
        }
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;
    }
    if (self->unk1864 == 0) {
        func_00260B30(self);
    }
    if (self->seqFlags & (GAMEOBJ_MOTION_END | GAMEOBJ_MOTION_LOOP)) {
        self->timerC = 1;
    }
    if (self->timerC != 0) {
        self->emFlags2 &= ~CEM00_FLAG2_ATTACKING;
    }
}
