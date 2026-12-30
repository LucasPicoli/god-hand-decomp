/* sn-2.95.3-136 matched TU. C++ for cVecCtor; ret_ of the first spoke and the rotation vector
 * share 0x400 (0x14326C, 0x143304). */
extern "C" {

#include "godhand/cIDScreen4.h"
#include "godhand/cCoreSave.h"
#include "godhand/cIDBase.h"
#include "godhand/cIDManager.h"
#include "godhand/cScrSpriteDraw.h"
#include "godhand/cVec.h"
#include "godhand/cVecCtor.h"
#include "godhand/gpPoly.h"
#include "godhand/newlibString.h"
#include "godhand/sceVu0.h"

/* Draw the frame, then over it a textured arc of 33 points (the centre and 32 round it) that grows
 * with the level progress, queued through func_0015C410; then the main display and the gauge,
 * and the extra display while the vital is under a fifth of its maximum. */
__attribute__((section(".text.func_001430E8")))
void func_001430E8(cCockPlBar *self)
{
    cScrTexCfg cfg;
    cVec c;
    cVec p;
    float m[4][4];
    void *tex;
    float turn;
    int i;
    GpPolyFT4Pkt *pkt;

    cIDBase_trans(&self->frame);
    /* the step of one spoke at full progress: loaded here (0x14313C), scaled after the call
     * (0x1432C4) */
    turn = 0.115f;
    cfg.u0 = 0.87043f;
    cfg.v0 = 0.0f;
    cfg.u1 = 0.999999f;
    cfg.v1 = 0.06145f;
    cfg.mode = SCR_TEX_RECT;
    tex = cIDManager_getTexAddr_2ACE28(D_003C2388, 0x21);
    cVec_set4(&c, 46.0f, 394.0f, 0.0f, 1.0f);
    cVec_set4(&p, 5.0f, 40.0f, 0.0f, 1.0f);
    /* declared here: the constructor zeroes it after c and p are set (0x143210..0x143224) */
    cVecCtor vtx[SCR_FAN_VTX_NUM];
    float s[SCR_FAN_VTX_NUM];
    float t[SCR_FAN_VTX_NUM];

    vtx[0].x = c.x;
    vtx[0].y = c.y;
    vtx[0].z = c.z;
    s[0] = 0.0f;
    t[0] = 1.0f;
    {
        CVEC_TEMPS;

        CVEC_COPY(tmp_, &c);
        CVEC_ADD_TO(tmp_, &p);
        CVEC_COPY(ret_, &tmp_);
        vtx[1].x = ret_.x;
        vtx[1].y = ret_.y;
        vtx[1].z = ret_.z;
    }
    s[1] = 0.0f;
    t[1] = 0.0f;
    self->levelProgress = cCoreSave_getLevelProgress(&D_00569B70);
    turn *= self->levelProgress;
    func_003A52F0(m, 0, sizeof(m));
    m[0][0] = 1.0f;
    m[1][1] = 1.0f;
    m[2][2] = 1.0f;
    m[3][3] = 1.0f;
    {
        cVec rot;

        cVec_set4(&rot, 0.0f, 0.0f, turn, 1.0f);
        sceVu0RotMatrix(m, m, &rot.x);
    }
    for (i = 2; i < SCR_FAN_VTX_NUM; i++) {
        cVec_applyMatrix(&p, m);
        /* one pointer for x and y (0x143360, 0x143374) */
        cVec *v = &vtx[i];

        v->x = p.x * 0.9f + c.x;
        v->y = p.y + c.y;
        s[i] = self->levelProgress * ((i - 1.0f) / 31.0f);
        t[i] = 0.0f;
    }
    pkt = func_0015C410(vtx, s, t, SCR_FAN_VTX_NUM, 0x80808080, 1, tex,
                        D_003C11B0, 0x1CF0, &cfg, 6, 5);
    if (pkt != 0) {
        pkt->test.data = SCR_PKT_TAG;
    }
    cIDBase_trans(&self->base);
    cIDBase_trans(&self->gauge);
    /* (float): both are ints, and the ratio is a float */
    if ((float)cCoreSave_getVital(&D_00569B70) / cCoreSave_getVitalMax(&D_00569B70) < 0.2f) {
        cIDBase_trans(&self->extra);
    }
}

}
