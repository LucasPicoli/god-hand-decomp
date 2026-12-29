/* sn-2.95.3-136 matched TU. */
/* 0x26DB00, 1880 bytes, enemy (cEm00): creates a thrown object (cOmbe) and returns if there is
 * none. type (0..6, others as 0) picks the throw kind 0x21..0x28 and where it starts: a part of
 * sub1 (types 0, 2, 4), a part of the enemy (1), 0.3 up and 0.4 back through a part's matrix (3,
 * the part by side), or midway between parts 9 and 14 (5 and 6); without that part or sub1 it
 * starts at the enemy, or for 5 and 6 without part 14 at part 9 if present. y is the player's,
 * except for type 0 without sub1. Types 0, 3 and 6 play two sounds. The object gets its initial
 * call, a zero rotation and, through cOmbe_SetSpeed, a zero speed; its yaw is the enemy's, plus
 * neckYaw for type 1 when its part exists. side picks the kind for type 1 (0x22 for nonzero) and
 * the part for type 3. */
/* sn-2.95.3-136, SN C++: retail gives each block its own vector slots; as plain C, 466 for 470
 * instructions. */
extern "C" {
#include "godhand/cEm00.h"
#include "godhand/cOmbe.h"
#include "godhand/player.h"
#include "godhand/cSnd.h"
#include "godhand/cCamera.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/vecInline.h"
}

