/* sn-2.95.3-136 matched TU. */

/* SN ProDG ee-gcc 2.95.3 matched TU. */

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;


extern void *StoreVecFromFieldB0_2B6160(void *dst, void *self);
extern void *CopyVec16From20_B62E0(void *dst, char *self);
extern void cNode_setLocalScale(void *self, void *v);

extern void func_002D9F68(void *, int, ...);
extern void ForwardToAllNodes_14D700(void *self, long mask, int flag);
extern void cObj_setMeshValue(void *a0, long a1);

extern float func_0031D108(void *p);
extern int setMotionInfo(void *a0, int a1, int a2, int a3, float f12, float f13, int t0);
extern int moveMotion(void *a0);
extern int D_0044F150[];
extern int D_0044F178[];
extern int D_00741DC8[];

static __inline__ void cpv(float *d, float *s)
{
    if (d != s) {
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
    }
}

__attribute__((section(".text.cFxModel_setup")))
int cFxModel_setup(void *arg, char *m)
{
    Vec4 a;
    Vec4 b;
    int c;
    char *s1 = (char *)arg;
    int x;
    int sel;
    int k;
    long msk;
    float f;
    float fk;

    *(float *)(s1 + 0x2E0) = *(float *)(m + 0x40);
    m = *(char **)(s1 + 0x110);
    *(int *)(s1 + 0x2B4) = *(unsigned char *)(m + 0x12E);
    *(int *)(s1 + 0x2B8) = *(char *)(m + 0x18E);
    *(char *)(s1 + 0x2DC) = *(unsigned char *)(m + 0x18F);
    if (func_002F4290(s1) == 0) {
        return 0;
    }
    *(int *)(s1 + 0x11C) = *(int *)(s1 + 0x11C) & 0xBFFFFFFF;
    {
    char *q0 = *(char **)(s1 + 0x2B0);
    StoreVecFromFieldB0_2B6160(&a, s1);
    cpv(*(float **)(q0 + 0xF0), &a.x);
    }
    CopyVec16From20_B62E0(&a, s1);
    a.z = a.x;
    cNode_setLocalScale(s1, &a);
    cpv((float *)(*(char **)(s1 + 0x2B0) + 0x110), &a.x);
    func_002B60D0(&b, s1);
    cpv((float *)(*(char **)(s1 + 0x2B0) + 0x100), &b.x);
    *(float *)(*(char **)(s1 + 0x2B0) + 0x240) = *(float *)(s1 + 0x188);
    *(float *)(*(char **)(s1 + 0x2B0) + 0x244) = *(float *)(s1 + 0x18C);
    *(float *)(*(char **)(s1 + 0x2B0) + 0x248) = *(float *)(s1 + 0x190);
    *(float *)(*(char **)(s1 + 0x2B0) + 0x24C) = *(float *)(s1 + 0x194);
    sel = *(unsigned char *)(s1 + 0x247);
    switch (sel) {
    case 0:
        msk = 0x8000000044L;
        break;
    case 1:
        msk = 0x8000000048L;
        break;
    case 2:
        msk = 0x80000000A1L;
        break;
    case 3:
        msk = 0x8000000041L;
        break;
    case 4:
        msk = 0x8000000068L;
        break;
    case 5:
        msk = 0x80000000A4L;
        break;
    case 6:
        msk = 0x8000000009L;
        break;
    case 7:
        msk = 0x8000000042L;
        break;
    case 8:
        msk = 0x8000000006L;
        break;
    default:
        func_002D9F68(s1, (int)D_0044F150, *(unsigned char *)(s1 + 0x102), sel);
        return 0;
    }
    ForwardToAllNodes_14D700(*(void **)(s1 + 0x2B0), msk, 0);
    ForwardToAllNodes_14D700(*(void **)(s1 + 0x2B0), msk, 1);
    if (*(int *)(s1 + 0x11C) & 0x80000) {
        cObj_setMeshValue(*(void **)(s1 + 0x2B0), 0x51011L);
    }
    x = *(int *)(s1 + 0x11C);
    if (x & 0x2000) {
        if (x & 0x4000) {
            char *q1 = *(char **)(s1 + 0x2B0);
            *(int *)(q1 + 0x2C0) = 3;
            *(short *)(q1 + 0x2AC) = 1;
        } else {
            char *q2 = *(char **)(s1 + 0x2B0);
            *(int *)(q2 + 0x2C0) = 3;
            *(short *)(q2 + 0x2AC) = 2;
        }
    } else if (x & 0x4000) {
        char *q3 = *(char **)(s1 + 0x2B0);
        *(int *)(q3 + 0x2C0) = 3;
        *(short *)(q3 + 0x2AC) = 5;
    }
    if (*(int *)(s1 + 0x2B8) != 0) {
        if (func_00306CC8(D_00741DC8, *(int *)(s1 + 0x2B4),
                          *(int *)(s1 + 0x2B8) - 1, &c) == 0) {
            func_002D9F68(s1, (int)D_0044F178);
        }
        *(int *)(*(char **)(s1 + 0x2B0) + 0x4D0) = c;
        *(char *)(*(char **)(s1 + 0x2B0) + 0x4D4) = 1;
    }
    f = 1.0f;
    if (*(int *)(*(char **)(s1 + 0x2B0) + 0x4D0) != 0) {
        f = 1.0f / (float)*(unsigned short *)(*(int *)(*(char **)(s1 + 0x2B0) + 0x4D0) + 4);
    }
    {
    char *mm = *(char **)(s1 + 0x110);
    *(float *)(s1 + 0x2C0) = *(float *)(mm + 0x13C) * f;
    *(float *)(s1 + 0x2C4) = *(float *)(mm + 0x140) * f * 0.1f;
    *(float *)(s1 + 0x2C8) = *(float *)(mm + 0x144) * f;
    *(float *)(s1 + 0x2CC) = *(float *)(mm + 0x148) * f;
    *(float *)(s1 + 0x2D0) = *(float *)(mm + 0x14C) * f * 0.1f;
    *(float *)(s1 + 0x2D4) = *(float *)(mm + 0x150) * f;
    }
    f = func_0031D108(s1 + 0x220);
    *(float *)(s1 + 0x2D8) = *(float *)(s1 + 0x2C8) + *(float *)(s1 + 0x2D4) * f;
    *(float *)(s1 + 0x2C0) = *(float *)(s1 + 0x2C0) + *(float *)(s1 + 0x2CC);
    *(float *)(s1 + 0x2C4) = *(float *)(s1 + 0x2C4) + *(float *)(s1 + 0x2D0);
    k = 0;
    if (*(int *)(*(char **)(s1 + 0x2B0) + 0x4D0) != 0) {
        k = *(unsigned short *)(*(int *)(*(char **)(s1 + 0x2B0) + 0x4D0) + 4) - 1;
    }
    fk = (float)(unsigned int)k * *(float *)(s1 + 0x2D8);
    if (1.0f < *(float *)(s1 + 0x2D8)) {
        *(float *)(s1 + 0x2D8) = 1.0f;
    }
    if (*(float *)(s1 + 0x2D8) < 0.0f) {
        *(float *)(s1 + 0x2D8) = 0.0f;
    }
    {
    char *q4 = *(char **)(s1 + 0x2B0);
    setMotionInfo(q4, *(int *)(q4 + 0x4D0), 0, 0, 0.0f, fk, 0);
    }
    moveMotion(*(void **)(s1 + 0x2B0));
    *(int *)(*(char **)(s1 + 0x2B0) + 0x254) |= 0x08000000;
    {
        char *q5 = *(char **)(s1 + 0x2B0);
        char *vt = *(char **)(q5 + 0x214);
        int off = *(short *)(vt + 0x50);
        void (*fp)() = *(void (**)())(vt + 0x54);
        fp(q5 + off);
    }
    return 1;
}
