/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/cObjBase.h"
#include "godhand/cObj.h"
#include "godhand/cOmSub.h"

extern float fRand1_1(void);
extern void cDamageUnit_SetDamageCollFlashActive(void *a0, int a1, short a2);
extern void cOmSub_setReverse(void *a0, int a1);
extern void func_001B7EE0(void *a0, float f12);






__attribute__((section(".text.func_00194D10")))
void func_00194D10(void *a0)
{
    cObj *s0 = a0;
    unsigned char frame[0x20] __attribute__((aligned(16)));
    int b1, b2, b3, b4, b5, b6, b7;
    int i1, i2, i3, i4, i5, i6, i7;
    unsigned char ok1, ok2, ok3, ok4, ok5, ok6, ok7;

    switch (s0->step) {
    case 0: {
        int obj;
        i1 = 2;
        ok1 = ((*(int *)frame = b1 = s0->partNum), (i1 < b1));
        if (ok1) obj = *(int *)(*(int *)((char *)s0 + 0x278) + i1 * 4); else obj = 0;
        if (obj != 0) {
            int obj2;
            i2 = 2;
        ok2 = ((*(int *)frame = b2 = s0->partNum), (i2 < b2));
            if (ok2) obj2 = *(int *)(*(int *)((char *)s0 + 0x278) + i2 * 4); else obj2 = 0;
            *(float *)((char *)s0 + 0xB08) = *(float *)(*(int *)(obj2 + 0xD0) + 4);
        }
        *(short *)((char *)s0 + 0xAF0) = 0x1E;
        s0->step = 1;
        *(unsigned char *)((char *)s0 + 0xAF3) = 0;
        s0->stepArg = 0;
    }
    /* fallthrough */
    case 1: {
        int obj;
        int t;
        i3 = 2;
        ok3 = ((*(int *)frame = b3 = s0->partNum), (i3 < b3));
        if (ok3) obj = *(int *)(*(int *)((char *)s0 + 0x278) + i3 * 4); else obj = 0;
        if (obj != 0) {
            int s1;
            float d;
            i4 = 2;
        ok4 = ((*(int *)frame = b4 = s0->partNum), (i4 < b4));
            if (ok4) s1 = *(int *)(*(int *)((char *)s0 + 0x278) + i4 * 4); else s1 = 0;
            d = fRand1_1() * 0.05f;
            *(float *)(*(int *)(s1 + 0xD0) + 4) = *(float *)((char *)s0 + 0xB08) + d;
        }
        t = *(unsigned short *)((char *)s0 + 0xAF0) - 1;
        *(short *)((char *)s0 + 0xAF0) = t;
        if ((short)t >= 0)
            break;
        i5 = 2;
        ok5 = ((*(int *)frame = b5 = s0->partNum), (i5 < b5));
        if (ok5) obj = *(int *)(*(int *)((char *)s0 + 0x278) + i5 * 4); else obj = 0;
        *(float *)(*(int *)(obj + 0xD0) + 4) = *(float *)((char *)s0 + 0xB08);
        cDamageUnit_SetDamageCollFlashActive(*(void **)((char *)s0 + 0x608), 1, 7);
        {
            float *q = (float *)(frame + 0x10);
            *(int *)(frame + 0x10) = 0;
            q[1] = -2.2699999f;
            *(int *)(frame + 0x18) = 0;
            q[3] = 1.0f;
            /* casts: the move record is at 0x990, q points at a cVec */
            cOmSub_initMove1_pos((cOmSub *)((char *)s0 + 0x990), s0, 2, 7, (cVec *)q, 0.2f,
                                 0.0f);
        }
        *(unsigned char *)((char *)s0 + 0xAF3) = 1;
        s0->step = 2;
        s0->stepArg = 0;
        break;
    }
    case 2: {
        cOmBase *t1;
        /* cast: the move record is at 0x990 */
        if (cOmSub_move((cOmSub *)((char *)s0 + 0x990)) != 0)
            break;
        SetEffect(0x177, 1, a0, 0, -1, EFFECT_FOLLOW_OWNER);
        i6 = 1;
        ok6 = ((*(int *)frame = b6 = s0->partNum), (i6 < b6));
        if (ok6) t1 = (*(cOmBase ***)((char *)s0 + 0x278))[i6]; else t1 = 0;
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0xB6, a0, 0, (cParts *)t1, 0, 0);
        *(short *)((char *)s0 + 0xAF0) = 0x3C;
        s0->step = 3;
        s0->stepArg = 0;
        break;
    }
    case 3: {
        cOmBase *t1;
        int t = *(unsigned short *)((char *)s0 + 0xAF0) - 1;
        *(short *)((char *)s0 + 0xAF0) = t;
        if ((short)t >= 0)
            break;
        {
            char *q = (char *)s0 + 0x990;
            *(float *)(q + 0x30) = 30.0f;
            cOmSub_setReverse(q, 1);
        }
        i7 = 1;
        ok7 = ((*(int *)frame = b7 = s0->partNum), (i7 < b7));
        if (ok7) t1 = (*(cOmBase ***)((char *)s0 + 0x278))[i7]; else t1 = 0;
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0xB7, a0, 0, (cParts *)t1, 0, 0);
        s0->stepArg = 0;
        s0->step = 4;
        break;
    }
    case 4:
        /* cast: the move record is at 0x990 */
        if (cOmSub_move((cOmSub *)((char *)s0 + 0x990)) != 0)
            break;
        *(unsigned char *)((char *)s0 + 0xAF3) = 0;
        s0->step = 5;
        s0->stepArg = 0;
        break;
    case 5:
        s0->step = 0;
        s0->phase = *(unsigned char *)((char *)s0 + 0xAF2);
        s0->stepArg = 0;
        break;
    default:
        break;
    }
    if (*(unsigned char *)((char *)s0 + 0xAF3) == 1)
        func_001B7EE0(s0, 2.3f);
}
