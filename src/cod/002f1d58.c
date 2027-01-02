/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/effModelObj.h"
#include "godhand/espSys.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cModelMesh.h"
#include "godhand/EspDataBank.h"

extern void ForwardToAllNodes_14D700(void *a0, long a1, int a2);
extern void func_0014D7D0(void *a0);

/* sn-2.95.3-136 matched TU. */

__attribute__((section(".text.func_002F1D58")))
int func_002F1D58(EffModelObj *o, char *src) {
    cVec v;
    cVec v2;
    int res;
    char *q;
    long mask;
    unsigned int t;

    q = *(char **)((char *)o + 0x110);
    /* The casts below: src and q are untyped char *, read one field at a time by offset. */
    o->size = *(float *)(src + 0x40);
    o->modelNo = *(unsigned char *)(q + 0x12E);     /* unsigned byte: lbu at 0x2F1D98 */
    o->mode = *(signed char *)(q + 0x18C);          /* signed byte: lb at 0x2F1DB0 */
    o->t32Idx = *(unsigned char *)(q + 0x18D);      /* unsigned byte: lbu at 0x2F1DC4 */
    *(int *)((char *)o + 0x2B8) = *(signed char *)(q + 0x18E);
    o->effGroup = *(unsigned char *)(q + 0x18F);
    *(float *)((char *)o + 0x2EC) = (float)*(signed char *)(q + 0x190) * 0.1f + 1.0f;
    *(float *)((char *)o + 0x2F0) = (float)*(signed char *)(q + 0x191) * 0.1f + 1.0f;
    *(float *)((char *)o + 0x2F4) = (float)*(signed char *)(q + 0x192) * 0.03141593f;
    *(float *)((char *)o + 0x2F8) = (float)*(signed char *)(q + 0x193) * 0.005f + 0.0f;
    *(float *)((char *)o + 0x2BC) = *(float *)(q + 0x13C) * 0.01f;
    *(float *)((char *)o + 0x2C4) = *(float *)(q + 0x140) * 0.01f;
    *(float *)((char *)o + 0x2CC) = *(float *)(q + 0x144) * 0.1f;
    *(float *)((char *)o + 0x2C0) = *(float *)(q + 0x148) * 0.01f;
    *(float *)((char *)o + 0x2C8) = *(float *)(q + 0x14C) * 0.01f;
    *(float *)((char *)o + 0x2D0) = *(float *)(q + 0x150) * 0.1f;

    if (func_002F1B60(o) == 0) {
        return 0;
    }
    {
        char *w = *(char **)((char *)o + 0x2B0);
        signed char c;
        if (w == 0) {
            return 0;
        }
        c = *(signed char *)(*(char **)((char *)o + 0x110) + 0x196);
        if (c != 0) {
            *(char *)(w + 0x2B5) = c;
        }
    }
    if (*(signed char *)(*(char **)((char *)o + 0x110) + 0x197) != 0) {
        *(int *)(*(char **)((char *)o + 0x2B0) + 0x250) |= 0x10000;
        *(short *)(*(char **)((char *)o + 0x2B0) + 0x2AE) = 0x1770;
    }
    {
        cGameObj *d = o->model;
        cVec *dst;
        *(int *)((char *)o + 0x11C) &= 0xBFFFFFFF;
        v = StoreVecFromFieldB0_2B6160(o);
        dst = d->pos;
        cVec_copy3(dst, &v);
    }
    CopyVec16From20_B62E0(&v, &o->base);
    v.z = v.x;
    cNode_setLocalScale(&o->base, &v);
    {
        cGameObj *d = o->model;
        cVec_copy3(&d->scale, &v);
    }
    func_002B60D0(&v2, o);
    {
        cGameObj *d = o->model;
        cVec_copy3(&d->rot, &v2);
    }
    *(float *)(*(char **)((char *)o + 0x2B0) + 0x240) = *(float *)((char *)o + 0x188);
    *(float *)(*(char **)((char *)o + 0x2B0) + 0x244) = *(float *)((char *)o + 0x18C);
    *(float *)(*(char **)((char *)o + 0x2B0) + 0x248) = *(float *)((char *)o + 0x190);
    *(float *)(*(char **)((char *)o + 0x2B0) + 0x24C) = *(float *)((char *)o + 0x194);

    t = *(unsigned char *)((char *)o + 0x247);
    switch (t) {
    case 0:
        mask = 0x8000000044L;
        goto go;
    case 1:
        mask = 0x8000000048L;
        goto go;
    case 2:
        mask = 0x80000000A1L;
        goto go;
    case 3:
        mask = 0x8000000041L;
        goto go;
    case 4:
        mask = 0x8000000068L;
        goto go;
    case 5:
        mask = 0x80000000A4L;
        goto go;
    case 6:
        mask = 0x8000000009L;
        goto go;
    case 7:
        mask = 0x8000000042L;
        goto go;
    case 8:
        mask = 0x8000000006L;
        goto go;
    default:
        func_002D9F68(o, D_0044EDC0, *(unsigned char *)((char *)o + 0x102), t);
        return 0;
    }
go:
    ForwardToAllNodes_14D700(*(char **)((char *)o + 0x2B0), mask, 0);
    ForwardToAllNodes_14D700(*(char **)((char *)o + 0x2B0), mask, 1);
    if ((*(int *)((char *)o + 0x11C) & 0x80000) != 0) {
        cObj_setMeshValue((cModel *)(*(char **)((char *)o + 0x2B0)), 0x51011L);
    }
    {
        int f = *(int *)((char *)o + 0x11C);
        if ((f & 0x2000) != 0) {
            if ((f & 0x4000) != 0) {
                char *d = *(char **)((char *)o + 0x2B0);
                *(int *)(d + 0x2C0) = 3;
                *(short *)(d + 0x2AC) = 1;
            } else {
                char *d = *(char **)((char *)o + 0x2B0);
                *(int *)(d + 0x2C0) = 3;
                *(short *)(d + 0x2AC) = 2;
            }
        } else if ((f & 0x4000) != 0) {
            char *d = *(char **)((char *)o + 0x2B0);
            *(int *)(d + 0x2C0) = 3;
            *(short *)(d + 0x2AC) = 5;
        }
    }
    {
        int n = *(int *)((char *)o + 0x2B8);
        if (n != 0) {
            /* (void **): &D_00741DC8 is an EspDataBank * here; func_00306CC8 takes a void ** */
            if (func_00306CC8((void **)&D_00741DC8, o->modelNo, n - 1, &res) == 0) {
                func_002D9F68(o, D_0044EDE8);
            }
            *(int *)(*(char **)((char *)o + 0x2B0) + 0x4D0) = res;
        }
    }
    if (*(float *)((char *)o + 0x2EC) != 1.0f || *(float *)((char *)o + 0x2F0) != 1.0f ||
        *(float *)((char *)o + 0x2F4) != 0.0f || *(float *)((char *)o + 0x2F8) != 0.0f) {
        func_0014D7D0(*(char **)((char *)o + 0x2B0));
        /* (char *): 0x2E9 has no field yet. */
        *(char *)((char *)o + 0x2E9) = 1;
    }
    {
        char *d = *(char **)((char *)o + 0x2B0);
        *(int *)(d + 0x254) |= 0x8000000;
    }
    {
        char *w = *(char **)((char *)o + 0x2B0);
        char *vt = *(char **)(w + 0x214);
        (*(void (**)(char *))(vt + 0x54))(w + *(short *)(vt + 0x50));
    }
    return 1;
}
