/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 matched TU. */

extern void ReleaseField6ECByTag564_26B1E8(void *a0);

extern int irand(void);
extern int Obj0000_Get_Byte_17C3_NZ_2_276468(void *a0);
extern void Obj0000_Set_Bytes_2F4_2F7_2F5_2F6_27DCB8(void *a0, int a1);
extern void ForwardAnimParamPairByIndex_27EA50(int a0, int a1);
extern void func_002A8578(void *obj, int motA, int motB, int mode, float start, int sel, int keep);
extern int GetSeqSEBase(void *a0);
extern int cSnd_SeCall_2CBA48(void *a, int b, int c, void *d, int e, int f, int g, int h);
extern int moveMotion(void *a0);
extern void cObjBase_addNullSpeed_Rotation(void *a0, float a1);
extern void cObjBase_addNullSpeed(void *a0, float a1);
extern int SetEffect(int a0, int a1, void *a2, void *a3, int t0, unsigned int t1);

extern int SetEffectPos(int kind, int id, void *owner, const void *pos, float size, int handle);
extern float Adjust_theta(float f12);
extern unsigned char D_005FEE00[];
extern char D_005864F0[];

#include "godhand/vu0.h"

__attribute__((section(".text.cEm00_stepBlowDownLand")))
void cEm00_stepBlowDownLand(void *a0)
{
    unsigned char frame[0x20] __attribute__((aligned(16)));
    char *s2 = (char *)a0;
    int p1, p2;

    *(float *)(s2 + 0x54C) = 3.0f;
    *(int *)(s2 + 0x16D0) |= 0x10000;
    switch (*(unsigned char *)(s2 + 0x2F6)) {
    case 0: {
        int gb, w;
        *(int *)(s2 + 0x1710) = 0;
        ReleaseField6ECByTag564_26B1E8(s2);
        if (*(unsigned char *)(s2 + 0x2F7) != 0) {
            *(float *)(s2 + 0x5C4) = 0.195000008f;
        } else {
            *(float *)(s2 + 0x5C4) = 0.325000018f;
        }
        if (func_002740D8(s2) != 0) {
            if (irand() & 1) {
                *(char *)(s2 + 0x17C3) = 1;
            } else {
                *(char *)(s2 + 0x17C3) = 0;
            }
        }
        gb = Obj0000_Get_Byte_17C3_NZ_2_276468(s2) & 0xFFFF;
        w = *(int *)(s2 + 0x564) - 0x205;
        switch (w) {
        default:
        case 121:
            switch ((unsigned int)irand() % 5) {
            default:
            case 0:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x310) + b;
                    p2 = *(int *)(b + 0x314) + b;
                }
                break;
            case 1:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x318) + b;
                    p2 = *(int *)(b + 0x31C) + b;
                }
                break;
            case 2:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x320) + b;
                    p2 = *(int *)(b + 0x324) + b;
                }
                break;
            case 3:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x328) + b;
                    p2 = *(int *)(b + 0x32C) + b;
                }
                break;
            case 4:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x330) + b;
                    p2 = *(int *)(b + 0x334) + b;
                }
                break;
            }
            break;
        case 15: case 16:
            switch ((unsigned int)irand() % 3) {
            default:
            case 0:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1B68) + b;
                    p2 = *(int *)(b + 0x1B6C) + b;
                }
                break;
            case 1:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1B70) + b;
                    p2 = *(int *)(b + 0x1B74) + b;
                }
                break;
            case 2:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1B78) + b;
                    p2 = *(int *)(b + 0x1B7C) + b;
                }
                break;
            }
            break;
        case 81:
            switch ((unsigned int)irand() % 3) {
            default:
            case 0:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x2C04) + b;
                    p2 = *(int *)(b + 0x2C08) + b;
                }
                break;
            case 1:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x2C0C) + b;
                    p2 = *(int *)(b + 0x2C10) + b;
                }
                break;
            case 2:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x2C14) + b;
                    p2 = *(int *)(b + 0x2C18) + b;
                }
                break;
            }
            break;
        case 10: case 11: case 12: case 33: case 107: case 108: case 109: case 110:
        case 111:
            switch ((unsigned int)irand() % 5) {
            default:
            case 0:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0xED4) + b;
                    p2 = *(int *)(b + 0xED8) + b;
                }
                break;
            case 1:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0xEDC) + b;
                    p2 = *(int *)(b + 0xEE0) + b;
                }
                break;
            case 2:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0xEE4) + b;
                    p2 = *(int *)(b + 0xEE8) + b;
                }
                break;
            case 3:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0xEEC) + b;
                    p2 = *(int *)(b + 0xEF0) + b;
                }
                break;
            case 4:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0xEF4) + b;
                    p2 = *(int *)(b + 0xEF8) + b;
                }
                break;
            }
            break;
        case 5: case 6: case 7: case 8: case 9: case 19: case 64: case 65:
        case 66: case 74: case 75: case 76: case 115: case 116:
            switch ((unsigned int)irand() % 5) {
            default:
            case 0:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0xA94) + b;
                    p2 = *(int *)(b + 0xA98) + b;
                }
                break;
            case 1:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0xA9C) + b;
                    p2 = *(int *)(b + 0xAA0) + b;
                }
                break;
            case 2:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0xAA4) + b;
                    p2 = *(int *)(b + 0xAA8) + b;
                }
                break;
            case 3:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0xAAC) + b;
                    p2 = *(int *)(b + 0xAB0) + b;
                }
                break;
            case 4:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0xAB4) + b;
                    p2 = *(int *)(b + 0xAB8) + b;
                }
                break;
            }
            break;
        case 91:
            switch ((unsigned int)irand() % 3) {
            default:
            case 0:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x318C) + b;
                    p2 = *(int *)(b + 0x3190) + b;
                }
                break;
            case 1:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x3194) + b;
                    p2 = *(int *)(b + 0x3198) + b;
                }
                break;
            case 2:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x3194) + b;
                    p2 = *(int *)(b + 0x31A0) + b;
                }
                break;
            }
            break;
        case 95:
            switch ((unsigned int)irand() % 3) {
            default:
            case 0:
                {
                    int b = *(int *)(s2 + 0x304);
                    int q = *(int *)(s2 + 0x740);
                    p1 = *(int *)(b + 0x3368) + b;
                    p2 = *(int *)(b + 0x336C) + b;
                    if (q != 0) Obj0000_Set_Bytes_2F4_2F7_2F5_2F6_27DCB8((void *)q, 0);
                }
                break;
            case 1:
                {
                    int b = *(int *)(s2 + 0x304);
                    int q = *(int *)(s2 + 0x740);
                    p1 = *(int *)(b + 0x3370) + b;
                    p2 = *(int *)(b + 0x3374) + b;
                    if (q != 0) Obj0000_Set_Bytes_2F4_2F7_2F5_2F6_27DCB8((void *)q, 1);
                }
                break;
            case 2:
                {
                    int b = *(int *)(s2 + 0x304);
                    int q = *(int *)(s2 + 0x740);
                    p1 = *(int *)(b + 0x3378) + b;
                    p2 = *(int *)(b + 0x337C) + b;
                    if (q != 0) Obj0000_Set_Bytes_2F4_2F7_2F5_2F6_27DCB8((void *)q, 2);
                }
                break;
            }
            break;
        case 96:
            if ((*(int *)(s2 + 0x16D4) & 0x20000000) != 0) {
                switch ((unsigned int)irand() & 1) {
                default:
                case 0:
                    {
                        int b = *(int *)(s2 + 0x304);
                        p1 = *(int *)(b + 0x3790) + b;
                        p2 = *(int *)(b + 0x3794) + b;
                    }
                    break;
                case 1:
                    {
                        int b = *(int *)(s2 + 0x304);
                        p1 = *(int *)(b + 0x3798) + b;
                        p2 = *(int *)(b + 0x379C) + b;
                    }
                    break;
                }
            } else if ((irand() & 1) != 0) {
                int b = *(int *)(s2 + 0x304);
                int q = *(int *)(s2 + 0x744);
                p1 = *(int *)(b + 0x3780) + b;
                p2 = *(int *)(b + 0x3784) + b;
                if (q != 0) ForwardAnimParamPairByIndex_27EA50(q, 0x30);
            } else {
                int b = *(int *)(s2 + 0x304);
                int q = *(int *)(s2 + 0x744);
                p1 = *(int *)(b + 0x3788) + b;
                p2 = *(int *)(b + 0x378C) + b;
                if (q != 0) ForwardAnimParamPairByIndex_27EA50(q, 0x31);
            }
            break;
        case 0: case 1: case 2: case 3: case 31: case 60:
            switch ((unsigned int)irand() % 3) {
            default:
            case 0:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1738) + b;
                    p2 = *(int *)(b + 0x173C) + b;
                }
                break;
            case 1:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1740) + b;
                    p2 = *(int *)(b + 0x1744) + b;
                }
                break;
            case 2:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1748) + b;
                    p2 = *(int *)(b + 0x174C) + b;
                }
                break;
            }
            break;
        case 4: case 26:
            switch ((unsigned int)irand() % 3) {
            default:
            case 0:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1738) + b;
                    p2 = *(int *)(b + 0x173C) + b;
                }
                break;
            case 1:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1740) + b;
                    p2 = *(int *)(b + 0x1744) + b;
                }
                break;
            case 2:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1748) + b;
                    p2 = *(int *)(b + 0x174C) + b;
                }
                break;
            }
            break;
        case 27: case 28: case 29:
            switch ((unsigned int)irand() % 5) {
            default:
            case 0:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1D18) + b;
                    p2 = *(int *)(b + 0x1D1C) + b;
                }
                break;
            case 1:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1D20) + b;
                    p2 = *(int *)(b + 0x1D24) + b;
                }
                break;
            case 2:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1D28) + b;
                    p2 = *(int *)(b + 0x1D2C) + b;
                }
                break;
            case 3:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1D30) + b;
                    p2 = *(int *)(b + 0x1D34) + b;
                }
                break;
            case 4:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1D38) + b;
                    p2 = *(int *)(b + 0x1D3C) + b;
                }
                break;
            }
            break;
        case 30:
            switch ((unsigned int)irand() % 5) {
            default:
            case 0:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x2EBC) + b;
                    p2 = *(int *)(b + 0x2EC0) + b;
                }
                break;
            case 1:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x2EBC) + b;
                    p2 = *(int *)(b + 0x2EC0) + b;
                }
                break;
            case 2:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x2EBC) + b;
                    p2 = *(int *)(b + 0x2EC0) + b;
                }
                break;
            case 3:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x2EBC) + b;
                    p2 = *(int *)(b + 0x2EC0) + b;
                }
                break;
            case 4:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x2EBC) + b;
                    p2 = *(int *)(b + 0x2EC0) + b;
                }
                break;
            }
            break;
        case 21: case 22: case 23: case 24: case 25: case 32: case 39: case 40:
        case 41: case 42: case 67: case 68: case 71: case 72: case 73: case 77:
        case 85:
            switch ((unsigned int)irand() % 5) {
            default:
            case 0:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1300) + b;
                    p2 = *(int *)(b + 0x1304) + b;
                }
                break;
            case 1:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1308) + b;
                    p2 = *(int *)(b + 0x130C) + b;
                }
                break;
            case 2:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1310) + b;
                    p2 = *(int *)(b + 0x1314) + b;
                }
                break;
            case 3:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1318) + b;
                    p2 = *(int *)(b + 0x131C) + b;
                }
                break;
            case 4:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x1320) + b;
                    p2 = *(int *)(b + 0x1324) + b;
                }
                break;
            }
            break;
        case 112: case 113:
            switch ((unsigned int)irand() % 3) {
            default:
            case 0:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x23C0) + b;
                    p2 = *(int *)(b + 0x23C4) + b;
                }
                break;
            case 1:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x23C8) + b;
                    p2 = *(int *)(b + 0x23CC) + b;
                }
                break;
            case 2:
                {
                    int b = *(int *)(s2 + 0x304);
                    p1 = *(int *)(b + 0x23D0) + b;
                    p2 = *(int *)(b + 0x23D4) + b;
                }
                break;
            }
            break;
        }
        if (*(unsigned char *)(s2 + 0x2F7) != 0) {
            func_002A8578(s2, p1, p2, 2, 0.0f, gb, 0);
        } else {
            func_002A8578(s2, p1, p2, 5, 0.0f, gb, 0);
        }
        cSnd_SeCall_2CBA48(&D_005FEE00, 1,
                           (short)GetSeqSEBase(s2),
                           s2, 0, 0, 0, 0);
        if (*(unsigned char *)(s2 + 0x2F7) != 0) {
            *(float *)(s2 + 0x600) = 7.0f;
        } else {
            *(float *)(s2 + 0x600) = 15.0f;
        }
        {
            unsigned char t = *(unsigned char *)(s2 + 0x17C1);
            if (t == 0) {
                if (!(t < *(short *)(s2 + 0x548))) {
                    *(unsigned short *)(s2 + 0x54A) = *(unsigned short *)(s2 + 0x548);
                } else {
                    *(short *)(s2 + 0x54A) = 0;
                }
            }
        }
        *(unsigned char *)(s2 + 0x2F6) += 1;
    }
    case 1: {
        float one;
        if (*(unsigned char *)(s2 + 0x2F7) == 0) {
            char *q = *(char **)(s2 + 0xF0);
            *(float *)(q + 4) = *(float *)(q + 4)
                              + *(float *)(s2 + 0x5C4) * *(float *)(s2 + 0x5A8);
            if (*(float *)(s2 + 0x5C4) <= 0.0f) {
                *(float *)(s2 + 0x5C4) = *(float *)(s2 + 0x5C4)
                    - *(float *)(s2 + 0x5A8) * 0.00780000025f;
            } else {
                *(float *)(s2 + 0x5C4) = *(float *)(s2 + 0x5C4)
                    - *(float *)(s2 + 0x5A8) * 0.0130000003f;
            }
        }
        one = 1.0f;
        moveMotion(s2);
        cObjBase_addNullSpeed_Rotation(s2, one);
        cObjBase_addNullSpeed(s2, one);
        if (*(unsigned char *)(s2 + 0x2F7) != 0) {
            if (one <= *(float *)(s2 + 0x5A8)) {
                int k1 = 1, k4 = 4, k2 = 2;
                *(unsigned char *)(s2 + 0x2F4) = k1;
                *(unsigned char *)(s2 + 0x2F7) = k2;
                *(unsigned char *)(s2 + 0x2F5) = k4;
                goto zero2F6;
            }
        } else {
            if (one <= *(float *)(s2 + 0x5A8)) {
                *(unsigned char *)(s2 + 0x2F6) = 2;
            }
        }
        break;
    }
    case 2: {
        SetEffect(0x58, 0xA, s2, 0, -1, 0xFFFFFFFFu);
        if (func_00292F18(&D_005864F0) != 0) {
            SetEffect(0x58, 0x3E, s2, 0, -1, 0xFFFFFFFFu);
        }
        *(int *)(s2 + 0x5F4) = 0x2D;
        if ((*(int *)(s2 + 0x16D4) & 0x100000) != 0) {
            if (*(short *)(s2 + 0x54A) <= 0) {
                *(int *)(s2 + 0x5F4) = 0xA;
            }
        }
        *(int *)(s2 + 0x5F8) = 5;
        *(int *)(s2 + 0x5FC) = 0xA;
        *(int *)(s2 + 0x600) = (unsigned int)irand() % 3;
        *(unsigned char *)(s2 + 0x2F6) += 1;
    }
    case 3: {
        if (*(int *)(s2 + 0x5F4) != 0) {
            *(int *)(s2 + 0x5F4) -= 1;
        } else {
            if ((*(int *)(s2 + 0x16D4) & 0x100000) != 0
                && *(short *)(s2 + 0x54A) <= 0) {
                *(unsigned char *)(s2 + 0x2F7) = 0;
                *(unsigned char *)(s2 + 0x2F4) = 2;
                *(unsigned char *)(s2 + 0x2F5) = 2;
                goto zero2F6;
            }
            *(unsigned char *)(s2 + 0x2F4) = 1;
            *(unsigned char *)(s2 + 0x2F5) = 8;
            *(unsigned char *)(s2 + 0x2F6) = 0;
            *(unsigned char *)(s2 + 0x2F7) = 0;
        }
        if (*(int *)(s2 + 0x5F8) != 0) {
            *(int *)(s2 + 0x5F8) -= 1;
            if (*(int *)(s2 + 0x5F8) == 0) {
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x129, s2, 0, 0, 0, 0);
                cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x12A, s2, 0, 0, 0, 0);
            }
        }
        if (*(int *)(s2 + 0x5FC) != 0) {
            *(int *)(s2 + 0x5FC) -= 1;
        } else {
            int obj;
            unsigned int b;
            if (((*(int *)frame = b = *(unsigned char *)(s2 + 0x2B4)), (0 < b))) {
                obj = *(int *)(*(int *)(s2 + 0x278));
            } else {
                obj = 0;
            }
            if (obj != 0) {
                *(float *)(obj + 0x108) = *(float *)(obj + 0x108) + 1.39626336f;
                *(float *)(obj + 0x108) = Adjust_theta(*(float *)(obj + 0x108));
            }
        }
        break;
    }
    case 4: {
        int obj;
        unsigned int b;
        VU0_LQC2_SQC2_MEM(4, frame + 0x10, *(char **)(s2 + 0xF0));
        b = *(unsigned char *)(s2 + 0x2B4);
        if (((*(int *)frame = b), (0 < b))) {
            obj = *(int *)(*(int *)(s2 + 0x278));
        } else {
            obj = 0;
        }
        if (obj != 0) {
            float *e = *(float **)(obj + 0xF0);
            float *d = (float *)(frame + 0x10);
            if (d != e) {
                *(float *)(frame + 0x10) = e[0];
                *(float *)(frame + 0x14) = e[1];
                *(float *)(frame + 0x18) = e[2];
            }
        }
        *(float *)(frame + 0x14) = *(float *)(frame + 0x14) + 0.100000001f;
        SetEffectPos(0, 0x30, 0, frame + 0x10, 1.0f, -1);
        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x112, s2, 0, 0, 0, 0);
        *(int *)(s2 + 0x5F4) = 0xF;
        *(unsigned char *)(s2 + 0x2F6) += 1;
    }
    case 5: {
        if (*(int *)(s2 + 0x5F4) != 0) {
            *(int *)(s2 + 0x5F4) -= 1;
        } else {
            *(unsigned char *)(s2 + 0x2F4) = 1;
            *(unsigned char *)(s2 + 0x2F5) = 8;
            *(unsigned char *)(s2 + 0x2F7) = 0;
            goto zero2F6;
        }
        break;
    }
    }
    return;
zero2F6:
    *(unsigned char *)(s2 + 0x2F6) = 0;
}
