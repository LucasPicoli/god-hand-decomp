/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136, fp_hazard_rules mtc1,fdiv. */
#include "godhand/vu0.h"

extern char D_00462FC0[];
extern char D_00585040[];
extern char D_005FEE00[];
extern char D_005864F0[];

extern void cCollisionSolidManage_SetActive(void *a0, void *a1, int a2);
extern int Obj0000_Get_Byte_17C3_NZ_2_276468(void *a0);
extern void func_002A8578(void *a0, int a1, int a2, float f12, int a3, int t0, int t1);
extern float capVu0MagnitudeSqXZ(void *a0, void *a1);
extern void *Getplayer(void);
extern void cGameObj_SetTgtTurn(void *a0, int a1, float f12);
extern int moveMotion(void *a0);
extern void cObjBase_addNullSpeed_Rotation(void *a0, float f12);
extern void cObjBase_addNullSpeed(void *a0, float f12);
extern unsigned int irand(void);
extern float Tramp_001F7DF8_00101E28(void *a0);
extern int cSnd_SeCall_2CBA48(void *a0, int a1, int a2, void *a3, int t0, int t1, int t2, int t3);
extern float capVu0LengthSq(void *a0);

extern int cEmManage_CkPlSorry(void *a0);
extern int cEmManage_CkPlCatched(void *a0);
extern float capVu0Sin(float f12);
extern float Adjust_theta(float f12);

/* cEm00 step machine on the step byte (0x2F6): picks the nearest point
 * from a table, picks the next action (0x56C) from the last one (0x56E),
 * pushes along 0x590 while the 0x600 timer runs, and on low hp (0x172C)
 * goes to phase 0x83. Raw offsets: most of these fields have no name in
 * cEm00.h yet. */
