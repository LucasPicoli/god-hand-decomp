/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136. */
#include "godhand/cGameObj.h"
#include "godhand/cEm00.h"
#include "godhand/cSnd.h"
#include "godhand/motion.h"
#include "godhand/cCollisionSolid.h"


extern int irand(void);
extern int Obj0000_Get_Byte_17C3_NZ_2_276468(void *a0);
extern int GetSeqSEBase(void *a0);
extern int moveMotion(void *a0);
extern void func_00274FE8(void *a0);

#define SEL(hi, lo)                                                            \
    if ((*(unsigned short *)(s1 + 0x3AC) & 0x200) != 0) {                      \
        int b_ = *(int *)(s1 + 0x304);                                         \
        s3 = *(int *)(b_ + (hi)) + b_;                                         \
        s2 = *(int *)(b_ + (hi) + 4) + b_;                                     \
    } else {                                                                   \
        int b_ = *(int *)(s1 + 0x304);                                         \
        s3 = *(int *)(b_ + (lo)) + b_;                                         \
        s2 = *(int *)(b_ + (lo) + 4) + b_;                                     \
    }

/* cEm00 phase step on the step byte (0x2F6): picks a motion pair by emNo,
 * plays it with a sound, then waits for the motion or the 0x600 timer and
 * moves to the down or the up step. Raw offsets as in the sibling
 * func_00258D80 (src/cod/00258d80.c). */
