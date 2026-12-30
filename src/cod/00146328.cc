/* sn-2.95.3-136 matched TU. C++ for cVecCtor; ret_ of the first spoke and the rotation vector
 * share 0x400 (0x1464FC, 0x14656C). */
extern "C" {

#include "godhand/cIDBaseScreen.h"
#include "godhand/cIDManager.h"
#include "godhand/cScrSpriteDraw.h"
#include "godhand/cVecCtor.h"
#include "godhand/gpPoly.h"
#include "godhand/newlibString.h"
#include "godhand/sceVu0.h"

#define SCR_FAN_VTX_NUM 0x21

/* In phase 2 (retail 0x146370): draws extraA, then a fan of 33 vertices round the centre c
 * = (posX + 1.0, posY) of extraA's entry 0 (0x1463C4..0x146434): c, c + (0, -26.0), and 31
 * more, the offset turned by timer * 6.284 / D_003BD70C / 31 each time and scaled by 0.9 in
 * x and 0.99 in y (0x146590..0x146600), queued through func_0015C410 with texture 0xE; a
 * packet that comes back gets SCR_PKT_TAG (0x146664); then extraB is drawn. Then the rows:
 * in phase 2 with unk2A4 above 1.0, rows 2, 1, 0, 3, 4 (0x1466A0..0x1466C4); otherwise,
 * unless the phase is 0, rows 1, 0, 2, 3, 4 (0x1466D8..0x1466FC); in phase 0, none. */
__attribute__((section(".text.func_00146328")))
void func_00146328(cIDBaseScreen *self)
{
    if (self->phase == 2) {
        cScrTexCfg cfg;
        cVec c;
        cVec p;
        float m[4][4];
        void *tex;
        float angle;
        int i;
        GpPolyFT4Pkt *pkt;

        cIDBase_trans(&self->extraA.id);
        cfg.mode = SCR_TEX_RECT;
        cfg.u0 = 0.0f;
        cfg.v0 = 0.0f;
        cfg.u1 = 1.0f;
        cfg.v1 = 1.0f;
        tex = cIDManager_getTexAddr_2ACE28(D_003C2388, 0xE);
        cVec_set4(&c, cIDBase_getIDWork(&self->extraA.id, 0)->posX + 1.0f,
                  cIDBase_getIDWork(&self->extraA.id, 0)->posY, 0.0f, 1.0f);
        angle = (float)self->timer * 6.284f / (float)D_003BD70C / 31.0f;
        cVec_set4(&p, 0.0f, -26.0f, 0.0f, 1.0f);
        /* declared here: the constructor zeroes it after c and p are set (0x146494..0x1464AC) */
        cVecCtor vtx[SCR_FAN_VTX_NUM];
        float s[SCR_FAN_VTX_NUM];
        float t[SCR_FAN_VTX_NUM];

        vtx[0].x = c.x;
        vtx[0].y = c.y;
        vtx[0].z = c.z;
        s[0] = 1.0f;
        t[0] = 0.5f;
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
        func_003A52F0(m, 0, sizeof(m));
        m[0][0] = 1.0f;
        m[1][1] = 1.0f;
        m[2][2] = 1.0f;
        m[3][3] = 1.0f;
        {
            cVec rot;

            cVec_set4(&rot, 0.0f, 0.0f, angle, 1.0f);
            sceVu0RotMatrix(m, m, &rot.x);
        }
        for (i = 2; i < SCR_FAN_VTX_NUM; i++) {
            cVec_applyMatrix(&p, m);
            /* one pointer for x and y (0x1465D4, 0x1465E8) */
            cVec *v = &vtx[i];

            v->x = p.x * 0.9f + c.x;
            v->y = p.y * 0.99f + c.y;
            s[i] = 0.0f;
            t[i] = (float)(i - 2) / 31.0f;
        }
        pkt = func_0015C410(vtx, s, t, SCR_FAN_VTX_NUM, 0x80808080, 1, tex,
                            D_003C11B0, 0x1CF0, &cfg, 6, 5);
        if (pkt != 0) {
            pkt->test.data = SCR_PKT_TAG;
        }
        cIDBase_trans(&self->extraB.id);
    }
    if (self->phase == 2 && self->unk2A4 > 1.0f) {
        cIDBase_trans(&self->row[2].id);
        cIDBase_trans(&self->row[1].id);
        cIDBase_trans(&self->row[0].id);
        cIDBase_trans(&self->row[3].id);
        cIDBase_trans(&self->row[4].id);
    } else if (self->phase != 0) {
        cIDBase_trans(&self->row[1].id);
        cIDBase_trans(&self->row[0].id);
        cIDBase_trans(&self->row[2].id);
        cIDBase_trans(&self->row[3].id);
        cIDBase_trans(&self->row[4].id);
    }
}

}
