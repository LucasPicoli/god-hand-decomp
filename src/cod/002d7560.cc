/* sn-2.95.3-136 matched TU. */
/* SN C++: as plain C, 568 for 572 instructions. */
extern "C" {
#include "godhand/cWorldLight.h"
#include "godhand/cArea.h"
#include "godhand/cGameObj.h"
#include "godhand/cSceAtManager.h"
#include "godhand/gameWork.h"
#include "godhand/lineGeom.h"
#include "godhand/player.h"
#include "godhand/ptrVec.h"
#include "godhand/rand.h"
#include "godhand/roomStart.h"
#include "godhand/cVec.h"
}

/* The bits of value that are in mask. Retail loads the mask once, before the loop (0x2D7C84), as
 * for an argument; with & written in place it is loaded inside: 574 for 572 instructions. */
static __inline__ int getBits(unsigned int value, unsigned int mask)
{
    return value & mask;
}

/* A point: x, y and z, with w 1. Retail loads the 1.0 inside the object loop (0x2D78CC); with
 * cVec_set4 and 1.0f passed in, 34 words differ. */
static __inline__ void setPoint(cVec *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

extern "C" {

/* The per-frame update, skipped while bit 0x4000 of flags5D8 or 0x80000 of flags5E0 is set: finds
 * the light area of the player and of each object, moves the fog toward its area's or the preset's,
 * removes lights whose time is up, steps a running fade and animates the lights marked for it. */
__attribute__((section(".text.cWorldLight_Move")))
void cWorldLight_Move(cWorldLight *self)
{
    int i;
    int k;                              /* retail keeps i in $s0 and this one in $s2 (0x2D7C74) */
    int num;

    if (GAME_FLAG_WORDS.flags5D8 & 0x4000) {
        return;
    }
    if (GAME_FLAG_WORDS.flags5E0 & 0x80000) {
        return;
    }

    /* the player's light area */
    self->areaId = 0;
    if (self->areaTbl != 0) {
        cGameObj *player = Getplayer();
        cVec pos;
        cVec point;

        CVEC_ZERO(pos);
        setPoint(&point, player->mtx[12], player->mtx[13], player->mtx[14]);
        cVec_copy3(&pos, &point);
        pos.y += 0.5f;
        for (i = 0; i < self->areaTbl->num; i++) {
            if (cArea_HitCheck_1F83E8(&self->areaTbl->ent[i].area, &pos.x) == 1) {
                self->areaId = self->areaTbl->ent[i].id;
                break;
            }
        }
    }

    /* fog moves 4% of the way to the area's entry, or to the preset's values */
    if (!(self->flags & WORLDLIGHT_FLAG_FADING)) {
        cWorldLightSlotEnt *fog = cWorldLight_getAreaFog(self);
        /* retail loads both before it tests fog (0x2D76C4 to 0x2D76DC) */
        float rate = 0.04f;
        float keep = 0.96f;

        if (fog == 0) {
            self->fogNear = self->fogNear * keep + self->f10[0] * rate;
            self->fogFar = self->fogFar * keep + self->f10[1] * rate;
            self->fogColor[0] = self->fogColor[0] * keep + self->head.b[4] * rate;
            self->fogColor[1] = self->fogColor[1] * keep + self->head.b[5] * rate;
            self->fogColor[2] = self->fogColor[2] * keep + self->head.b[6] * rate;
        } else {
            self->fogNear = self->fogNear * keep + fog->fogNear * rate;
            self->fogFar = self->fogFar * keep + fog->fogFar * rate;
            self->fogColor[0] = self->fogColor[0] * keep + fog->color[0] * rate;
            self->fogColor[1] = self->fogColor[1] * keep + fog->color[1] * rate;
            self->fogColor[2] = self->fogColor[2] * keep + fog->color[2] * rate;
        }
    }

    self->unk16134 = 0;
    self->unk16140 = 0xFF;
    self->unk1613C = 0xFF;
    self->unk16138 = 0xFF;

    /* each object's light area, kept in its lightOwner */
    {
        cVec pos;
        cVec point;
        cGameObj **it;

        CVEC_ZERO(pos);
        /* (cGameObj **): a PtrVec holds untyped pointers, and this one holds objects */
        for (it = (cGameObj **)D_00754C58.v->begin; it != (cGameObj **)D_00754C58.v->end; it++) {
            if (!func_002D74B8((*it)->actorId)) {
                continue;
            }
            if ((*it)->objFlags < 0) {
                continue;
            }
            if ((*it)->objFlags & GAMEOBJ_OBJ_SUSPEND) {
                continue;
            }
            (*it)->objFlags |= 0x200000;
            if ((*it)->objFlags & 0x80000) {
                continue;
            }
            /* (char *): func_002C3190 takes the owner untyped */
            if (!func_002C3190((char *)&D_005FEA60, (*it)->unk2FD)) {
                continue;
            }
            setPoint(&point, (*it)->mtx[12], (*it)->mtx[13], (*it)->mtx[14]);
            cVec_copy3(&pos, &point);
            pos.y += 0.5f;
            (*it)->lightOwner = 0;
            if (self->tbl != 0) {
                /* & 0xFF: retail masks the result (0x2D7954); without it, 17 words differ */
                if (cGameObj_idInRange(*it, 0x500, 0x600) & 0xFF) {
                    continue;
                }
                if ((*it)->kageFlags & 0x10000000) {
                    continue;
                }
                for (i = self->tbl->num - 1; i >= 0; i--) {
                    if (cArea_HitCheck_1F83E8(&self->tbl->ent[i].area, &pos.x)) {
                        (*it)->lightOwner = self->tbl->ent[i].id;
                    }
                }
            } else {
                (*it)->lightOwner = 0;  /* stored again, as retail does (0x2D79DC) */
            }
        }
    }

    Set_bg_mode(1, self->head.b[0], self->head.b[1], self->head.b[2]);

    /* timed lights: a light is removed when its count runs out; the last one takes its place */
    {
        /* retail keeps the address and adds each offset to it afterwards (0x2D7A48, 0x2D7A54);
         * with D_00604700 named in place, 88 words differ */
        cWorldLight *wl = &D_00604700;

        for (i = 0; i < WORLDLIGHT_LIGHT_NUM; i++) {
            if (wl->light[i].unk04 != 0 && --wl->light[i].unk04 == 0) {
                cWorldLight_CopyRec(&wl->light[i], &wl->light[wl->lightNum - 1]);
                wl->light[wl->lightNum - 1].state = WORLDLIGHT_LIGHT_FREE;
                wl->lightNum--;
            }
        }
    }

    self->unk16144 = self->unk16138;
    self->unk16148 = self->unk1613C;
    self->unk1614C = self->unk16140;

    if (self->flags & WORLDLIGHT_FLAG_FADING) {
        if (self->fadeFrames != 0) {
            /* (float): the quotient is a fraction (0x2D7BF8) */
            self->fadeT = (float)self->fadeFrame / self->fadeFrames;
            self->fadeFrame++;
        }
        func_002D8C60(self, self->fadeSlot, self->fadeT);
        if (self->fadeT >= 1.0f) {
            self->fadeT = 1.0f;
            cWorldLight_Light_curent_set(self, self->fadeSlot);
            func_002A2818(D_00586C00, self->fadeSlot);
            self->flags &= ~WORLDLIGHT_FLAG_FADING;
        }
    }

    num = cWorldLight_Get_LightNum(self);
    if (num >= WORLDLIGHT_EXTRA_NUM) {
        num = WORLDLIGHT_EXTRA_NUM;
    }
    for (k = 0; k < num; k++) {
        cWorldLightRec *light = cWorldLight_Get_LightData(self, k);
        cWorldLightExtra *fx = cWorldLight_getExtra(self, k);

        if (!getBits(light->flags, WORLDLIGHT_LIGHT_ANIM)) {
            continue;
        }
        switch (light->f60) {
        case 1:
            fx->speed += (fx->speedTo - fx->speed) * 0.05f;
            fx->value += (fx->valueTo - fx->value) * 0.05f;
            if (--fx->timer == 0) {
                fx->speedTo = F16toF32(light->f5C) + fRand1_1() * F16toF32(light->f62);
                fx->valueTo = (light->f5E + fRand1_1() * light->f61) / 100.0f;
                fx->timer = 20;
            }
            break;
        case 0:                         /* retail tests for 0 as well (0x2D7CD0) */
        default:
            fx->speed = F16toF32(light->f5C);
            fx->value = light->f5E / 100.0f;
            break;
        }
        /* degrees to radians, then to 256ths of a turn; minus and plus pi are both in the code
         * (0x2D7DDC, 0x2D7DE0). (int): the sum is done on integers (0x2D7DEC) */
        fx->phase += (int)((fx->speed * 0.017453292f - 3.1415927f + 3.1415927f)
                          / 6.2831855f * 256.0f);
    }
}

}
