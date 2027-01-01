/* sn-2.95.3-136 matched TU. */
/* SN C++: vec_scale takes a reference. Plain C with CVEC_MUL_SCALAR: 6 words differ (of 169). */
extern "C" {
#include "godhand/cEm00.h"
#include "godhand/cEm00Fn.h"
#include "godhand/cOmWeapon.h"
#include "godhand/cCoreSave.h"
#include "godhand/player.h"
#include "godhand/cSnd.h"
#include "godhand/rand.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

/* v *= s. With s by value, 6 words differ (of 169). */
static __inline__ void vec_scale(cVec *v, const float &s)
{
    CVEC_MUL_SCALAR(*v, s);
}

/* Throw weapon obj at the player from the enemy's child idx: aim at a jittered point 1.5 above
 * the player, with a faster throw on game level 5. Nothing happens when obj is 0 (0x26B264) or
 * the enemy has no such child (0x26B2A0). type, the weapon's CreateObj kind, is not read. */
__attribute__((section(".text.cEm00_throwWeaponAtPlayer")))
void cEm00_throwWeaponAtPlayer(cEm00 *self, void *obj, int type, int idx)
{
    int frame[3];                       /* cOmBase_childAtIdx's dead count store (0x26B278) */
    cVec target;
    cVec dir;
    CVEC_TEMPS;
    cOmWeapon *weapon;
    cParts *hand;
    float speed;

    /* (cOmWeapon *): the callers pass func_0026AA30's weapon (0x217920, 0x217938). */
    weapon = (cOmWeapon *)obj;
    if (weapon == 0) {
        return;
    }
    /* (cOmBase *): cEm00 starts with cOmBase's children and partNum (0x26B26C, 0x26B28C). */
    hand = cOmBase_childAtIdx((cOmBase *)self, frame, idx);
    if (hand == 0) {
        return;
    }
    cVec_zero(&target);
    cVec_zero(&dir);
    cVec_copy3(&target, Getplayer()->pos);
    target.x += fRand1_1() * 0.2f;
    target.y += fRand1_1() * 0.2f + 1.5f;
    target.z += fRand1_1() * 0.2f;
    CVEC_INIT_SUB(ret_, &target, hand->pos);
    cVec_copy3(&dir, &ret_);
    cVec_unitOf(&tmp_, &dir);
    CVEC_COPY(ret_, &tmp_);
    cVec_copy3(&dir, &ret_);
    speed = cCoreSave_getGameLevel(&D_00569B70) == 5 ? 0.9f : 0.6f;
    vec_scale(&dir, speed);
    /* (cObj *): SeCall takes the enemy as a cObj (0x26B44C). */
    cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x1E, (cObj *)self, 0, 0, 0, 0);
    cVec_copy3(weapon->base.pos, hand->pos);
    cVec_copy3(&weapon->base.posA, hand->pos);
    /* (cGameObj *): setThrow keeps the thrower as a cGameObj (0x26B4B4). */
    cOmWeapon_setThrow(weapon, &dir, (cGameObj *)self);
}

}
