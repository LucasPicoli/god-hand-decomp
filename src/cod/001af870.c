/* sn-2.95.3-136 matched TU. */

#include "godhand/cSnd.h"
#include "godhand/effectPos.h"
#include "godhand/mtx.h"
#include "godhand/vu0.h"
extern void func_00188798(void *a0);
extern void SetField5B0Bit2ClearBit8_1B7908(void *a0);
extern void cDamageUnit_SetDamageCollFlashActive(void *a0, int a1, int a2);
extern int GetField_54_173900(void *a0);
extern float cEmManage_GetSpeedRate(void *a0);
extern void MtxMulScaleVec(void *a0, void *a1, void *a2);
extern int MtxCopy();
#include "godhand/objField.h"
#include "godhand/cOmBase.h"
#include "godhand/angle.h"
extern char D_005864F0[];
extern void cGameObj_pickDropItem(void *a0);
extern void SwitchToSecondPose(void *a0);
extern void cSnd_SeStop(void *a0, int a1);

__attribute__((section(".text.func_001AF870")))
void func_001AF870(void *a0)
{
    struct {
        cVec pos;       /* 0x00 the effect position */
        cVec q10;       /* 0x10 */
        cVec q20;       /* 0x20 */
        float mtx[16];  /* 0x30 */
    } buf __attribute__((aligned(16)));
    cOmBase *s1 = a0;
    cVtEnt *vt;
    int i;
    int one1;
    float lim;
    char *e, *e10, *e20, *e30, *e40;
    float *m1, *m2, *m3, *m4;
    cVec *q20v, *q10v;
    float rate;

    switch (s1->phase) {
    case 0: {
        float *r;
        VU0_SQC2_VF0(&buf.pos, 0x0);
        vt = s1->vtable;
        r = ((float *(*)(void *))vt[0x10].pfn)((char *)s1 + vt[0x10].delta);
        if (&buf.pos.x != r) {
            buf.pos.x = r[0];
            buf.pos.y = r[1];
            buf.pos.z = r[2];
        }
        SetEffectPos(0, 0xCC, 0, &buf.pos, 1.0f, -1);
        if (*(int *)((char *)s1 + 0xAF4) != 0) {
            cSnd_SeStop(&D_005FEE00, *(int *)((char *)s1 + 0xAF4));
            *(int *)((char *)s1 + 0xAF4) = 0;
        }
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0x56, a0, 0, 0, 0, 0);
        cGameObj_pickDropItem(s1);
        SwitchToSecondPose(s1);
        SetField5B0Bit2ClearBit8_1B7908(s1);
        s1->phase = 1;
        *(short *)((char *)s1 + 0x608) = 0x1E;
        s1->step = 0;
        s1->stepArg = 0;
    }
        /* fallthrough */
    case 1:
        *(short *)((char *)s1 + 0x608) = *(unsigned short *)((char *)s1 + 0x608) - 1;
        if (*(short *)((char *)s1 + 0x608) <= 0) {
            *(short *)((char *)s1 + 0x608) = 0xF;
            s1->phase = 2;
            s1->step = 0;
            s1->stepArg = 0;
        }
        break;
    case 2: {
        int n = *(unsigned short *)((char *)s1 + 0x608) - 1;

        *(short *)((char *)s1 + 0x608) = n;
        s1->tint.w = (float)(short)n / 15.0f;
        if ((short)n <= 0) {
            s1->step = 0;
            s1->phase = 3;
            s1->stepArg = 0;
        }
        break;
    }
    case 3:
        s1->mode = 2;
        s1->phase = 0;
        s1->step = 0;
        s1->stepArg = 0;
        break;
    default:
        break;
    }
    i = 2;
    if (i < 9 && s1->partNum != i) {
        q20v = &buf.q20;
        q10v = &buf.q10;
        e40 = (char *)s1 + 0x720;
        e10 = (char *)s1 + 0x6F0;
        e30 = (char *)s1 + 0x710;
        e20 = (char *)s1 + 0x700;
        e = (char *)s1 + 0x6E0;
        for (; i < 9 && s1->partNum != i; i++, e40 += 0x60, e10 += 0x60, e30 += 0x60, e20 += 0x60, e += 0x60) {
        one1 = 1;
        lim = -1000.0f;
        if (GetField_54_173900(e) == one1) {
            rate = cEmManage_GetSpeedRate(D_005864F0);
            VU0_LQC2(4, e20, 0);
            VU0_SQC2(4, &buf, 0x20);
            VU0_LQC2(4, &buf, 0x20);
            VU0_LOAD_SCALAR(5, rate);
            VU0_VMULX_XYZ(4, 4, 5);
            VU0_SQC2(4, &buf, 0x20);
            VU0_LQC2(4, q20v, 0);
            VU0_SQC2(4, &buf, 0x10);
            VU0_VADD_XYZ_IP(e10, -0x10, q10v);
            VU0_LQC2(4, e30, 0);
            VU0_SQC2(4, &buf, 0x20);
            VU0_LQC2(4, &buf, 0x20);
            VU0_LOAD_SCALAR(5, rate);
            VU0_VMULX_XYZ(4, 4, 5);
            VU0_SQC2(4, &buf, 0x20);
            VU0_LQC2(4, q20v, 0);
            VU0_SQC2(4, &buf, 0x10);
            VU0_VADD_XYZ_IP(e10, 0, q10v);
            Adjust_theta_vec((float *)e10);
            m1 = buf.mtx;
            /* (const cVec *): e10 is a char *; it points at this debris record's rot. */
            MtxInitRotVec(m1, (const cVec *)e10, 0);
            m1 = 0;
            m2 = buf.mtx;
            /* (const cVec *): e is a char * too; it points at this record's pos. */
            CopyVec3ToField30_147C40(m2, (const cVec *)e);
            m2 = 0;
            m3 = buf.mtx;
            MtxMulScaleVec(m3, m3, e40);
            m3 = 0;
            m4 = buf.mtx;
            MtxCopy(*(int *)(e10 + 0x40), m4);
            m4 = 0;
            *(float *)(e10 + 0x14) = *(float *)(e10 + 0x14) + *(float *)(e10 + 0x48) * rate;
            if (*(float *)(e10 + 0x14) < lim) {
                Obj0000_Set_Byte_54(e, 0);
            }
        }
        }
    }
}
