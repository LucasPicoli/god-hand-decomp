/* sn-2.95.3-136 matched TU. */
#include "godhand/cScrSpriteDraw.h"
#include "godhand/cIDManager.h"
#include "godhand/DogRace.h"
#include "godhand/cCollisionSolid.h"


/* sn-2.95.3-136 candidate. */
#include "godhand/vu0.h"

#include "godhand/drawPrim.h"
#include "godhand/gpPoly.h"

static __inline__ void SetVec4(float *d, float x, float y, float z)
{
    d[0] = x;
    d[1] = y;
    d[2] = z;
    d[3] = 1.0f;
}

static __inline__ void CopyVec3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

__attribute__((section(".text.func_001EDFD8")))
void func_001EDFD8(DogRaceList *self)
{
    cScrTexCfg cfg;
    float v[4][4];
    float ta[4];
    float tb[4];
    float tmp[4];
    void *tex;
    GpPolyFT4Pkt *r;
    char *z;
    int i;

    cfg.mode = SCR_TEX_RECT;
    z = (char *)v;
    i = 3;
    do {
        VU0_SQC2_VF0(z, 0x0);
        z += 0x10;
    } while (--i != -1);
    VU0_SQC2_VF0((char *)ta - 0xA0, 0xA0);
    VU0_SQC2_VF0((char *)ta - 0xA0, 0xB0);

    SetVec4(tmp, -1.0f, -1.0f, 0.0f);
    CopyVec3(ta, tmp);
    SetVec4(tmp, 513.0f, 448.0f, 0.0f);
    CopyVec3(tb, tmp);

    tex = cIDManager_getTexAddr(D_003C2388, 0x14, 1);

    SetVec4(v[0], ta[0], ta[1], 0.0f);
    SetVec4(v[1], tb[0], ta[1], 0.0f);
    SetVec4(v[2], ta[0], tb[1], 0.0f);
    SetVec4(v[3], tb[0], tb[1], 0.0f);

    cfg.u0 = 0.0f;
    cfg.v0 = 0.0f;
    cfg.u1 = 1.0f;
    cfg.v1 = 0.875f;

    r = Gp_draw_polyFT4(v, 0x80808080, 1, tex, D_003C11B0, 0x1CF0, &cfg, 0, 5);
    if (r != 0) {
        r->test.data = SCR_PKT_TAG;
    }
    cIDBase_trans(&self->id);
}

/* sn-2.95.3-136 candidate. */
#include "godhand/vu0.h"

__attribute__((section(".text.func_002BBBA0")))
int func_002BBBA0(cVec *a0, float r, void *a1, cVec *size)
{
    cVec buf[9];
    cVec *p;
    float *v1;
    float *v2;
    float *v3;
    float *v4;
    float *v5;
    float *v6;
    float *v7;
    float w;
    float t;
    int i;

    p = buf;
    i = 7;
    do {
        VU0_SQC2_VF0(p, 0x0);
        p++;
    } while (--i != -1);

    VU0_LQC2(4, size, 0x0);
    VU0_SQC2(4, buf, 0x80);
    t = 0.5f;
    VU0_LQC2(4, buf, 0x80);
    VU0_LOAD_SCALAR(5, t);
    VU0_VMULX_XYZ(4, 4, 5);
    VU0_SQC2(4, buf, 0x80);

    v1 = &buf[1].x;
    v2 = &buf[2].x;
    v3 = &buf[3].x;
    v4 = &buf[4].x;
    v5 = &buf[5].x;
    v6 = &buf[6].x;
    v7 = &buf[7].x;
    w = size->y;

    {
        float xx = buf[8].x;
        float zz = buf[8].z;
        buf[0].x = -xx;
        buf[0].y = 0.0f;
        buf[0].z = -zz;
        v1[0] = xx;
        v1[1] = 0.0f;
        v1[2] = -zz;
    }
    {
        float xx = buf[8].x;
        float zz = buf[8].z;
        v2[0] = -xx;
        v2[1] = 0.0f;
        v2[2] = zz;
    }
    {
        float xx = buf[8].x;
        float zz = buf[8].z;
        v3[0] = xx;
        v3[1] = 0.0f;
        v3[2] = zz;
    }
    {
        float xx = buf[8].x;
        float zz = buf[8].z;
        v4[0] = -xx;
        v4[1] = w;
        v4[2] = -zz;
    }
    {
        float xx = buf[8].x;
        float zz = buf[8].z;
        v5[0] = xx;
        v5[1] = w;
        v5[2] = -zz;
    }
    {
        float xx = buf[8].x;
        float zz = buf[8].z;
        v6[0] = -xx;
        v6[1] = w;
        v6[2] = zz;
    }
    {
        float xx = buf[8].x;
        float zz = buf[8].z;
        v7[0] = xx;
        v7[1] = w;
        v7[2] = zz;
    }

    return func_002BB760(a0, r, a1, buf);
}

/* sn-2.95.3-136 candidate. */
#include "godhand/vu0.h"

__attribute__((section(".text.func_002BD6A8")))
int func_002BD6A8(void *a0, cVec *a1, void *a2, cVec *size)
{
    cVec buf[9];
    cVec *p;
    float *v1;
    float *v2;
    float *v3;
    float *v4;
    float *v5;
    float *v6;
    float *v7;
    float w;
    float t;
    int i;

    p = buf;
    i = 7;
    do {
        VU0_SQC2_VF0(p, 0x0);
        p++;
    } while (--i != -1);

    VU0_LQC2(4, size, 0x0);
    VU0_SQC2(4, buf, 0x80);
    t = 0.5f;
    VU0_LQC2(4, buf, 0x80);
    VU0_LOAD_SCALAR(5, t);
    VU0_VMULX_XYZ(4, 4, 5);
    VU0_SQC2(4, buf, 0x80);

    v1 = &buf[1].x;
    v2 = &buf[2].x;
    v3 = &buf[3].x;
    v4 = &buf[4].x;
    v5 = &buf[5].x;
    v6 = &buf[6].x;
    v7 = &buf[7].x;
    w = size->y;

    {
        float xx = buf[8].x;
        float zz = buf[8].z;
        buf[0].x = -xx;
        buf[0].y = 0.0f;
        buf[0].z = -zz;
        v1[0] = xx;
        v1[1] = 0.0f;
        v1[2] = -zz;
    }
    {
        float xx = buf[8].x;
        float zz = buf[8].z;
        v2[0] = -xx;
        v2[1] = 0.0f;
        v2[2] = zz;
    }
    {
        float xx = buf[8].x;
        float zz = buf[8].z;
        v3[0] = xx;
        v3[1] = 0.0f;
        v3[2] = zz;
    }
    {
        float xx = buf[8].x;
        float zz = buf[8].z;
        v4[0] = -xx;
        v4[1] = w;
        v4[2] = -zz;
    }
    {
        float xx = buf[8].x;
        float zz = buf[8].z;
        v5[0] = xx;
        v5[1] = w;
        v5[2] = -zz;
    }
    {
        float xx = buf[8].x;
        float zz = buf[8].z;
        v6[0] = -xx;
        v6[1] = w;
        v6[2] = zz;
    }
    {
        float xx = buf[8].x;
        float zz = buf[8].z;
        v7[0] = xx;
        v7[1] = w;
        v7[2] = zz;
    }

    return func_002BD4B0(a0, a1, a2, buf);
}