extern "C" {

#define EM_THROWN_KIND 0x3BE            /* CreateObj kind of the thrown object (cOmbe) */

/* r = *a * s through the temporary t. cVec.h's forms share one ret_/tmp_ pair; retail gives these
 * arms their own slots.
 * With CVEC_INIT_MUL_S, 40 words of 470 differ (0x26DF9C..0x26DFE8). */
#define EM_VEC_SCALE(r, t, a, s)                                \
    {                                                           \
        cVec *a_ = (a);                                         \
        float s_ = (s);                                         \
        cVec *t_ = &(t);                                        \
                                                                \
        VU0_LQC2(4, a_, 0);                                     \
        VU0_SQC2_MEM(4, &(t), 0);                               \
        VU0_VSCALE_XYZ_MEM(&(t), 0, s_);                        \
        VU0_LQC2(4, t_, 0);                                     \
        VU0_SQC2_MEM(4, &(r), 0);                               \
    }

__attribute__((section(".text.func_0026DB00")))
void func_0026DB00(cEm00 *self, int type, int side)
{
    cVec pos;
    cVec speed;
    cVec ofs;
    cGameObj *player;
    cGameObj *obj;
    /* part serves every lookup but case 6's second, which retail keeps in v0 (part2 below): with
     * part there too, 4 words of 470 differ */
    cOmBase *part;
    float yaw;
    int throwType;

    player = Getplayer();
    obj = CreateObj(EM_THROWN_KIND, 0xFFFF);
    if (obj == 0)
        return;
    CVEC_ZERO(pos);
    CVEC_ZERO(speed);
    CVEC_ZERO(ofs);
    /* retail clears speed twice */
    speed.x = 0.0f;
    speed.y = 0.0f;
    speed.z = 0.0f;
    yaw = self->rot.y;
    cVec_copy3(&pos, self->pos);
    switch (type) {
    case 0:
    default:
        if (self->sub1 != 0) {
            int frame[3];
            /* (cGameObj *), here and in each case: cEm00 and sub1 start with cGameObj's fields */
            part = cGameObj_childAt((cGameObj *)self->sub1, frame, 14);

            if (part != 0) {
                cVec_copy3(&pos, part->pos);
            }
            pos.y = player->pos->y;
        }
        cSnd_SeCall(&D_005FEE00, 2, 0x11C, &pos.x, 0, 0);
        throwType = 0x23;
        cSnd_SeCall(&D_005FEE00, 2, 0x123, &pos.x, 0, 0);
        break;
    case 1: {
        int frame[3];
        part = cGameObj_childAt((cGameObj *)self, frame, 16);

        if (part != 0) {
            cVec_copy3(&pos, part->pos);
            yaw = Adjust_theta(yaw + self->neckYaw);
        }
        pos.y = player->pos->y;
        throwType = 0x21;
        if (side) {
            throwType = 0x22;
        }
        break;
    }
    case 2:
        if (self->sub1 != 0) {
            int frame[3];
            part = cGameObj_childAt((cGameObj *)self->sub1, frame, 14);

            if (part != 0) {
                cVec_copy3(&pos, part->pos);
            }
            pos.y = player->pos->y;
        }
        pos.y = player->pos->y;
        throwType = 0x24;
        break;
    case 3:
        /* The braces set each dead-store slot's scope, here and in cases 5 and 6. With neither
         * of the two arms below scoping its slot this way, 466 for 470 instructions; in cases 5
         * and 6 with one array per lookup, 57 words of 470 differ. */
        if (side) {
            {
                int frame[3];

                part = cGameObj_childAt((cGameObj *)self, frame, 28);
            }
            if (part != 0) {
                CVEC_TEMPS;

                ofs.x = 0.0f;
                ofs.y = 0.3f;
                ofs.z = -0.4f;
                /* CVEC_SET_APPLY for this and the next line: 472 for 470 instructions */
                CVEC_APPLY(part->mtx, &ofs);
                CVEC_FROM_RET(pos);
            }
        } else {
            {
                int frame[3];

                part = cGameObj_childAt((cGameObj *)self, frame, 22);
            }
            if (part != 0) {
                CVEC_TEMPS;

                ofs.x = 0.0f;
                ofs.y = 0.3f;
                ofs.z = -0.4f;
                CVEC_APPLY(part->mtx, &ofs);
                CVEC_FROM_RET(pos);
            }
        }
        pos.y = player->pos->y;
        cSnd_SeCall(&D_005FEE00, 2, 0x11C, &pos.x, 0, 0);
        throwType = 0x25;
        cSnd_SeCall(&D_005FEE00, 2, 0x123, &pos.x, 0, 0);
        break;
    case 4:
        if (self->sub1 != 0) {
            int frame[3];
            part = cGameObj_childAt((cGameObj *)self->sub1, frame, 8);

            if (part != 0) {
                cVec_copy3(&pos, part->pos);
            }
            pos.y = player->pos->y;
        }
        pos.y = player->pos->y;
        throwType = 0x26;
        break;
    case 5: {
        {
            int frame[3];

            part = cGameObj_childAt((cGameObj *)self, frame, 9);
        }
        if (part != 0) {
            cVec_copy3(&pos, part->pos);
        }
        {
            int frame[3];

            part = cGameObj_childAt((cGameObj *)self, frame, 14);
        }
        if (part != 0) {
            cVec ret_;
            cVec a;
            cVec b;
            cVec tmp_;

            EM_VEC_SCALE(a, b, &pos, 0.5f);
            EM_VEC_SCALE(b, tmp_, part->pos, 0.5f);
            CVEC_SET_ADD(pos, &a, &b);
        }
        pos.y = player->pos->y;
        throwType = 0x27;
        break;
    }
    case 6: {
        cOmBase *part2;

        {
            int frame[3];

            part = cGameObj_childAt((cGameObj *)self, frame, 9);
        }
        if (part != 0) {
            cVec_copy3(&pos, part->pos);
        }
        {
            int frame[3];

            part2 = cGameObj_childAt((cGameObj *)self, frame, 14);
        }
        if (part2 != 0) {
            cVec ret_;
            cVec a;
            cVec b;
            cVec tmp_;

            EM_VEC_SCALE(a, b, &pos, 0.5f);
            EM_VEC_SCALE(b, tmp_, part2->pos, 0.5f);
            CVEC_SET_ADD(pos, &a, &b);
        }
        pos.y = player->pos->y;
        cSnd_SeCall(&D_005FEE00, 2, 0x11C, &pos.x, 0, 0);
        throwType = 0x28;
        cSnd_SeCall(&D_005FEE00, 2, 0x123, &pos.x, 0, 0);
        break;
    }
    }
    /* (char *): the method table's deltas are in bytes */
    cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta);
    cVec_copy3(obj->pos, &pos);
    cVec_copy3(&obj->posA, obj->pos);
    vec3_set(&obj->rot.x, 0.0f, 0.0f, 0.0f);
    /* (cOmbe *): CreateObj returns cGameObj *, and kind EM_THROWN_KIND is a cOmbe */
    cOmbe_SetSpeed((cOmbe *)obj, (cGameObj *)self, &speed, throwType);
    obj->rot.y = yaw;
}
}
