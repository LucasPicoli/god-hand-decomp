/* sn-2.95.3-136 matched TU. */

/* cEm00_moveFallSlide: enemy phase machine (steps 0 to 7: fall, land, get-up turn, slide). Raw
 * offsets into the enemy record; typed rewrite pending. */
#include "godhand/vu0.h"
#include "godhand/cObjBaseFn.h"

extern int irand(void);
extern int Obj0000_Get_Byte_17C3_NZ_2_276468(void *a0);
extern void func_002A8578(void *a0, int a1, int a2, int a3, float f, int a5, int a6);
extern int moveMotion(void *a0);
extern void func_002705D8(void *a0);
extern void *Getplayer(void);
extern void cGameObj_SetTgtTurn(void *a0, int a1, float a2);

extern void func_0026B240(void *a0, int a1, int a2, int a3);
extern int ChkLine(void *a0, void *a1, void *a2, int a3, int a4, int a5, int a6,
                   int a7, int a8, int a9, int a10, int a11, int a12);

#define FRAME ((char *)va - 0x30)

__attribute__((section(".text.cEm00_moveFallSlide")))
void cEm00_moveFallSlide(void *a0)
{
    float va[4], vb[4], vc[4], vd[4];
    char *s1 = (char *)a0;
    char *p = *(char **)(s1 + 0xF0);
    int k, rv;
    float z, one;
    char *q;
    char *t;
    char *r;
    float h;

    VU0_LQC2(4, p, 0);
    VU0_SQC2(4, FRAME, 0x30);
    VU0_LQC2(4, p, 0);
    VU0_SQC2(4, FRAME, 0x40);
    VU0_SQC2_VF0(FRAME, 0x50);
    *(int *)(s1 + 0x16D0) |= 0x400;
    switch (*(unsigned char *)(s1 + 0x2F6)) {
    case 0:
        *(int *)(s1 + 0x17D0) = (unsigned int)irand() % 5;
        {
        int gb = Obj0000_Get_Byte_17C3_NZ_2_276468(s1) & 0xFFFF;
        int b = *(int *)(s1 + 0x304);
        func_002A8578(s1, *(int *)(b + 0x161C) + b, *(int *)(b + 0x1620) + b, 3, 0.0f, gb, 0);
        }
        *(int *)(s1 + 0x5F8) = 0;
        *(int *)(s1 + 0x5FC) = 0;
        *(unsigned char *)(s1 + 0x2F6) = *(unsigned char *)(s1 + 0x2F6) + 1;
    case 1:
        cGameObj_SetTgtTurn(s1, *(int *)((char *)Getplayer() + 0xF0),
                            *(float *)(s1 + 0x5A8) * 0.0981747732f);
        if (moveMotion(s1) != 0) {
            *(unsigned char *)(s1 + 0x2F6) = *(unsigned char *)(s1 + 0x2F6) + 1;
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, one);
        cObjBase_addNullSpeed((cObjBase *)s1, one);
        break;
    case 2:
        z = 0.0f;
        {
        int gb = Obj0000_Get_Byte_17C3_NZ_2_276468(s1) & 0xFFFF;
        int b = *(int *)(s1 + 0x304);
        func_002A8578(s1, *(int *)(b + 0x1624) + b, *(int *)(b + 0x1628) + b, 3, z, gb, 0);
        }
        *(float *)(s1 + 0x5C4) = 0.112000003f;
        *(unsigned char *)(s1 + 0x2F6) = *(unsigned char *)(s1 + 0x2F6) + 1;
        *(float *)(s1 + 0x5C0) = z;
        *(float *)(s1 + 0x5C8) = z;
    case 3:
        q = *(char **)(s1 + 0xF0);
        *(float *)(q + 4) = *(float *)(q + 4) + *(float *)(s1 + 0x5C4) * *(float *)(s1 + 0x5A8);
        *(float *)(s1 + 0x5C4) = *(float *)(s1 + 0x5C4) - *(float *)(s1 + 0x5A8) * 0.00700000022f;
        z = 0.0f;
        if (*(float *)(s1 + 0x5C4) <= z) {
            *(char *)(s1 + 0x2F6) = 6;
            va[1] = va[1] + 0.5f;
            t = *(char **)(s1 + 0xF0);
            vb[1] = *(float *)(t + 4) - 10.0f;
            if (ChkLine(va, vb, vc, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1) == 1) {
                r = *(char **)(s1 + 0xF0);
                if (*(float *)(r + 4) <= vc[1] + 0.00999999978f) {
                    *(float *)(r + 4) = vc[1];
                    *(char *)(s1 + 0x2F6) = 4;
                }
            }
        } else {
            VU0_SQC2_VF0(FRAME, 0x60);
            t = *(char **)(s1 + 0xF0);
            vb[1] = *(float *)(t + 4) + 10.0f;
            if (ChkLine(va, vb, vd, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1) == 1) {
                r = *(char **)(s1 + 0xF0);
                h = vd[1] - 1.5f;
                if (h < *(float *)(r + 4)) {
                    *(float *)(r + 4) = h;
                    *(float *)(s1 + 0x5C4) = z;
                }
            }
        }
        one = 1.0f;
        *(int *)(s1 + 0x16D0) |= 0x10000;
        cGameObj_SetTgtTurn(s1, *(int *)((char *)Getplayer() + 0xF0),
                            *(float *)(s1 + 0x5A8) * 0.19634955f);
        *(unsigned short *)(s1 + 0x434) |= 8;
        moveMotion(s1);
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, one);
        cObjBase_addNullSpeed((cObjBase *)s1, one);
        break;
    case 4:
        {
        int gb = Obj0000_Get_Byte_17C3_NZ_2_276468(s1) & 0xFFFF;
        int b = *(int *)(s1 + 0x304);
        func_002A8578(s1, *(int *)(b + 0x162C) + b, *(int *)(b + 0x1630) + b, 3, 0.0f, gb, 0);
        }
        *(unsigned char *)(s1 + 0x2F6) = *(unsigned char *)(s1 + 0x2F6) + 1;
    case 5:
        if (moveMotion(s1) != 0) {
            func_002705D8(s1);
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, one);
        cObjBase_addNullSpeed((cObjBase *)s1, one);
        break;
    case 6:
        {
        int gb = Obj0000_Get_Byte_17C3_NZ_2_276468(s1) & 0xFFFF;
        int b = *(int *)(s1 + 0x304);
        int m1 = *(int *)(b + 0x1634) + b;
        int m2 = *(int *)(b + 0x1638) + b;
        *(int *)(s1 + 0x5F8) = 1;
        *(int *)(s1 + 0x5FC) = 1;
        func_002A8578(s1, m1, m2, 3, 0.0f, gb, 0);
        }
        *(unsigned char *)(s1 + 0x2F6) = *(unsigned char *)(s1 + 0x2F6) + 1;
    case 7:
        if (*(unsigned short *)(s1 + 0x3AC) & 0x10) {
            q = *(char **)(s1 + 0xF0);
            *(float *)(q + 4) = *(float *)(q + 4) + *(float *)(s1 + 0x5C4) * *(float *)(s1 + 0x5A8);
            if (*(float *)(s1 + 0x5C4) <= 0.0f) {
                *(float *)(s1 + 0x5C4) =
                    *(float *)(s1 + 0x5C4) - *(float *)(s1 + 0x5A8) * 0.00700000022f;
            } else {
                *(float *)(s1 + 0x5C4) =
                    *(float *)(s1 + 0x5C4) - *(float *)(s1 + 0x5A8) * 0.00700000022f;
            }
            {
            float c = *(float *)(s1 + 0x5C4);
            z = 0.0f;
            if (c <= z) {
                va[1] = va[1] + 0.5f;
                t = *(char **)(s1 + 0xF0);
                vb[1] = *(float *)(t + 4) - 10.0f;
                if (ChkLine(va, vb, vc, 0, 2, 0, 0, 0, 0, 0, 0, 0, 1) == 1) {
                    r = *(char **)(s1 + 0xF0);
                    if (*(float *)(r + 4) <= vc[1] + 0.00999999978f) {
                        *(float *)(r + 4) = vc[1];
                        *(char *)(s1 + 0x2F6) = 4;
                    }
                }
            } else {
                VU0_SQC2_VF0(FRAME, 0x60);
                t = *(char **)(s1 + 0xF0);
                vb[1] = *(float *)(t + 4) + 10.0f;
                if (ChkLine(va, vb, vd, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1) == 1) {
                    r = *(char **)(s1 + 0xF0);
                    h = vd[1] - 1.5f;
                    if (h < *(float *)(r + 4)) {
                        *(float *)(r + 4) = h;
                        *(float *)(s1 + 0x5C4) = z;
                    }
                }
            }
            }
        }
        one = 1.0f;
        *(int *)(s1 + 0x16D0) |= 0x10000;
        cGameObj_SetTgtTurn(s1, (int)(s1 + 0x16A0), *(float *)(s1 + 0x5A8) * 0.19634955f);
        *(unsigned short *)(s1 + 0x434) |= 8;
        moveMotion(s1);
        cObjBase_addNullSpeed_Rotation((cObjBase *)s1, one);
        cObjBase_addNullSpeed((cObjBase *)s1, one);
        break;
    }
    if (*(unsigned short *)(s1 + 0x3AC) & 1) {
        if (*(int *)(s1 + 0x5F8) != 0) {
            *(int *)(s1 + 0x5F8) = 0;
            rv = func_0026AA30(s1, 0x365);
            if (rv != 0) {
                func_0026B240(s1, rv, 0x365, 10);
            }
        }
    } else {
        *(int *)(s1 + 0x5F8) = 1;
    }
    if (*(unsigned short *)(s1 + 0x3AC) & 2) {
        if (*(int *)(s1 + 0x5FC) != 0) {
            *(int *)(s1 + 0x5FC) = 0;
            rv = func_0026AA30(s1, 0x365);
            if (rv != 0) {
                func_0026B240(s1, rv, 0x365, 0x10);
            }
        }
    } else {
        *(int *)(s1 + 0x5FC) = 1;
    }
}