__attribute__((section(".text.cEm00_stepPickAction")))
void cEm00_stepPickAction(void *arg0)
{
    char buf[0x30] __attribute__((aligned(16)));
    char *s1 = (char *)arg0;

    VU0_SQC2_VF0(buf, 0x0);
    cCollisionSolidManage_SetActive(D_00462FC0, s1, 0);
    *(int *)(s1 + 0x16D0) |= 0x10000;
    switch (*(unsigned char *)(s1 + 0x2F6)) {
    case 0: {
        float best = 999999733760.0f;
        int gb;
        char *v1;
        char *p;
        unsigned int i;

        gb = Obj0000_Get_Byte_17C3_NZ_2_276468(s1) & 0xFFFF;
        i = 0;
        v1 = *(char **)(s1 + 0x304);
        func_002A8578(s1, *(int *)(v1 + 0x2464) + (int)v1,
                      *(int *)(v1 + 0x2468) + (int)v1, 0.0f, 3, gb, 0);
        *(short *)(s1 + 0x56E) = 0;
        p = D_00585040;
        do {
            float d = capVu0MagnitudeSqXZ(p, *(void **)(s1 + 0xF0));
            if (best < d) goto skip;
            *(short *)(s1 + 0x56E) = i;
            best = d;
        skip:
            i += 1;
            p += 0x10;
        } while (i < 7);
        *(int *)(s1 + 0x60C) = 0;
        *(float *)(s1 + 0x600) = 15.0f;
        *(unsigned char *)(s1 + 0x2F6) += 1;
    }
        /* fallthrough */
    case 1: {
        char *v0 = (char *)Getplayer();
        float f0;

        cGameObj_SetTgtTurn(s1, *(int *)(v0 + 0xF0),
                                         *(float *)(s1 + 0x5A8) * 0.09817477f);
        moveMotion(s1);
        cObjBase_addNullSpeed_Rotation(s1, 1.0f);
        cObjBase_addNullSpeed(s1, 1.0f);
        f0 = *(float *)(s1 + 0x600) - *(float *)(s1 + 0x5A8);
        *(float *)(s1 + 0x600) = f0;
        if (f0 <= 0.0f) {
            *(unsigned char *)(s1 + 0x2F6) += 1;
        }
        break;
    }
    case 2: {
        char *t1;
        char *t2;
        char *d;
        char *e;
        char *g;
        char *p;
        short h;
        float len;

        Obj0000_Get_Byte_17C3_NZ_2_276468(s1);
        switch (*(short *)(s1 + 0x56E)) {
        case 0:
        default:
            *(short *)(s1 + 0x56C) = irand() % 6 + 1;
            goto picked;
        case 1:
            switch (irand() % 3) {
            case 0:
            default: *(short *)(s1 + 0x56C) = 0; break;
            case 1: *(short *)(s1 + 0x56C) = 2; break;
            case 2: *(short *)(s1 + 0x56C) = 3; break;
            }
            break;
        case 2:
            switch (irand() % 3) {
            case 0: *(short *)(s1 + 0x56C) = 0; break;
            case 1: *(short *)(s1 + 0x56C) = 1; break;
            case 2: *(short *)(s1 + 0x56C) = 3; break;
            default: *(short *)(s1 + 0x56C) = 0; break;
            }
            break;
        case 3:
            switch (irand() % 3) {
            case 0:
            default: *(short *)(s1 + 0x56C) = 0; break;
            case 1: *(short *)(s1 + 0x56C) = 1; break;
            case 2: *(short *)(s1 + 0x56C) = 2; break;
            }
            break;
        case 4:
            switch (irand() % 3) {
            case 0:
            default: *(short *)(s1 + 0x56C) = 0; break;
            case 1: *(short *)(s1 + 0x56C) = 5; break;
            case 2: *(short *)(s1 + 0x56C) = 6; break;
            }
            break;
        case 5:
            switch (irand() % 3) {
            case 0:
            default: *(short *)(s1 + 0x56C) = 0; break;
            case 1: *(short *)(s1 + 0x56C) = 4; break;
            case 2: *(short *)(s1 + 0x56C) = 6; break;
            }
            break;
        case 6:
            switch (irand() % 3) {
            case 0:
            default: *(short *)(s1 + 0x56C) = 0; break;
            case 1: *(short *)(s1 + 0x56C) = 4; break;
            case 2: *(short *)(s1 + 0x56C) = 5; break;
            }
            break;
        }
        if ((irand() & 1) != 0) {
            *(short *)(s1 + 0x56C) = 0;
        }
    /* goto, not break: retail's first action skips the random reset; the
     * per-case reset form was tried and is 13 words off. */
    picked:
        if (*(short *)(s1 + 0x56C) >= 7) {
            *(short *)(s1 + 0x56C) = 6;
        }
        h = *(short *)(s1 + 0x56C);
        d = s1 + 0x580;
        e = &D_00585040[h << 4];
        if (d != e) {
            *(float *)(d + 0x0) = *(float *)(e + 0x0);
            *(float *)(d + 0x4) = *(float *)(e + 0x4);
            *(float *)(d + 0x8) = *(float *)(e + 0x8);
        }
        p = *(char **)(s1 + 0xF0);
        t1 = buf + 0x10;
        VU0_SQC2_VF0(buf, 0x20);
        VU0_LQC2(4, d, 0x0);
        VU0_LQC2(5, p, 0x0);
        VU0_VSUB_XYZ(4, 4, 5);
        VU0_SQC2(4, buf, 0x20);
        t2 = buf + 0x20;
        VU0_LQC2(4, t2, 0x0);
        VU0_SQC2(4, buf, 0x10);
        g = s1 + 0x590;
        if (g != t1) {
            float c0 = *(float *)(buf + 0x10);
            float c1 = *(float *)(buf + 0x14);
            float c2;

            *(float *)(g + 0x0) = c0;
            *(volatile float *)(g + 0x4) = c1;
            c2 = *(volatile float *)(buf + 0x18);
            *(float *)(g + 0x8) = c2;
        }
        *(float *)(s1 + 0x594) = 0.0f;
        VU0_SQC2_VF0(buf, 0x20);
        len = Tramp_001F7DF8_00101E28(g);
        if (len > 0.0f) {
            float inv = 1.0f / len;
            *(volatile float *)(buf + 0x20) = *(volatile float *)(s1 + 0x590) * inv;
            *(volatile float *)(buf + 0x24) = *(volatile float *)(g + 0x4) * inv;
            *(volatile float *)(buf + 0x28) = *(volatile float *)(g + 0x8) * inv;
            *(volatile float *)(buf + 0x2C) = *(volatile float *)(g + 0xC);
        }
        VU0_LQC2(4, t2, 0x0);
        VU0_SQC2(4, buf, 0x10);
        if (g != t1) {
            float c0 = *(float *)(buf + 0x10);
            float c1 = *(float *)(buf + 0x14);
            float c2;

            *(float *)(g + 0x0) = c0;
            *(volatile float *)(g + 0x4) = c1;
            c2 = *(volatile float *)(buf + 0x18);
            *(float *)(g + 0x8) = c2;
        }
        VU0_VSCALE_XYZ_MEM(s1, 0x590, 0.3f);
        *(float *)(s1 + 0x600) = 90.0f;
        cSnd_SeCall_2CBA48(D_005FEE00, 1, 0x20, s1, 0, 0, 0, 0);
        cSnd_SeCall_2CBA48(D_005FEE00, 1, 0x24, s1, 0, 0, 0, 0);
        *(unsigned char *)(s1 + 0x2F6) += 1;
    }
        /* fallthrough */
    case 3: {
        float sc = *(float *)(s1 + 0x5A8);
        char *q = buf + 0x20;
        char *r = s1 + 0x590;
        char *t;
        char *p;
        char *b;
        float f0;

        VU0_LQC2(4, r, 0x0);
        VU0_SQC2(4, buf, 0x20);
        VU0_LQC2(4, buf, 0x20);
        VU0_LOAD_SCALAR(5, sc);
        VU0_VMULX_XYZ(4, 4, 5);
        VU0_SQC2(4, buf, 0x20);
        VU0_LQC2(4, q, 0x0);
        VU0_SQC2(4, buf, 0x10);
        t = buf + 0x10;
        if (buf != t) {
            *(float *)(buf + 0x0) = *(float *)(buf + 0x10);
            *(float *)(buf + 0x4) = *(float *)(buf + 0x14);
            *(float *)(buf + 0x8) = *(float *)(buf + 0x18);
        }
        p = *(char **)(s1 + 0xF0);
        VU0_LQC2(4, p, 0x0);
        VU0_LQC2(5, buf, 0x0);
        VU0_VADD_XYZ(4, 4, 5);
        VU0_SQC2(4, p, 0x0);
        b = s1 + 0x580;
        cGameObj_SetTgtTurn(s1, (int)b,
                                         *(float *)(s1 + 0x5A8) * 0.19634955f);
        moveMotion(s1);
        if (capVu0MagnitudeSqXZ(b, *(void **)(s1 + 0xF0)) < 9.0f) {
            *(unsigned char *)(s1 + 0x2F6) = 4;
        } else {
            f0 = *(float *)(s1 + 0x600) - *(float *)(s1 + 0x5A8);
            *(float *)(s1 + 0x600) = f0;
            if (f0 <= 0.0f) {
                *(unsigned char *)(s1 + 0x2F6) = 4;
            } else {
                char *v0 = *(char **)(s1 + 0xF0);
                *(float *)(v0 + 0x4) = *(float *)(v0 + 0x4) * 0.9f
                                     + *(float *)(s1 + 0x1738) * 0.1f;
                return;
            }
        }
        break;
    }
    case 4:
        Obj0000_Get_Byte_17C3_NZ_2_276468(s1);
        *(unsigned char *)(s1 + 0x2F6) += 1;
        /* fallthrough */
    case 5: {
        char *v0 = (char *)Getplayer();
        char *q;
        char *r;
        char *t;
        char *p;
        float sc;
        float f0;
        float one;

        cGameObj_SetTgtTurn(s1, *(int *)(v0 + 0xF0),
                                         *(float *)(s1 + 0x5A8) * 0.09817477f);
        sc = *(float *)(s1 + 0x5A8);
        q = buf + 0x20;
        r = s1 + 0x590;
        VU0_LQC2(4, r, 0x0);
        VU0_SQC2(4, buf, 0x20);
        VU0_LQC2(4, buf, 0x20);
        VU0_LOAD_SCALAR(5, sc);
        one = 1.0f;
        VU0_VMULX_XYZ(4, 4, 5);
        VU0_SQC2(4, buf, 0x20);
        VU0_LQC2_SQC2_MEM(4, buf + 0x10, q);
        t = buf + 0x10;
        if (buf != t) {
            *(float *)(buf + 0x0) = *(float *)(buf + 0x10);
            *(float *)(buf + 0x4) = *(float *)(buf + 0x14);
            *(float *)(buf + 0x8) = *(float *)(buf + 0x18);
        }
        p = *(char **)(s1 + 0xF0);
        VU0_LQC2(4, p, 0x0);
        VU0_LQC2(5, buf, 0x0);
        VU0_VADD_XYZ(4, 4, 5);
        VU0_SQC2(4, p, 0x0);
        f0 = one - *(float *)(s1 + 0x5A8) * 0.1f;
        VU0_LQC2(4, s1, 0x590);
        VU0_LOAD_SCALAR(5, f0);
        VU0_VMULX_XYZ(4, 4, 5);
        VU0_SQC2(4, s1, 0x590);
        if (capVu0LengthSq(r) < 0.00039999999f) {
            int ok = 0;
            char *g;
            char *w;

            if ((irand() & 1) != 0
                || *(unsigned char *)(s1 + 0x2F7) != 0) {
                ok = 1;
            }
            w = (char *)Getplayer();
            g = D_005864F0;
            if (!(*(short *)(w + 0x54A) > 0)) {
                ok = 0;
            }
            if (cEmManage_CkPlSorry(g) != 0) {
                ok = 0;
            }
            if (cEmManage_CkPlCatched(g) != 0) {
                ok = 0;
            }
            if (ok != 0) {
                if (func_0026F328(s1) != 0 && (irand() & 1) != 0) {
                    *(unsigned char *)(s1 + 0x2F4) = 0;
                    *(unsigned char *)(s1 + 0x2F5) = 0x82;
                    *(unsigned char *)(s1 + 0x2F6) = 0;
                    *(unsigned char *)(s1 + 0x2F7) = 0;
                }
                else if ((irand() & 1) != 0) {
                    *(unsigned char *)(s1 + 0x2F4) = 0;
                    *(unsigned char *)(s1 + 0x2F5) = 0x80;
                    *(unsigned char *)(s1 + 0x2F6) = 0;
                    *(unsigned char *)(s1 + 0x2F7) = 0;
                }
                else {
                    *(unsigned char *)(s1 + 0x2F4) = 0;
                    *(unsigned char *)(s1 + 0x2F5) = 0x81;
                    *(unsigned char *)(s1 + 0x2F6) = 0;
                    *(unsigned char *)(s1 + 0x2F7) = 0;
                }
            } else {
                *(unsigned char *)(s1 + 0x2F6) = 0;
                *(unsigned char *)(s1 + 0x2F7) += 1;
            }
        }
        moveMotion(s1);
        break;
    }
    }
    if (*(float *)(s1 + 0x172C) <= 0.0f) {
        *(unsigned char *)(s1 + 0x2F4) = 0;
        *(unsigned char *)(s1 + 0x2F5) = 0x83;
        *(unsigned char *)(s1 + 0x2F6) = 0;
        *(unsigned char *)(s1 + 0x2F7) = 0;
    } else {
        char *v0;
        float t = capVu0Sin(*(float *)(s1 + 0x60C)) * 0.019999999f;
        *(float *)(s1 + 0x60C) = *(float *)(s1 + 0x60C)
                               + *(float *)(s1 + 0x5A8) * 0.17453292f;
        *(float *)(s1 + 0x60C) = Adjust_theta(*(float *)(s1 + 0x60C));
        v0 = *(char **)(s1 + 0xF0);
        *(float *)(v0 + 0x4) = *(float *)(v0 + 0x4) + t * *(float *)(s1 + 0x5A8);
    }
}
