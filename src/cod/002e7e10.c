/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 matched TU. */
#include "godhand/mtx.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/cNode.h"
#include "godhand/cWorldLight.h"
#include "godhand/espLight.h"
#include "godhand/sceVu0.h"
#include "godhand/cObjBaseFn.h"
#include "godhand/cCamera.h"
#include "godhand/espNodeFn.h"

extern cWorldLightRec *cWorldLight_Get_LightData2(void *a0, int a1, int a2);

__attribute__((section(".text.func_002E7E10")))
void func_002E7E10(EspLight *p)
{
    cVec pos;
    cVec lightPos;
    cVec parentPos;
    cVec sum;
    cVec *sumAt;
    cWorldLightRec *l;
    char *q;

    func_002FBED0(p);
    if (p->follow != 0) {
        CVEC_COPY(pos, &p->ofs);
        l = cWorldLight_Get_LightData2(&D_00604700, p->lightId, p->lightKey);
        if (l == 0) return;
        /* (float): turnY is an integer number of degrees */
        p->rot.y = Adjust_theta(p->rot.y + (float)p->turnY * 0.0174532924f);
        MtxInitRotVec(p->mtx[0], &p->rot, 0);
        sceVu0ApplyMatrix(&pos, p->mtx[0], &pos);
        q = (char *)p->parent;          /* read by bytes below */
        cVec_set4(&parentPos, *(float *)(q + 0xB0), *(float *)(q + 0xB4), *(float *)(q + 0xB8),
                  1.0f);
        /* lightPos = parentPos + pos; retail copies the sum through an address it forms before
         * the addition (0x2E7EC0, 0x2E7EF8). With CVEC_INIT_ADD, 103 for 102 instructions. */
        sumAt = &sum;
        CVEC_COPY(sum, &parentPos);
        CVEC_ADD_TO(sum, &pos);
        CVEC_COPY(lightPos, sumAt);
        /* (cVec *): v10 is a float[4] in the record. */
        cVec_copy3((cVec *)l->v10, &lightPos);
        cNode_setLocalTranslation(&p->anim.base, &pos);
    } else if (p->renew != 0) {
        pos = StoreVecFromFieldB0_2B6160(p);
        /* (cVec *): v10 is a float[4] in the record. */
        cVec_copy3((cVec *)p->rec.v10, &pos);
        cWorldLight_Del_LightData(&D_00604700, p->lightId, p->lightKey);
        cWorldLight_Set_LightData(&D_00604700, &p->rec);
    }
}
