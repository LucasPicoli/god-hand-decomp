/* sn-2.95.3-136 matched TU. */

/* cEm00_stepLevelAttack: an enemy attack step machine. Step 0 picks the attack motion by emNo
 * and fires its effect, step 2 picks the motion record by game level (0x95C plus
 * 0x960, 0x964 or 0x968) and arms the 0x5D0..0x5D8 limits, step 3 turns to the
 * player. The motion records stay raw reads off the 0x304 pack, as in the
 * landed siblings. */
extern int Obj0000_Get_Byte_17C3_NZ_2_276468(void *a0);
extern int cCoreSave_getGameLevel(void *a0);
extern void func_0027DD10(void *a0, float f);
extern int func_00275888(void *a0, float f);
extern void *Getplayer(void);
extern float Turn_dest(void *a0, void *a1, float f12, float f13);
extern int moveMotion(void *a0);
extern int cEmManage_CkPlSorry(void *a0);
extern int cEmManage_CkPlCatched(void *a0);
extern unsigned int irand(void);
extern void func_002705D8(void *a0);
extern void func_00262750(void *a0, int a1);
extern void cObjBase_addNullSpeed_Rotation(void *a0, float a1);
extern void cObjBase_addNullSpeed(void *a0, float a1);
extern int D_00569B70;
extern char D_005864F0[];

#include "godhand/cEm00.h"
#include "godhand/motion.h"
#include "godhand/vu0.h"

typedef struct {
    float f00;          /* 0x00 */
    float f04;          /* 0x04 */
    float f08;          /* 0x08 */
    float f0C;          /* 0x0C */
    char q10[0x10];     /* 0x10 sqc2 */
    char q20[0x10];     /* 0x20 sqc2 */
    float f30;          /* 0x30 */
    float f34;          /* 0x34 */
    float f38;          /* 0x38 */
    float f3C;          /* 0x3C */
    float f40;          /* 0x40 */
    int i44;            /* 0x44 */
    int i48;            /* 0x48 */
    signed char b4C;    /* 0x4C */
    signed char b4D;    /* 0x4D */
    signed char b4E;    /* 0x4E */
    unsigned char b4F;  /* 0x4F */
    int i50;            /* 0x50 */
    char pad54[0xC];    /* 0x54 */
    char q60[0x10];     /* 0x60 sqc2 */
    short h70;          /* 0x70 */
    short h72;          /* 0x72 */
    signed char b74;    /* 0x74 */
    char pad75[3];      /* 0x75 */
    int i78;            /* 0x78 */
} S;

