/* sn-2.95.3-136 matched TU. */
/* SN C++: compiled as plain C, 113 of retail's 665 words differ. C++ gives the frame: steps 1, 3
 * and 5 build their vectors in slots that start at 0x80 and overlap the entry's partNum copy
 * (step 1: spare at 0x80, vectors at 0x90 and 0xA0, 0x1CA724..0x1CA790; step 3: 0x80 and 0x90,
 * 0x1CA95C..0x1CAA64; step 5: 0x80..0xC0, 0x1CAD40..0x1CADA4). */
extern "C" {

#include "godhand/cOmWeapon.h"
#include "godhand/cDamageGive.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCoreSave.h"
#include "godhand/cEmManage.h"
#include "godhand/cObjBase.h"
#include "godhand/cSnd.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

/* The squared length of *v through an inline call: retail loads &dir and &d into $a0 at each
 * call (0x1CAB4C, 0x1CADAC) and again for the length inside cVec_unitOf (0x1CAB80,
 * 0x1CADF4). With a direct capVu0LengthSq call cc1 keeps the address in one saved register
 * for both calls. */
static __inline__ float cVec_lengthSq(cVec *v)
{
    return capVu0LengthSq(v);
}

/* Part 0 turns by rate * pi/3 about y, wrapped by Adjust_theta (0x1CA728..0x1CA74C). */
#define SPIN_PART(part, rate)                                           \
    if ((part) != 0) {                                                  \
        (part)->rot.y += (rate) * 1.0471976f;                           \
        (part)->rot.y = Adjust_theta((part)->rot.y);                    \
    }

/* The word at 0x3BDEBC in the phase table D_003BDE98 (2BBF80.data.s:3087). On entry part is
 * child 0 or 0 (0x1CA620..0x1CA63C), and step 6 and up skips to the tail (0x1CA648).
 * Step 0 sets fallVel to 60, speed to 1, unk531 to 2 and rot to 0 (0x1CA668..0x1CA69C), starts
 * effect 0x63/0xB for actor 0x367 (0x1CA6D0) or 0x58/0xA0 for 0x36C and 0x370 (0x1CA6F4), and
 * goes on to step 1. Step 1 spins part, moves pos by vel * rate (0x1CA754..0x1CA790), arms the
 * hit volume as kind 0x3E, power 20, radius 0.5 (0x1CA79C..0x1CA808) and tells the enemy
 * manager (0x1CA814); a line from the start of the frame to pos that hits puts pos on the hit
 * and goes to step 2 (0x1CA874..0x1CA8A8), as does the end of fallVel (0x1CA8AC..0x1CA8D0).
 * Step 2 sets throwerDist to the XZ distance from the thrower, or 0 without one (0x1CA8D4..
 * 0x1CA8EC), and fallVel to 25. Step 3 spins part; for actor 0x367 with a thrower it moves pos
 * toward a point throwerDist from the thrower toward the player, 1.5 above the thrower
 * (0x1CA950..0x1CAAB0), at 0.2 to 0.5 times rate by the game level (D_0042A2A0,
 * 0x1CAAB4..0x1CAB44), or onto it when nearer (0x1CAC2C); it arms the hit volume with
 * unk44 0xF0 (0x1CACB0) and goes to step 4 at the end of fallVel (0x1CACCC..0x1CACF0).
 * Step 4 goes on to step 5, which spins part and, with a thrower, moves pos toward the point
 * 1.5 above it at rate / 2, or onto it when nearer (0x1CAD38..0x1CAEBC), and arms the hit
 * volume as kind 0x44 (0x1CAED8). Every step then counts speed down; at 0 it restarts at 4 and
 * plays sound 1/0x1E with the thrower for 0x367 (0x1CAFA8) or 0/0x82 for 0x36C and 0x370
 * (0x1CAFD8). */
__attribute__((section(".text.func_001CA5C8")))
void func_001CA5C8(cOmWeapon *self)
{
    float rate = cEmManage_GetSpeedRate(&D_005864F0);
    cVec aim;
    cVec dir;
    cVec to;
    cVec from;
    cVec hit;
    cOmBase *part;

    CVEC_ZERO(aim);
    CVEC_ZERO(dir);
    CVEC_ZERO(to);
    CVEC_COPY(from, self->base.pos);
    CVEC_ZERO(hit);
    {
        int frame[4];   /* the accessor's copy of partNum, stored at 0x80 (0x1CA62C) */

        part = cOmBase_childAt(&self->base, frame, 0);
    }
    switch (self->base.step) {
    case 0:
        self->fallVel = 60.0f;
        self->speed = 1.0f;
        self->base.unk531 = 2;
        self->base.rot.x = 0.0f;
        self->base.rot.y = 0.0f;
        self->base.rot.z = 0.0f;
        /* (cObj *): the weapon starts with cObj's fields (cOmBase.h:37, cObjBase.h:104) */
        switch (self->base.actorId) {
        case 0x367:
            SetEffect(0x63, 0xB, (cObj *)self, 0, 8, EFFECT_FOLLOW_OWNER);
            break;
        case 0x36C:
        case 0x370:
            SetEffect(0x58, 0xA0, (cObj *)self, 0, 8, EFFECT_FOLLOW_OWNER);
            break;
        }
        self->base.step++;
        /* fall through */
    case 1:
        SPIN_PART(part, rate)
        {
            cVec spare;     /* 0x80, which this step never touches: ret and tmp are at 0x90
                             * and 0xA0 (0x1CA754..0x1CA790) */
            cVec ret;
            cVec tmp;
            cVec *p = &tmp;     /* in $v0 from before the spin (0x1CA724, 0x1CA750) */

            CVEC_COPY(tmp, &self->vel);
            CVEC_MUL_SCALAR(tmp, rate);
            CVEC_COPY(ret, p);
            CVEC_ADD_TO(*self->base.pos, &ret);
        }
        /* (cDamageUnit *): the give starts with cDamageUnit's fields (cDamageGive.h:20) */
        func_001FD988((cDamageUnit *)self->give, 1);
        self->give->kind = 0x3E;
        /* both arms store 20 (0x1CA7CC), but retail keeps the tests for 0x36C and 0x370
         * (0x1CA7B4..0x1CA7C4); with one arm they fold away. case 0x367 gives retail's
         * slti 0x36D (0x1CA7BC): 659 for 665 instructions without the three labels */
        switch (self->base.actorId) {
        case 0x36C:
        case 0x370:
            self->give->power = 20;
            break;
        case 0x367:
        default:
            self->give->power = 20;
            break;
        }
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 1);
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give, self->giveNode, 0.5f);
        {
            cDamageGive *give = self->give;     /* one load for both stores (0x1CA7F4) */

            give->unk40 = -1;
            give->unk44 = 0;
        }
        cDamageGive_SetDmgGiveHitVec(self->give, &self->vel);
        func_00292F70(&D_005864F0, self->base.pos);
        cVec_copy3(&to, self->base.pos);
        if (ChkLine(&from, &to, &hit, 0, 7, 0x534, 0, 0, 0, 0, 0, 0, 1) != 0) {
            cVec_copy3(self->base.pos, &hit);
            self->base.step = 2;
        }
        self->fallVel -= rate;
        if (self->fallVel <= 0.0f)
            self->base.step = 2;
        break;
    case 2:
        self->throwerDist = 0.0f;
        if (self->thrower != 0)
            self->throwerDist = capVu0MagnitudeXZ(&self->base.pos->x, &self->thrower->pos->x);
        self->fallVel = 25.0f;
        self->base.step++;
        /* fall through */
    case 3:
        SPIN_PART(part, rate)
        if (self->thrower != 0 && self->base.actorId == 0x367) {
            cGameObj *pl = Getplayer();
            cVec ret;
            cVec tmp;
            cVec *r = &ret;     /* bound before the sub, in $s3 (0x1CA95C), for 0x1CAA6C */
            float k;
            float len;

            VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, pl->pos, self->thrower->pos);
            CVEC_COPY(ret, &tmp);
            dir.x = ret.x;
            dir.z = ret.z;
            dir.y = 0.0f;
            cVec_unitOf(&tmp, &dir);
            CVEC_COPY(ret, &tmp);
            dir.x = ret.x;
            dir.y = ret.y;
            dir.z = ret.z;
            CVEC_MUL_SCALAR(dir, self->throwerDist);
            {
                cVec *a = &dir;
                cVec *b = self->thrower->pos;   /* loaded before the copy (0x1CAA44) */
                cVec *d;

                CVEC_COPY(tmp, a);
                VU0_VADD_XYZ_IP(&tmp, 0, b);
                CVEC_COPY(ret, &tmp);
                d = &aim;
                if (d != r) {
                    d->x = ret.x;
                    d->y = ret.y;
                    d->z = ret.z;
                }
            }
            aim.y = self->thrower->pos->y + 1.5f;
            switch (cCoreSave_getGameLevel(&D_00569B70)) {
            default:
            case 1:
                k = 0.2f;
                break;
            case 2:
                k = 0.3f;
                break;
            case 3:
            case 4:
                k = 0.4f;
                break;
            case 5:
                k = 0.5f;
                break;
            }
            VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, &aim, self->base.pos);
            CVEC_COPY(ret, &tmp);
            /* y first: retail loads x into $f1 and y into $f2 (0x1CAB40, 0x1CAB48) */
            dir.y = ret.y;
            dir.x = ret.x;
            dir.z = ret.z;
            k *= rate;
            len = cVec_lengthSq(&dir);
            if (k * k < len) {
                cVec_unitOf(&tmp, &dir);
                CVEC_COPY(ret, &tmp);
                dir.x = ret.x;
                dir.y = ret.y;
                dir.z = ret.z;
                CVEC_MUL_SCALAR(dir, k);
                CVEC_ADD_TO(*self->base.pos, &dir);
            } else {
                cVec_copy3(self->base.pos, &aim);
            }
        }
        func_001FD988((cDamageUnit *)self->give, 1);
        self->give->kind = 0x3E;
        /* as in step 1 (0x1CAC64..0x1CAC80) */
        switch (self->base.actorId) {
        case 0x36C:
        case 0x370:
            self->give->power = 20;
            break;
        case 0x367:
        default:
            self->give->power = 20;
            break;
        }
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 1);
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give, self->giveNode, 0.5f);
        {
            cDamageGive *give = self->give;

            give->unk44 = 0xF0;
            give->unk40 = 0;
        }
        cDamageGive_SetDmgGiveHitVec(self->give, &self->vel);
        func_00292F70(&D_005864F0, self->base.pos);
        self->fallVel -= rate;
        if (self->fallVel <= 0.0f)
            self->base.step++;
        break;
    case 4:
        self->base.step++;
        /* fall through */
    case 5:
        SPIN_PART(part, rate)
        if (self->thrower != 0) {
            cVec home;
            cVec d;
            cVec spare;     /* 0xA0, which this step never touches: ret and tmp are at 0xB0
                             * and 0xC0 (0x1CAD74..0x1CADA4) */
            cVec ret;
            cVec tmp;
            cVec *t;
            float k;
            float len;

            CVEC_ZERO(home);
            CVEC_ZERO(d);
            cVec_copy3(&home, self->thrower->pos);
            t = &tmp;           /* in $s2 from here (0x1CAD74) */
            home.y += 1.5f;
            VU0_ZERO_VSUB_XYZ_MEM(&tmp, 0, &home, self->base.pos);
            CVEC_COPY(ret, t);
            d.x = ret.x;
            d.y = ret.y;
            d.z = ret.z;
            len = cVec_lengthSq(&d);
            k = rate * 0.5f;
            if (k * k < len) {
                cVec_unitOf(&tmp, &d);
                CVEC_COPY(ret, t);
                d.x = ret.x;
                d.y = ret.y;
                d.z = ret.z;
                CVEC_MUL_SCALAR(d, k);
                CVEC_ADD_TO(*self->base.pos, &d);
            } else {
                cVec_copy3(self->base.pos, &home);
            }
        }
        func_001FD988((cDamageUnit *)self->give, 1);
        self->give->kind = 0x44;
        /* as in step 1 (0x1CAEDC..0x1CAEF8) */
        switch (self->base.actorId) {
        case 0x36C:
        case 0x370:
            self->give->power = 20;
            break;
        case 0x367:
        default:
            self->give->power = 20;
            break;
        }
        cDamageUnit_SetDamageCollActive((cDamageUnit *)self->give, 1);
        cDamageUnit_SetDamageCollRadius((cDamageUnit *)self->give, self->giveNode, 0.5f);
        {
            cDamageGive *give = self->give;

            give->unk44 = 0xF0;
            give->unk40 = 0;
        }
        cDamageGive_SetDmgGiveHitVec(self->give, &self->vel);
        func_00292F70(&D_005864F0, self->base.pos);
        break;
    }
    self->speed -= rate;
    if (self->speed <= 0.0f) {
        self->speed = 4.0f;
        switch (self->base.actorId) {
        case 0x367:
            /* (cObj *) on the thrower: cGameObj starts with cObj's fields (cGameObj.h:99) */
            cSnd_SeCall_2CBA48(&D_005FEE00, 1, 0x1E, (cObj *)self, (cObj *)self->thrower, 0, 0,
                               0);
            break;
        case 0x36C:
        case 0x370:
            cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0x82, (cObj *)self, 0, 0, 0, 0);
            break;
        }
    }
}

}
