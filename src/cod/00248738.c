/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136, -f=-ffast-math, fp_hazard_rules sqrt,fdiv,mtc1. */

#include "godhand/vu0.h"
#include "godhand/rand.h"
#include "godhand/capVu0.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/sceVu0.h"
#include "godhand/cEm00.h"
#include "godhand/motion.h"
#include "godhand/cCamera.h"
#include "godhand/mtx.h"
#include "godhand/player.h"
#include "godhand/cCoreSave.h"

/* cEm00 push step on the step byte (0x2F6): picks a push vector (0x580)
 * away from or toward the player, moves along it while the 0x600 timer runs,
 * then halves it, sets the timer by game level and moves along it again.
 * Raw offsets: the cEm00 header has no names for most of these fields yet. */
__attribute__((section(".text.cEm00_stepPush")))
void cEm00_stepPush(void *a0)
{
    char buf[0x70] __attribute__((aligned(16)));
    char *s0 = (char *)a0;
    char *s1, *p, *w, *pd;
    float t, len, inv, ang;
    float ft, f3, f4, f5, f6, f7, f8;
    int gb, v, u;

    VU0_SQC2_VF0(buf, 0x40);
    *(int *)(s0 + 0x16D0) = *(int *)(s0 + 0x16D0) | 0x400;
    *(int *)(s0 + 0x250) = *(int *)(s0 + 0x250) | 0x40000;
    switch (*(unsigned char *)(s0 + 0x2F6)) {
    case 0:
        if (*(float *)(s0 + 0x618) < 36.0f) {
            ang = Adjust_theta(*(float *)(s0 + 0x104) + 3.14159274f + fRand1_1() * 0.523598790f);
            /* (float *): buf is a char array here; MtxInitRotY takes a float * */
            MtxInitRotY((float *)buf, ang);
            *(int *)(buf + 0x40) = 0;
            *(float *)(buf + 0x48) = 1.0f;
            *(int *)(buf + 0x44) = 0;
            {
                char *pv = buf + 0x40;
                sceVu0ApplyMatrix(pv, buf, pv);
                pv = 0;
            }
            {
                char *q = s0 + 0x580;
                if (q != (char *)buf + 0x40) {
                    float *d = (float *)q;
                    float t0 = *(float *)(buf + 0x40);
                    float t1 = *(float *)(buf + 0x44);
                    float t2;

                    d[0] = t0;
                    *(volatile float *)&d[1] = t1;
                    t2 = *(volatile float *)(buf + 0x48);
                    d[2] = t2;
                }
            }
            ft = 5.0f;
            *(unsigned char *)(s0 + 0x2F7) = 1;
        } else {
            p = (char *)Getplayer();
            t = __builtin_sqrtf(capVu0MagnitudeSqXZ((const float *)(*(char **)(p + 0xF0)),
                (const float *)(*(char **)(s0 + 0xF0))));
            /* The barrier keeps 3.0 loaded before 5.0, as retail. */
            do { } while (0);
            t = t - 3.0f;
            if (5.0f < t) {
                t = 5.0f;
                if ((irand() & 1) != 0) {
                    int uu = irand() & 1;
                    t = 2.5f;
                    if (uu != 0) {
                        ang = *(float *)(s0 + 0x104) + 1.04719758f;
                    } else {
                        ang = *(float *)(s0 + 0x104) - 1.04719758f;
                    }
                    ang = Adjust_theta(ang);
                    /* (float *): buf is a char array here; MtxInitRotY takes a float * */
                    MtxInitRotY((float *)buf, ang);
                } else {
                    /* (float *): buf is a char array here; MtxInitRotY takes a float * */
                    MtxInitRotY((float *)buf, *(float *)(s0 + 0x104));
                }
            } else {
                /* (float *): buf is a char array here; MtxInitRotY takes a float * */
                MtxInitRotY((float *)buf, *(float *)(s0 + 0x104));
            }
            *(int *)(buf + 0x40) = 0;
            *(int *)(buf + 0x44) = 0;
            *(float *)(buf + 0x48) = t * 0.200000003f;
            {
                char *pv = buf + 0x40;
                sceVu0ApplyMatrix(pv, buf, pv);
                pv = 0;
            }
            {
                char *q = s0 + 0x580;
                if (q != (char *)buf + 0x40) {
                    float *d = (float *)q;
                    float t0 = *(float *)(buf + 0x40);
                    float t1 = *(float *)(buf + 0x44);
                    float t2;

                    d[0] = t0;
                    *(volatile float *)&d[1] = t1;
                    t2 = *(volatile float *)(buf + 0x48);
                    d[2] = t2;
                }
            }
            ft = 5.0f;
            *(unsigned char *)(s0 + 0x2F7) = 0;
        }
        *(float *)(s0 + 0x600) = ft;
        gb = Obj0000_Get_Byte_17C3_NZ_2_276468(s0) & 0xFFFF;
        v = *(int *)(s0 + 0x304);
        func_002A8578(s0, *(int *)(v + 0x38B8) + v, *(int *)(v + 0x38BC) + v, 0xA, 0.0f, gb, 0);
        *(unsigned char *)(s0 + 0x2F6) += 1;
        /* fallthrough */
    case 1:
        f3 = *(float *)(s0 + 0x5A8);
        pd = buf + 0x60;
        VU0_LQC2(4, s0 + 0x580, 0);
        *(unsigned char *)(s0 + 0x2F5) += 1; *(unsigned char *)(s0 + 0x2F5) -= 1;
        VU0_SQC2(4, buf, 0x60);
        VU0_LQC2(4, buf, 0x60);
        VU0_LOAD_SCALAR(5, f3);
        VU0_VMULX_XYZ(4, 4, 5);
        VU0_SQC2(4, buf, 0x60);
        VU0_LQC2(4, pd, 0);
        VU0_SQC2(4, buf, 0x50);
        p = *(char **)(s0 + 0xF0);
        VU0_VADD_XYZ_IP(p, 0, buf + 0x50);
        f4 = *(float *)(s0 + 0x600) - *(float *)(s0 + 0x5A8);
        *(float *)(s0 + 0x600) = f4;
        if (f4 <= 0.0f) {
            *(unsigned char *)(s0 + 0x2F6) += 1;
        }
        p = (char *)Getplayer();
        cGameObj_SetTgtTurn((struct cGameObj *)s0, *(cVec **)(p + 0xF0),
            *(float *)(s0 + 0x5A8) * 0.392699093f);
        moveMotion(s0);
        cObjBase_addNullSpeed_Rotation((cObjBase *)s0, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s0, 1.0f);
        break;
    case 2:
        s1 = s0 + 0x580;
        w = buf + 0x50;
        VU0_SQC2_VF0(buf, 0x60);
        len = Tramp_001F7DF8_00101E28(s1);
        {
            char *nv = buf + 0x60;

            if (len > 0.0f) {
                inv = 1.0f / len;
                *(volatile float *)(buf + 0x60) = *(volatile float *)(s0 + 0x580) * inv;
                *(volatile float *)(buf + 0x64) = *(volatile float *)(s1 + 4) * inv;
                *(volatile float *)(buf + 0x68) = *(volatile float *)(s1 + 8) * inv;
                *(volatile float *)(buf + 0x6C) = *(volatile float *)(s1 + 0xC);
            }
            VU0_LQC2(4, nv, 0);
        }
        VU0_SQC2(4, buf, 0x50);
        if (s1 != w) {
            float *d = (float *)s1;
            float t0 = *(float *)(buf + 0x50);
            float t1 = *(float *)(buf + 0x54);
            float t2;

            d[0] = t0;
            *(volatile float *)&d[1] = t1;
            t2 = *(volatile float *)(buf + 0x58);
            d[2] = t2;
        }
        f5 = 0.5f;
        VU0_LQC2(4, s0, 0x580);
        VU0_LOAD_SCALAR(5, f5);
        VU0_VMULX_XYZ(4, 4, 5);
        VU0_SQC2(4, s0, 0x580);
        *(float *)(s0 + 0x600) = 10.0f;
        if (*(float *)(s0 + 0x618) < 12.25f) {
            switch (cCoreSave_getGameLevel(&D_00569B70)) {
            case 1: default:
                *(float *)(s0 + 0x600) = 30.0f;
                break;
            case 2:
                *(float *)(s0 + 0x600) = 20.0f;
                break;
            case 3:
                *(float *)(s0 + 0x600) = 10.0f;
                break;
            case 4:
                *(float *)(s0 + 0x600) = 10.0f;
                break;
            case 5:
                *(float *)(s0 + 0x600) = 10.0f;
                break;
            }
        }
        *(unsigned char *)(s0 + 0x2F6) += 1;
        /* fallthrough */
    case 3:
        f6 = *(float *)(s0 + 0x5A8);
        pd = buf + 0x60;
        VU0_LQC2(4, s0 + 0x580, 0);
        VU0_SQC2(4, buf, 0x60);
        VU0_LQC2(4, buf, 0x60);
        VU0_LOAD_SCALAR(5, f6);
        VU0_VMULX_XYZ(4, 4, 5);
        VU0_SQC2(4, buf, 0x60);
        VU0_LQC2(4, pd, 0);
        VU0_SQC2(4, buf, 0x50);
        p = *(char **)(s0 + 0xF0);
        VU0_VADD_XYZ_IP(p, 0, buf + 0x50);
        f7 = 1.0f - *(float *)(s0 + 0x5A8) * 0.150000006f;
        VU0_LQC2(4, s0, 0x580);
        VU0_LOAD_SCALAR(5, f7);
        VU0_VMULX_XYZ(4, 4, 5);
        VU0_SQC2(4, s0, 0x580);
        p = (char *)Getplayer();
        cGameObj_SetTgtTurn((struct cGameObj *)s0, *(cVec **)(p + 0xF0),
            *(float *)(s0 + 0x5A8) * 0.392699093f);
        moveMotion(s0);
        cObjBase_addNullSpeed_Rotation((cObjBase *)s0, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)s0, 1.0f);
        f8 = *(float *)(s0 + 0x600) - *(float *)(s0 + 0x5A8);
        *(float *)(s0 + 0x600) = f8;
        if (f8 <= 0.0f) {
            /* (cEm00 *): s0 is a char * here, for its raw offsets */
            if (func_00262AA8((cEm00 *)s0) == 0) {
                int c = *(unsigned char *)(s0 + 0x2F7);
                *(unsigned char *)(s0 + 0x2F5) = 0x9C;
                *(unsigned char *)(s0 + 0x2F7) = c;
                *(unsigned char *)(s0 + 0x2F6) = 0;
                *(unsigned char *)(s0 + 0x2F4) = 0;
            }
        }
        break;
    }
}