__attribute__((section(".text.cEm00_stepDownRecover")))
void cEm00_stepDownRecover(char *s1)
{
    int b;
    int s2, s3, s4;
    float t;

    switch (*(unsigned char *)(s1 + 0x2F6)) {
    case 0:
        if (func_002740D8(s1) != 0) {
            if ((irand() & 1) != 0)
                *(char *)(s1 + 0x17C3) = 1;
            else
                *(char *)(s1 + 0x17C3) = 0;
        }
        s4 = Obj0000_Get_Byte_17C3_NZ_2_276468(s1) & 0xFFFF;
        switch (*(int *)(s1 + 0x564)) {
        default:
            SEL(0x608, 0x610)
            break;
        case 0x20A: case 0x20B: case 0x20C: case 0x20D: case 0x20E:
        case 0x218: case 0x245: case 0x246: case 0x247: case 0x24F:
        case 0x278: case 0x279:
            SEL(0xB1C, 0xB24)
            break;
        case 0x250: case 0x251:
            SEL(0xB1C, 0xB24)
            cSnd_SeCall_2CBA48(&D_005FEE00, 1,
                               (short)(GetSeqSEBase(s1) + 0x23),
                               (struct cObj *)s1, 0, 0, 0, 0);
            break;
        case 0x260:
            SEL(0xB1C, 0xB24)
            break;
        case 0x264:
            SEL(0x326C, 0x326C)
            break;
        case 0x265:
            SEL(0x3818, 0x3818)
            break;
        case 0x205: case 0x206: case 0x207: case 0x208: case 0x224:
        case 0x241:
            SEL(0x1798, 0x17A0)
            break;
        case 0x209: case 0x21F:
            SEL(0x1798, 0x17A0)
            break;
        case 0x20F: case 0x210: case 0x211: case 0x226: case 0x270:
        case 0x271: case 0x272: case 0x273: case 0x274:
            SEL(0xF44, 0xF4C)
            break;
        case 0x220: case 0x221: case 0x222:
            SEL(0x608, 0x610)
            break;
        case 0x223:
            if ((*(unsigned short *)(s1 + 0x3AC) & 8) != 0) {
                SEL(0x2E74, 0x2E74)
            } else {
                b = *(int *)(s1 + 0x304);
                s3 = *(int *)(b + 0x2E6C) + b;
                s2 = *(int *)(b + 0x2E70) + b;
            }
            break;
        case 0x21A: case 0x21B: case 0x21C: case 0x21D: case 0x21E:
        case 0x225: case 0x22C: case 0x22D: case 0x22E: case 0x22F:
        case 0x248: case 0x249: case 0x24C: case 0x24D: case 0x24E:
        case 0x252: case 0x25A:
            SEL(0x1370, 0x1378)
            break;
        }
        func_002A8578(s1, s3, s2, 3, 0.0f, s4, 0);
        *(char *)(s1 + 0x1866) = *(unsigned char *)(s1 + 0x1866) + 1;
        cSnd_SeCall_2CBA48(&D_005FEE00, 1,
                           (short)GetSeqSEBase(s1), (struct cObj *)s1, 0, 0,
                           0, 0);
        *(char *)(s1 + 0x2F6) = *(unsigned char *)(s1 + 0x2F6) + 1;
    case 1:
        cCollisionSolidManage_SetActive(&D_00462FC0, (struct cGameObj *)s1, 0);
        if (*(unsigned char *)(s1 + 0x2F7) != 0) {
            cCollisionSolidManage_SetActive(&D_00462FC0, (struct cGameObj *)s1, 0);
            *(int *)(s1 + 0x16D0) |= 0x20000;
            *(float *)(s1 + 0x54C) = 3.0f;
            t = *(float *)(s1 + 0x114) - 0.300000012f;
            *(float *)(s1 + 0x114) = t;
            if (t <= 0.300000012f)
                *(float *)(s1 + 0x114) = 0.300000012f;
        }
        *(short *)(s1 + 0x434) = *(unsigned short *)(s1 + 0x434) | 8;
        if (moveMotion(s1) != 0) {
            if (*(short *)(s1 + 0x54A) <= 0) {
                if (*(unsigned char *)(s1 + 0x2F7) != 0) {
                    *(char *)(s1 + 0x2F6) = 2;
                    break;
                }
                if ((*(int *)(s1 + 0x1644) & 0x800000) != 0) {
                    *(char *)(s1 + 0x2F4) = 2;
                    *(char *)(s1 + 0x2F5) = 3;
                    *(char *)(s1 + 0x2F6) = 0;
                    *(char *)(s1 + 0x2F7) = 0;
                } else {
                    func_0025FE30((cEm00 *)s1, 0x1000000, 0);
                    *(char *)(s1 + 0x2F4) = 2;
                    *(char *)(s1 + 0x2F5) = 2;
                    *(char *)(s1 + 0x2F6) = 0;
                    *(char *)(s1 + 0x2F7) = 0;
                }
            } else {
                func_00274FE8(s1);
            }
        }
        break;
    case 2:
        *(float *)(s1 + 0x600) = 75.0f;
        *(char *)(s1 + 0x2F6) = *(unsigned char *)(s1 + 0x2F6) + 1;
    case 3:
        cCollisionSolidManage_SetActive(&D_00462FC0, (struct cGameObj *)s1, 0);
        *(int *)(s1 + 0x16D0) |= 0x20000;
        *(float *)(s1 + 0x54C) = 3.0f;
        *(short *)(s1 + 0x434) = *(unsigned short *)(s1 + 0x434) | 8;
        moveMotion(s1);
        *(float *)(s1 + 0x600) -= *(float *)(s1 + 0x5A8);
        if (*(float *)(s1 + 0x600) <= 0.0f) {
            if ((*(int *)(s1 + 0x1644) & 0x800000) != 0) {
                *(char *)(s1 + 0x2F4) = 2;
                *(char *)(s1 + 0x2F5) = 3;
                *(char *)(s1 + 0x2F6) = 0;
                *(char *)(s1 + 0x2F7) = 0;
            } else {
                func_0025FE30((cEm00 *)s1, 0x1000000, 0);
                *(char *)(s1 + 0x2F4) = 2;
                *(char *)(s1 + 0x2F5) = 2;
                *(char *)(s1 + 0x2F6) = 0;
                *(char *)(s1 + 0x2F7) = 0;
            }
        }
        break;
    }
}
