/* sn-2.95.3-136 matched TU. */
#include "godhand/cCamera.h"
#include "godhand/cDamageGive.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cVec.h"
#include "godhand/pl00.h"

/* When the current motion ends or loops, sets up the player's attack volumes from that motion's
 * blend record ([0] on the end flag, else [1]). All five volumes get the record's words from
 * unk1678 and unk1680, three get their offsets reset, and the unk1660 word picks which volumes
 * are turned on, with their offsets, radii or scales. Those get the unk1670 word as hit kind and
 * moveA or moveB, times unk1610, as power. */
__attribute__((section(".text.func_0010A438")))
void func_0010A438(pl00 *self)
{
    cVec dir;
    cVec scale;
    cVec off;
    int pattern;
    int power;
    int hitKind;

    CVEC_ZERO(dir);
    CVEC_ZERO(scale);
    if ((self->base.seqFlags & (GAMEOBJ_MOTION_END | GAMEOBJ_MOTION_LOOP)) == 0)
        return;
    if (self->base.seqFlags & GAMEOBJ_MOTION_END) {
        pattern = self->unk1660[0];
        power = self->moveA;
        hitKind = self->unk1670[0];
        cDamageGive_setParams(self->hit[1].u.give, self->unk1680[0], self->unk1678[0]);
        cDamageGive_setParams(self->hit[2].u.give, self->unk1680[0], self->unk1678[0]);
        cDamageGive_setParams(self->hit[0].u.give, self->unk1680[0], self->unk1678[0]);
        cDamageGive_setParams(self->hit[3].u.give, self->unk1680[0], self->unk1678[0]);
        cDamageGive_setParams(self->hit[4].u.give, self->unk1680[0], self->unk1678[0]);
    } else {
        pattern = self->unk1660[1];
        power = self->moveB;
        hitKind = self->unk1670[1];
        cDamageGive_setParams(self->hit[1].u.give, self->unk1680[1], self->unk1678[1]);
        cDamageGive_setParams(self->hit[2].u.give, self->unk1680[1], self->unk1678[1]);
        cDamageGive_setParams(self->hit[0].u.give, self->unk1680[1], self->unk1678[1]);
        cDamageGive_setParams(self->hit[3].u.give, self->unk1680[1], self->unk1678[1]);
        cDamageGive_setParams(self->hit[4].u.give, self->unk1680[1], self->unk1678[1]);
    }
    CVEC_ZERO(off);
    off.x = 0.0f;
    off.y = 1.3f;
    off.z = 0.2f;
    cDamageUnit_SetDamageCollOffset(self->hit[1].u.unit, &off);
    off.x = 0.0f;
    off.y = 0.8f;
    off.z = 0.2f;
    cDamageUnit_SetDamageCollOffset(self->hit[2].u.unit, &off);
    off.x = 0.0f;
    off.y = 1.3f;
    off.z = 0.0f;
    cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
    /* (float), (int): the int power is scaled by a float. */
    power = (int)((float)power * self->unk1610);
    /* Cases with equal bodies stay apart, as retail's jump table has them. Merged: 4, 5 and 7
     * give 918 for 940 instructions; 9 and 11, 914; 35 and 36, 912; 28 and 29, 930; 13 and 15,
     * 930.
     * off and scale are set field by field: with vec3_set, 988 for 940 instructions. */
    switch (pattern) {
    case 0:
    case 27:
    default:
        off.x = 0.0f;
        off.y = 0.9f;
        off.z = 0.7f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 0.7f;
        scale.y = 1.0f;
        scale.z = 1.2f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 1:
        off.x = 0.0f;
        off.y = 0.5f;
        off.z = 0.7f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 1.8f;
        scale.y = 1.5f;
        scale.z = 1.8f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 3:
        off.x = 0.1f;
        off.y = 0.0f;
        off.z = 0.7f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 1.4f;
        scale.y = 0.8f;
        scale.z = 1.5f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 2:
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 0.7f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 1.8f;
        scale.y = 0.8f;
        scale.z = 1.8f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 26:
        off.x = 0.0f;
        off.y = 0.1f;
        off.z = 0.2f;
        cDamageUnit_SetDamageCollOffset(self->hit[2].u.unit, &off);
        self->hit[2].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[2].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[2].u.unit, self->hit[2].node, 0.4f);
        self->hit[2].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[2].u.give, &self->base.rot);
        break;
    case 21:
        self->hit[2].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[2].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[2].u.unit, self->hit[2].node, 0.7f);
        self->hit[2].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[2].u.give, &self->base.rot);
        break;
    case 22:
        off.x = 0.0f;
        off.y = 0.9f;
        off.z = 0.5f;
        cDamageUnit_SetDamageCollOffset(self->hit[1].u.unit, &off);
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 0.3f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        break;
    case 29:
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 0.5f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        break;
    case 30:
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 0.7f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        self->hit[2].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[2].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[2].u.unit, self->hit[2].node, 0.7f);
        self->hit[2].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[2].u.give, &self->base.rot);
        break;
    case 4:
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 0.7f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        break;
    case 5:
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 0.7f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        break;
    case 6:
    case 19:
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 1.5f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        break;
    case 7:
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 0.7f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        break;
    case 8:
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 0.7f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        self->hit[2].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[2].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[2].u.unit, self->hit[2].node, 0.5f);
        self->hit[2].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[2].u.give, &self->base.rot);
        break;
    case 9:
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 0.5f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 0.8f;
        scale.y = 2.2f;
        scale.z = 1.0f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 10:
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 0.7f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 0.8f;
        scale.y = 2.2f;
        scale.z = 1.2f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 11:
    case 12:
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 0.5f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 0.8f;
        scale.y = 2.2f;
        scale.z = 1.0f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 13:
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 1.0f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        break;
    case 20:
        off.x = 0.0f;
        off.y = 1.0f;
        off.z = 0.2f;
        cDamageUnit_SetDamageCollOffset(self->hit[1].u.unit, &off);
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 0.5f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        break;
    case 24:
        off.x = 0.0f;
        off.y = 2.3f;
        off.z = 0.2f;
        cDamageUnit_SetDamageCollOffset(self->hit[1].u.unit, &off);
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 1.2f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        break;
    case 25:
        off.x = 0.0f;
        off.y = 2.6f;
        off.z = 0.2f;
        cDamageUnit_SetDamageCollOffset(self->hit[1].u.unit, &off);
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 1.5f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        break;
    case 14:
        self->hit[0].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[0].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[0].u.unit, self->hit[0].node, 6.0f);
        self->hit[0].u.give->power = power;
        cDamageGive_SetDmgGiveHitVec(self->hit[0].u.give, &D_00747B00);
        break;
    case 15:
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 1.0f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        break;
    case 16:
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 1.0f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 2.0f;
        scale.y = 2.2f;
        scale.z = 2.0f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 17:
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 0.5f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 1.5f;
        scale.y = 2.0f;
        scale.z = 1.5f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 18:
        self->hit[3].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[3].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[3].u.unit, self->hit[3].node, 1.0f);
        self->hit[3].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[3].u.give, &self->base.rot);
        break;
    case 23:
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 0.0f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVec(self->hit[4].u.give, &D_00747B00);
        scale.x = 2.0f;
        scale.y = 2.0f;
        scale.z = 2.0f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 28:
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 0.5f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        break;
    case 31:
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 1.2f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 1.2f;
        scale.y = 2.2f;
        scale.z = 2.5f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 32:
        off.x = 0.0f;
        off.y = 1.3f;
        off.z = 1.0f;
        cDamageUnit_SetDamageCollOffset(self->hit[1].u.unit, &off);
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 1.5f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        break;
    case 33:
        off.x = 0.0f;
        off.y = 1.0f;
        off.z = 1.5f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 0.5f;
        scale.y = 1.0f;
        scale.z = 3.0f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 34:
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 2.0f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 1.0f;
        scale.y = 2.0f;
        scale.z = 4.0f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 35:
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 1.2f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 0.8f;
        scale.y = 2.2f;
        scale.z = 2.5f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 36:
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 1.2f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 0.8f;
        scale.y = 2.2f;
        scale.z = 2.5f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 37:
        off.z = -0.5f;
        cDamageUnit_SetDamageCollOffset(self->hit[1].u.unit, &off);
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 0.8f);
        self->hit[1].u.give->power = power;
        cVec_copy3(&dir, &self->base.rot);
        /* As one statement, 938 for 940 instructions. */
        dir.y += 3.1415927f;
        dir.y = Adjust_theta(dir.y);
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &dir);
        break;
    case 38:
        off.x = 0.0f;
        off.y = 0.0f;
        off.z = 1.0f;
        cDamageUnit_SetDamageCollOffset(self->hit[4].u.unit, &off);
        self->hit[4].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[4].u.unit, 1);
        self->hit[4].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[4].u.give, &self->base.rot);
        scale.x = 0.8f;
        scale.y = 1.5f;
        scale.z = 2.0f;
        ForwardEventToList_1FD820(self->hit[4].u.give, &scale);
        break;
    case 39:
        self->hit[1].u.give->kind = hitKind;
        cDamageUnit_SetDamageCollActive(self->hit[1].u.unit, 1);
        cDamageUnit_SetDamageCollRadius(self->hit[1].u.unit, self->hit[1].node, 0.8f);
        self->hit[1].u.give->power = power;
        cDamageGive_SetDmgGiveHitVecDir(self->hit[1].u.give, &self->base.rot);
        break;
    }
}
