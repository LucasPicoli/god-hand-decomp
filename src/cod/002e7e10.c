/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 matched TU. */
#include "godhand/mtx.h"
#include "godhand/vu0.h"
#include "godhand/cNode.h"
#include "godhand/cWorldLight.h"

extern void func_002FBED0(void *self);
extern cWorldLightRec *cWorldLight_Get_LightData2(void *a0, int a1, int a2);
extern void cWorldLight_Del_LightData(void *a0, int a1, int a2);
extern void cWorldLight_Set_LightData(void *a0, void *a1);
extern float Adjust_theta(float f12);
extern void sceVu0ApplyMatrix(void *a0, void *a1, void *a2);
extern void StoreVecFromFieldB0_2B6160(void *dst, void *self);

__attribute__((section(".text.func_002E7E10")))
void func_002E7E10(char *p)
{
    cVec buf[4] __attribute__((aligned(16)));
    cWorldLightRec *l;
    char *m;
    char *q;
    cVec *x;
    cVec *d;
    cVec *y;
    float fa, fb, fc;

    func_002FBED0(p);
    if (*(unsigned char *)(p + 0x2CA) != 0) {
        VU0_LQC2(4, p + 0x2F0, 0x0);
        VU0_SQC2(4, buf, 0x0);
        l = cWorldLight_Get_LightData2(&D_00604700,  /* casts: fields of p, read as bytes */
                                       *(unsigned short *)(p + 0x2B2), *(int *)(p + 0x2B4));
        if (l == 0) return;
        m = p + 0x310;
        *(float *)(p + 0x304) = Adjust_theta(*(float *)(p + 0x304) + (float)*(unsigned char *)(p + 0x2CC) * 0.0174532924f);
        /* (float *), (const cVec *): p is an untyped char *; its rotation is at 0x300 and the
         * matrix m at 0x310. */
        MtxInitRotVec((float *)m, (const cVec *)(p + 0x300), 0);
        sceVu0ApplyMatrix(buf, m, buf);
        q = *(char **)(p + 0x350);
        x = &buf[2];
        y = &buf[3];
        fa = *(float *)(q + 0xB0);
        fb = *(float *)(q + 0xB4);
        fc = *(float *)(q + 0xB8);
        buf[2].x = fa;
        buf[2].y = fb;
        buf[2].z = fc;
        x->w = 1.0f;
        VU0_LQC2(4, x, 0x0);
        VU0_SQC2(4, buf, 0x30);
        VU0_VADD_XYZ_IP(buf, 0x30, buf);
        VU0_LQC2(4, y, 0x0);
        VU0_SQC2(4, buf, 0x10);
        /* (cVec *): v10 is a float[4] in the record. */
        d = (cVec *)l->v10;
        cVec_copy3(d, &buf[1]);
        /* (cNode *): p is an untyped char *; its record starts with a node. */
        cNode_setLocalTranslation((cNode *)p, buf);
    } else if (*(unsigned char *)(p + 0x2CD) != 0) {
        StoreVecFromFieldB0_2B6160(buf, p);
        /* (cVec *): the light's position inside the untyped p. */
        cVec_copy3((cVec *)(p + 0x370), buf);
        cWorldLight_Del_LightData(&D_00604700, *(unsigned short *)(p + 0x2B2), *(int *)(p + 0x2B4));
        cWorldLight_Set_LightData(&D_00604700, p + 0x360);
    }
}