__attribute__((section(".text.cEm00_stepLevelAttack")))
void cEm00_stepLevelAttack(cEm00 *self)
{
    char *s1 = (char *)self;
    S s;
    int s2, s0, gb;
    char *b1, *b2, *b3, *b4, *b5, *b6, *b7, *b8, *b9, *b10, *b11, *b12, *b13;
    char *p;
    float t, one, fa, t2;
    char *bb, *pa;
    int xa, ya;

    s.f00 = 1.0f;
    s.f04 = 1.0f;
    s.f08 = 1.0f;
    s.f0C = 1.0f;
    VU0_SQC2_VF0(&s, 0x10);
    VU0_SQC2_VF0(&s, 0x20);
    {
        float *q = &s.f30;
        s.f30 = 1.0f;
        q[1] = 1.0f;
        q[2] = 1.0f;
        q[3] = 1.0f;
    }
    s.f40 = 1.0f;
    s.b4C = -1;
    s.b4F = 0xFF;
    s.i44 = 0;
    s.i48 = 0;
    s.b4D = 0;
    s.b4E = 0;
    s.i50 = 0;
    VU0_SQC2_VF0(&s, 0x60);
    self->unk186A = 2;
    self->emFlags2 |= 0x400;
    s.h70 = 0;
    s.f40 = self->scale.y;
    self->emFlags2 += 1; self->emFlags2 -= 1;
    s.h72 = 0;
    s.b74 = 0;
    s.i78 = 0;
    CheckSlotsShort2FEAndSetByte1864_262A10(self);
    switch (self->step) {
    case 0:
        self->unk1864 = 0;
        gb = Obj0000_Get_Byte_17C3_NZ_2_276468(self) & 0xFFFF;
        switch (self->emNo) {
        default:
            StoreMotionParamsBoth_2609A8(self, 0x28, 0xA, 0x42, 0, 0xF5);
            b1 = *(char **)(s1 + 0x304);
            s2 = *(int *)(b1 + 0x950) + (int)b1;
            s0 = *(int *)(b1 + 0x954) + (int)b1;
            if ((unsigned int)(self->emNo - 0x250) < 2) {
                s0 = *(int *)(b1 + 0x958) + (int)b1;
            }
            func_002A8578(self, s2, s0, 0xA, 0.0f, gb, 0);
            SetEffect(0x58, 0x1A, s1, &s, -1, 0xFFFFFFFF);
            break;
        case 0x260:
            StoreMotionParamsBoth_2609A8(self, 0x3C, 0x32, 0x43, 0, 0xF5);
            b2 = *(char **)(s1 + 0x304);
            func_002A8578(self, *(int *)(b2 + 0x3104) + (int)b2, *(int *)(b2 + 0x3108) + (int)b2,
                          0xA, 0.0f, gb, 0);
            break;
        case 0x264:
            StoreMotionParamsBoth_2609A8(self, 0x6E, 0x33, 0x43, 0, 0xF5);
            b3 = *(char **)(s1 + 0x304);
            s2 = *(int *)(b3 + 0x3298) + (int)b3;
            s0 = *(int *)(b3 + 0x329C) + (int)b3;
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                b4 = *(char **)(s1 + 0x304);
                s0 = *(int *)(b4 + 0x32A0) + (int)b4;
            }
            func_002A8578(self, s2, s0, 0xA, 0.0f, gb, 0);
            if (self->subA != 0) {
                func_0027DD10(*(void **)(s1 + 0x740), 90.0f);
            }
            break;
        }
        self->timerC = 0;
        self->step += 1;
        /* fallthrough */
    case 1:
        p = (char *)Getplayer();
        cGameObj_SetTgtTurn(s1, *(int *)(p + 0xF0), self->speedRate * 0.0981747732f);
        if (moveMotion(self) != 0) {
            self->step += 1;
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation(self, one);
        cObjBase_addNullSpeed(self, one);
        break;
    case 2:
        gb = Obj0000_Get_Byte_17C3_NZ_2_276468(self) & 0xFFFF;
        switch (self->emNo) {
        default:
            switch (cCoreSave_getGameLevel(&D_00569B70)) {
            case 1: case 2: default:
            {
                char *b = *(char **)(s1 + 0x304);

                s2 = *(int *)(b + 0x95C) + (int)b;
                s0 = *(int *)(b + 0x960) + (int)b;
                pa = b;
            }
                break;
            case 3: case 4:
            {
                char *b = *(char **)(s1 + 0x304);

                s2 = *(int *)(b + 0x95C) + (int)b;
                s0 = *(int *)(b + 0x964) + (int)b;
                pa = b;
            }
                break;
            case 5:
            {
                char *b = *(char **)(s1 + 0x304);

                s2 = *(int *)(b + 0x95C) + (int)b;
                s0 = *(int *)(b + 0x968) + (int)b;
                pa = b;
            }
                break;
            }
            if ((unsigned int)(self->emNo - 0x250) < 2) {
                s2 = *(int *)(pa + 0x95C) + (int)pa;
                s0 = *(int *)(pa + 0x968) + (int)pa;
            }
            break;
        case 0x260:
            b8 = *(char **)(s1 + 0x304);
            s2 = *(int *)(b8 + 0x310C) + (int)b8;
            s0 = *(int *)(b8 + 0x3110) + (int)b8;
            break;
        case 0x264:
            b9 = *(char **)(s1 + 0x304);
            s2 = *(int *)(b9 + 0x32A4) + (int)b9;
            s0 = *(int *)(b9 + 0x32A8) + (int)b9;
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                b10 = *(char **)(s1 + 0x304);
                s0 = *(int *)(b10 + 0x32AC) + (int)b10;
            }
            break;
        }
        func_002A8578(self, s2, s0, 3, 0.0f, gb, 0);
        self->timerA = 8;
        self->timerB = 0;
        self->posB.x = 99999.8984f;
        self->posB.y = 99999.8984f;
        self->posB.z = 99999.8984f;
        self->step += 1;
        /* fallthrough */
    case 3:
        p = *(char **)(s1 + 0xF0);
        t = Turn_dest(p, *(void **)((char *)Getplayer() + 0xF0), self->rot.y, 3.14159274f);
        t2 = t;
        if (t < 0.0f) {
            t2 = -t;
        }
        t = t2;
        if (self->emNo != 0x260) {
            if (t < 0.52359879f) {
                if (16.0f < self->playerDist) {
                    switch (cCoreSave_getGameLevel(&D_00569B70)) {
                    case 1: default:
                        t = 0.0122718466f;
                        break;
                    case 2:
                        t = 0.0245436933f;
                        break;
                    case 3:
                        t = 0.0490873866f;
                        break;
                    case 4: case 5:
                        t = 0.0981747732f;
                        break;
                    }
                    cGameObj_SetTgtTurn(s1, *(int *)((char *)Getplayer() + 0xF0),
                                        t * self->speedRate);
                }
            }
        } else {
            if (t < 0.52359879f) {
                if (16.0f < self->playerDist) {
                    switch (cCoreSave_getGameLevel(&D_00569B70)) {
                    case 1: default:
                        t = 0.0245436933f;
                        break;
                    case 2:
                        t = 0.0490873866f;
                        break;
                    case 3:
                        t = 0.0981747732f;
                        break;
                    case 4: case 5:
                        t = 0.196349546f;
                        break;
                    }
                    cGameObj_SetTgtTurn(s1, *(int *)((char *)Getplayer() + 0xF0),
                                        t * self->speedRate);
                }
            }
        }
        if (self->playerDist < 16.0f) {
            if (self->timerA >= 3) {
                self->timerA = 2;
            }
        }
        if (*(int *)(*(char **)(s1 + 0x670) + 0x34) != 0) {
            self->step = 4;
        }
        if (cEmManage_CkPlSorry(D_005864F0) != 0 || cEmManage_CkPlCatched(D_005864F0) != 0) {
            self->step = 4;
        }
        if (moveMotion(self) != 0) {
            self->timerA = self->timerA - 1;
            if (self->timerA <= 0) {
                self->step = 4;
            }
            if (self->timerA < 4) {
                if (self->emNo == 0x20A || self->emNo == 0x245) {
                    if (irand() % 3 == 0) {
                        self->stepArg = 1;
                        self->phase = 0x66;
                        self->mode = 0;
                        self->step = 0;
                        self->stepArg += 1; self->stepArg -= 1;
                        return;
                    }
                }
            }
        }
        if (self->emNo == 0x260) {
            self->nullSpeed.z = self->speedRate * 0.300000012f;
            if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
                self->nullSpeed.z = self->speedRate * 0.5f;
            }
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation(self, one);
        cObjBase_addNullSpeed(self, one);
        switch (self->emNo) {
        default:
            fa = 2.0f;
            break;
        case 0x260:
            fa = 3.0f;
            break;
        case 0x264:
            fa = 5.0f;
            break;
        }
        if (func_00275888(self, fa) != 0) {
            self->step = 4;
        }
        func_00262750(self, 1);
        break;
    case 4:
        gb = Obj0000_Get_Byte_17C3_NZ_2_276468(self) & 0xFFFF;
        switch (self->emNo) {
        default:
            b11 = *(char **)(s1 + 0x304);
            s2 = *(int *)(b11 + 0x96C) + (int)b11;
            s0 = *(int *)(b11 + 0x970) + (int)b11;
            SetEffect(0x58, 0x1C, s1, &s, -1, 0xFFFFFFFF);
            break;
        case 0x260:
            b12 = *(char **)(s1 + 0x304);
            s2 = *(int *)(b12 + 0x3114) + (int)b12;
            s0 = *(int *)(b12 + 0x3118) + (int)b12;
            break;
        case 0x264:
            b13 = *(char **)(s1 + 0x304);
            s2 = *(int *)(b13 + 0x32B0) + (int)b13;
            s0 = *(int *)(b13 + 0x32B4) + (int)b13;
            if (self->subA != 0) {
                func_0027DD10(*(void **)(s1 + 0x740), 2.0f);
            }
            break;
        }
        func_002A8578(self, s2, s0, 3, 0.0f, gb, 0);
        self->timerA = 5;
        self->step += 1;
        /* fallthrough */
    case 5:
        if (moveMotion(self) != 0) {
            func_002705D8(self);
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation(self, one);
        cObjBase_addNullSpeed(self, one);
        break;
    }
    func_00260B30(self);
    if (self->seqFlags & 3) {
        self->unk16F8 = 10;
        self->emFlags |= 0x1000;
        self->timerC = 1;
    }
    if (self->timerC != 0) {
        self->emFlags2 &= 0xFFFFFBFF;
    }
}
