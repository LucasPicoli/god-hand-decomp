/* sn-2.95.3-136 matched TU. */
#include "godhand/cCamManager.h"
#include "godhand/cCamera.h"
#include "godhand/cEm00.h"
#include "godhand/cIDBase.h"
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"

/* Updates the enemy's bar display (barAnim, 0x660). d is the
 * camera's view direction (target - eye, 0x28F5F8..0x28F61C) and v the direction from the
 * player to the enemy (0x28F620..0x28F680); dot is their cosine and len the distance
 * (capVu0Length, 0x28F670). With bit 4 of unk62C (0x28F6B4) unk644 is multiplied by 0.8,
 * or set to 0 below 0.0001 (0x28F6D4..0x28F6F8). Otherwise nothing more unless len is
 * below 10 and dot above -0.7 (0x28F708, 0x28F728). Then: entry 0's scale is 1
 * (0x28F790, 0x28F7AC); for dot between -0.7 and 0 (0x28F7A8, 0x28F7B8) its width and
 * alpha are (dot + 0.7) / 0.7, else for len above 4 (0x28F81C) the alpha is
 * (10 - len) / 6, else full, each times unk644 (0x28F7C0..0x28F89C). Entries 1 and 2 get
 * width hp / hpMax (0x28F93C, 0x28F958). unk63C decays by 0.7 each call (0x28F8B8); when
 * hp has changed since unk634 (0x28F8CC) it is set to 1 with unk638 = unk630 and unk634 =
 * hp (0x28F8E4..0x28F8FC), and once below 0.001 it is cleared and unk634, already equal to
 * hp, is stored again (0x28F920, 0x28F924).
 * Entry 3's width is unk638, and entries 2 and 3 take alpha unk63C (0x28F960..0x28F98C).
 * unk630 eases 7% toward hp / hpMax (0x28F990..0x28F9A8); h44 = id (0x28F9AC). By emNo
 * (0x28F9B0..0x28F9BC): 0x223 sets f40 and vecB (0.6, 0.55, 0) (0x28F9C4), 0x209 f40 and
 * (-0.3, -0.3, 0) (0x28F9F0), others f40 and (-0.3, 0.2, 0) (0x28FA3C). vecA = pos
 * (0x28FAA0..0x28FAC8), then the bar is moved and drawn (0x28FACC, 0x28FAD4). */
__attribute__((section(".text.func_0028F5B0")))
void func_0028F5B0(cEm00 *self, cVec *pos)
{
    cIDBaseEnt *w[4];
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
        if (self->unk62C & 4) {
            if (self->unk644 >= 0.0001f)
                self->unk644 *= 0.8f;
            else
                self->unk644 = 0.0f;
        }
        if (len < 10.0f && dot > -0.7f) {
            unsigned int col;
            float hpNow;
            float hp;
            int id;
            unsigned int col2;
            w[0] = cIDBase_getIDWork(self->barAnim, 0);
            w[1] = cIDBase_getIDWork(self->barAnim, 1);
            w[2] = cIDBase_getIDWork(self->barAnim, 2);
            w[3] = cIDBase_getIDWork(self->barAnim, 3);
            col = 0x80808080;
            col2 = 0x808080;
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
            hpNow = (float)self->hp;
            hp = hpNow / self->hpMax;
            self->unk63C *= 0.7f;
            if (self->unk634 != hpNow) {
                self->unk63C = 1.0f;
                self->unk638 = self->unk630;
                self->unk634 = hpNow;
            } else if (self->unk63C < 0.001f) {
                self->unk634 = hpNow;
                self->unk63C = 0.0f;
            }
            w[2]->sclX = hp;
            w[1]->sclX = hp;
            w[3]->sclX = self->unk638;
            col2 = (col2 & 0xFFFFFF) | ((int)(self->unk63C * 128.0f) << 24);
            w[2]->colorBase.word = col2;
            w[3]->colorBase.word = col2;
            self->unk630 -= (self->unk630 - hp) * 0.07f;
            id = self->id;
            self->barAnim->h44 = id;
            switch (self->emNo) {
            case 0x223:
                self->barAnim->f40 = 0.0096956f;
                cVec_set4(&p, 0.6f, 0.55f, 0.0f, 1.0f);
                CVEC_PUT((cVec *)self->barAnim->vecB, p);
                break;
            case 0x209:
                self->barAnim->f40 = 0.0144927f;
                cVec_set4(&p, -0.3f, -0.3f, 0.0f, 1.0f);
                CVEC_PUT((cVec *)self->barAnim->vecB, p);
                break;
            default:
                self->barAnim->f40 = 0.0144927f;
                cVec_set4(&p, -0.3f, 0.2f, 0.0f, 1.0f);
                CVEC_PUT((cVec *)self->barAnim->vecB, p);
                break;
            }
            CVEC_COPY(p, pos);
            CVEC_PUT((cVec *)self->barAnim->vecA, p);
            cIDBase_move(self->barAnim);
            cIDBase_trans(self->barAnim);
        }
    }
}
