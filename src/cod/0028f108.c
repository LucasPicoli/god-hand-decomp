/* sn-2.95.3-136 matched TU. */
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"
#include "godhand/cEm00.h"
#include "godhand/cIDBase.h"
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"

/* Places and fades the enemy's HUD bar (barAnim, 0x660). d is the camera's view direction
 * (target - eye, 0x28F158..0x28F17C) and v the direction from the player to the enemy
 * (0x28F184..0x28F1DC); dot is their cosine and len the player's distance. Puts the bar's
 * vecB at (-0.3, 0.2, 0) (0x28F23C). With bit 4 of unk62C (0x28F260) unk644 is multiplied
 * by 0.8, or set to 0 below 0.0001 (0x28F280). When unk630 is above 0.001, len below 10 and
 * dot above -0.7 (0x28F2BC, 0x28F2D8, 0x28F2F8), it sets the bar: entry 0's scale to 1;
 * for dot between -0.7 and 0 (0x28F358, 0x28F368) its width and alpha to
 * (dot + 0.7) / 0.7, else for len above 4 (0x28F3CC) alpha (10 - len) / 6, else full
 * alpha, each times unk644 (0x28F38C..0x28F430); entry 1's width to hp / hpMax, entry
 * 2's to unk630, which then eases 7% toward it (0x28F45C..0x28F4AC); h44 to id; f40 and
 * vecB's x (-0.35 for emNo 0x209, -0.3 else, 0x28F4B8; each arm stores f40, 0x28F4DC and
 * 0x28F4F8); vecA to pos (0x28F544); then
 * moves and draws the bar (0x28F570, 0x28F578). */
__attribute__((section(".text.func_0028F108")))
void func_0028F108(cEm00 *self, cVec *pos)
{
    cIDBaseEnt *w[3];
    cGameObj *pl = Getplayer();
    struct cCamera *cam = D_005CAFF0[0];
    cVec d;
    {
        cVec tmp_;
        CVEC_INIT_SUB_AT(d, &cam->target, &cam->eye);
    }
    sceVu0Normalize(&d, &d);
    {                                   /* v takes the slot of the block above (0x20(sp)) */
        cVec v;
        cVec p;
        float len;
        float dot;

        {
            cVec tmp_;
            CVEC_INIT_SUB(v, self->pos, cGameObj_getWorldPos(&p, pl));
        }
        len = capVu0Length(&v.x);
        sceVu0Normalize(&v, &v);
        dot = d.x * v.x + d.y * v.y + d.z * v.z;
        cVec_set4(&p, -0.3f, 0.2f, 0.0f, 1.0f);
        CVEC_PUT((cVec *)self->barAnim->vecB, p);
        if (self->unk62C & 4) {
            if (self->unk644 >= 0.0001f)
                self->unk644 *= 0.8f;
            else
                self->unk644 = 0.0f;
        }
        if (self->unk630 > 0.001f && len < 10.0f && dot > -0.7f) {
            unsigned int col;
            float hp;
            int id;
            w[0] = cIDBase_getIDWork(self->barAnim, 0);
            w[1] = cIDBase_getIDWork(self->barAnim, 1);
            w[2] = cIDBase_getIDWork(self->barAnim, 2);
            col = 0x80808080;
            w[0]->sclX = 1.0f;
            w[0]->sclY = 1.0f;
            if (dot < 0.0f && dot > -0.7f) {
                float f = (dot + 0.7f) / 0.7f;
                col = (col & 0xFFFFFF) | ((int)(f * 128.0f * self->unk644) << 24);
                w[0]->sclX = f;
            } else if (len > 4.0f) {
                col = (col & 0xFFFFFF)
                      | ((int)((10.0f - len) / 6.0f * 128.0f * self->unk644) << 24);
            } else {
                col = (col & 0xFFFFFF) | ((int)(self->unk644 * 128.0f) << 24);
            }
            w[0]->colorBase.word = col;
            hp = (float)self->hp / self->hpMax;
            w[1]->sclX = hp;
            w[2]->sclX = self->unk630;
            self->unk630 -= (self->unk630 - hp) * 0.07f;
            id = self->id;
            self->barAnim->h44 = id;
            if (self->emNo == 0x209) {
                self->barAnim->f40 = 0.00724635f;
                cVec_set4(&p, -0.35f, 0.2f, 0.0f, 1.0f);
                CVEC_PUT((cVec *)self->barAnim->vecB, p);
            } else {
                self->barAnim->f40 = 0.00724635f;
                cVec_set4(&p, -0.3f, 0.2f, 0.0f, 1.0f);
                CVEC_PUT((cVec *)self->barAnim->vecB, p);
            }
            CVEC_COPY(p, pos);
            CVEC_PUT((cVec *)self->barAnim->vecA, p);
            cIDBase_move(self->barAnim);
            cIDBase_trans(self->barAnim);
        }
    }
}
