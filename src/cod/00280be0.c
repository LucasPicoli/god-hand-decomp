/* sn-2.95.3-136 matched TU. */

extern void LinkObj_callLockOn(void *a0);

/* sn-2.95.3-136 matched TU. */
#include "godhand/vu0.h"
#include "godhand/cObjBase.h"
#include "godhand/cNode.h"




static inline void cpy3(float *d, float *s)
{
    if (d != s) {
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
    }
}

__attribute__((section(".text.func_00280BE0")))
void func_00280BE0(char *p, char *par, int idx, float *v0p, float *v1p)
{
    cEffectParam s;
    unsigned char frame[0x10] __attribute__((aligned(16)));
    int b, b2;
    unsigned char ok, ok2;
    char *obj;
    char *o;
    float *sv;

    s.color.x = 1.0f;
    s.color.y = 1.0f;
    s.color.z = 1.0f;
    s.color.w = 1.0f;
    VU0_SQC2_VF0(&s, 0x10);
    VU0_SQC2_VF0(&s, 0x20);
    {
        float *q = &s.scale.x;
        s.scale.x = 1.0f;
        q[1] = 1.0f;
        q[2] = 1.0f;
        q[3] = 1.0f;
    }
    s.size = 1.0f;
    s.unk4C = -1;
    s.unk4F = 0xFF;
    s.unk44 = 0;
    s.flags = 0;
    s.unk4D = 0;
    s.unk4E = 0;
    s.unk50 = 0;
    VU0_SQC2_VF0(&s, 0x60);
    s.unk70 = 0;
    s.unk72 = 0;
    s.unk74 = 0;
    s.unk78 = 0;
    ok = ((*(int *)frame = b = *(unsigned char *)(par + 0x2B4)), (idx >= 0 && idx < b));
    if (ok) obj = *(char **)(*(char **)(par + 0x278) + idx * 4); else obj = 0;
    if (obj == 0) return;
    ok2 = ((*(int *)frame = b2 = *(unsigned char *)(p + 0x2B4)), (b2 != 0));
    if (ok2) o = **(char ***)(p + 0x278); else o = 0;
    if (o == 0) return;
    sv = *(float **)(o + 0xD0);
    *(int *)(o + 0x100) = 0;
    *(int *)(o + 0x104) = 0;
    *(int *)(o + 0x108) = 0;
    *(char **)(o + 0x148) = obj;
    cpy3(sv, v0p);
    cpy3((float *)(o + 0x100), v1p);
    *(int *)(p + 0x1584) = idx;
    *(char **)(p + 0x1580) = par;
    cpy3((float *)(p + 0x1590), v0p);
    cpy3((float *)(p + 0x15A0), v1p);
    cpy3((float *)(p + 0x110), (float *)(par + 0x110));
    s.size = *(float *)(p + 0x114);
    SetEffect(0xC2, 1, (cObj *)p, &s, 1, EFFECT_FOLLOW_OWNER);
}

/* sn-2.95.3-136 matched TU. */
#include "godhand/vu0.h"

extern int ChkLine(void *a0, void *a1, void *a2, int a3, int a4, int a5, int a6,
                   int a7, int a8, int a9, int a10, int a11, int a12);



#define FRAME ((char *)v - 0x30)

__attribute__((section(".text.func_002F9E80")))
void func_002F9E80(char *this)
{
    float v[4];
    unsigned char hold[0x10];
    cVec vc;
    float p60[4];
    float p70[4];
    char *o;
    int idx, b, obj;
    unsigned char ok;
    float one;
    float sv, d, lim, fac, h;
    float x, y, z;
    int n;

    o = *(char **)(this + 0x114);
    idx = *(int *)(this + 0x2B4);
    ok = ((*(int *)hold = b = *(unsigned char *)(o + 0x2B4)), (idx >= 0 && idx < b));
    if (ok) obj = *(int *)(*(int *)(o + 0x278) + idx * 4); else obj = 0;

    x = *(float *)(obj + 0xB0);
    y = *(float *)(obj + 0xB4);
    z = *(float *)(obj + 0xB8);
    one = 1.0f;
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = one;
    VU0_SQC2_VF0(FRAME, 0x50);
    VU0_LQC2(4, v, 0);
    VU0_SQC2(4, FRAME, 0x60);
    VU0_LQC2(4, v, 0);
    VU0_SQC2(4, FRAME, 0x70);
    h = *(float *)(this + 0x2B0) + one;
    n = 1;
    p60[1] = p60[1] + one;
    p70[1] = p70[1] - h;
    if (ChkLine(p60, p70, &vc, 0, 2, 0, 0, 0, 0, 0, 0, 0, n) == n) {
        char *r = *(char **)(this + 0x110);
        vc.y = vc.y + *(float *)(r + 0x140);
    }
    /* (cNode *): this is an untyped char *; its record starts with a node. */
    cNode_setLocalTranslation((cNode *)this, &vc);
    d = v[1] - vc.y;
    lim = *(float *)(this + 0x2B8);
    sv = *(float *)(this + 0x194);
    if (d < lim) {
        fac = 0.9f;
    } else {
        fac = one - (d - lim) / *(float *)(this + 0x2BC);
    }
    *(float *)(this + 0x194) = *(float *)(this + 0x194) * fac;
    LinkObj_callLockOn(this);
    *(float *)(this + 0x194) = sv;
}
