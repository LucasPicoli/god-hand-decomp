/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 matched TU. */
#include "godhand/mtx.h"
#include "godhand/vu0.h"
#include "godhand/cNode.h"
#include "godhand/cWorldLight.h"
#include "godhand/espLight.h"

extern void func_002FBED0(void *self);
extern cWorldLightRec *cWorldLight_Get_LightData2(void *a0, int a1, int a2);
extern void cWorldLight_Del_LightData(void *a0, int a1, int a2);
extern void cWorldLight_Set_LightData(void *a0, void *a1);
extern float Adjust_theta(float f12);
extern void sceVu0ApplyMatrix(void *a0, void *a1, void *a2);
extern void StoreVecFromFieldB0_2B6160(void *dst, void *self);

__attribute__((section(".text.func_002E7E10")))
void func_002E7E10(EspLight *p)
{
    cVec buf[4] __attribute__((aligned(16)));
    cWorldLightRec *l;
    float *m;
    char *q;
    cVec *x;
    cVec *d;
    cVec *y;
    float fa, fb, fc;

    func_002FBED0(p);
    if (p->follow != 0) {
        VU0_LQC2(4, &p->ofs, 0x0);
        VU0_SQC2(4, buf, 0x0);
        l = cWorldLight_Get_LightData2(&D_00604700, p->lightId, p->lightKey);
        if (l == 0) return;
        m = p->mtx[0];
        /* (float): turnY is an integer number of degrees */
        p->rot.y = Adjust_theta(p->rot.y + (float)p->turnY * 0.0174532924f);
        MtxInitRotVec(m, &p->rot, 0);
        sceVu0ApplyMatrix(buf, m, buf);
        q = (char *)p->parent;          /* read by bytes below */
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
        cNode_setLocalTranslation(&p->node, buf);
    } else if (p->renew != 0) {
        StoreVecFromFieldB0_2B6160(buf, p);
        /* (cVec *): v10 is a float[4] in the record. */
        cVec_copy3((cVec *)p->rec.v10, buf);
        cWorldLight_Del_LightData(&D_00604700, p->lightId, p->lightKey);
        cWorldLight_Set_LightData(&D_00604700, &p->rec);
    }
}
