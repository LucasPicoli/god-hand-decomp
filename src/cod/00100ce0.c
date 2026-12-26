/* sn-2.95.3-136 matched TU. */

#include "godhand/cGameObj.h"
#include "godhand/cloth.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"
#include "godhand/globals.h"

#define ACTOR_PARTNER    0x101      /* actorId of the object this function moves */
#define SEQ_F_HOVER      0x800      /* player seqFlags bit that asks for the hover */

/* The actor with id 0x101 as this function sees it. */
typedef struct cPartner {
    cGameObj base;
    char unk5B0[0x2050 - 0x5B0];
    CLOTH_INFO cloth;               /* 0x2050; the hover offset goes in its drift (0x20B0) */
    cGameObj *target;               /* 0x20D0 the actor it follows */
} cPartner;

#include "godhand/mtx.h"
extern float capVu0Sin(float a);
extern float Adjust_theta(float a);

/* While following the player with the hover bit set, place the hover offset
 * along the player's heading, scaled by a sine bob, then run the move. */
__attribute__((section(".text.cPartner_moveHover")))
void cPartner_moveHover(cPartner *self)
{
    float mtx[16] __attribute__((aligned(16)));
    cVec v;
    CVEC_TEMPS;
    float s;

    if (self->base.actorId == ACTOR_PARTNER) {
        cGameObj *pl;

        self->cloth.flag &= ~CLOTH_F_DRIFT;
        if (self->target != 0 && self->target->actorId == ACTOR_PLAYER) {
            pl = Getplayer();
            if (pl->seqFlags & SEQ_F_HOVER) {
                CVEC_ZERO(v);
                MtxInitRotY(mtx, pl->rot.y);
                v.x = D_003BC730;
                v.y = D_003BC734;
                v.z = D_003BC738;
                cVec_applyMatrix(&v, mtx);
                do { } while (0);   /* keeps &v out of a callee-saved register */
                cVec_unitOf(&tmp_, &v);
                VU0_LQC2(4, &tmp_, 0);
                VU0_SQC2_MEM(4, &ret_, 0);
                v.x = ret_.x;   /* operator=, its self-check folded away: v is not ret_ */
                v.y = ret_.y;
                v.z = ret_.z;
                s = (capVu0Sin(D_003BC740) + 1.0f) * 0.5f * D_003BC73C;
                D_003BC740 += D_003BC744;
                D_003BC740 = Adjust_theta(D_003BC740);
                CVEC_MUL_SCALAR(v, s);
                cVec_copy3(&self->cloth.drift, &v);
                self->cloth.flag |= CLOTH_F_DRIFT;
            }
        }
    }
    /* casts: a cGameObj starts with cObj's fields (cObjBase.h), and this actor's PEN_INFO records
     * are at 0x4D0, inside the cGameObj part */
    PenClothMove((cObj *)self, &self->cloth, (PEN_INFO *)((char *)self + sizeof(cObjBase)));
}
