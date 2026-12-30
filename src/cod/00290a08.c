/* sn-2.95.3-136 matched TU. */
#include "godhand/cEmManage.h"
#include "godhand/cGameObj.h"
#include "godhand/cVec.h"
#include "godhand/ptrVec.h"
#include "godhand/capVu0.h"
#include "godhand/angle.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/cCamera.h"
#include "godhand/sceVu0.h"

/* flags2 bit 10: such an object is found at twice the range, with a looser height and angle
 * limit. With the named-bit idiom at its use instead: 386 instructions for 385. */
static __inline__ unsigned char targetBig(const cOmBase *o)
{
    /* (unsigned int): retail shifts the word as unsigned */
    long f = (unsigned int)o->flags2;

    return f >> 10 & 1;
}

/* The target within range of pos on the ground plane and within angle of heading dir, other than
 * skip, that needs the smallest turn from dir, or 0. Listed enemies come first: actor ids 0x200
 * to 0x27F, within 1.5 of pos in height unless flag is 2 or their ckTarget method returns
 * nonzero; 0x260, 0x264 and 0x265 get 4 more range and 0x26A gets 8. Then the objects of the
 * other-object list: actor ids 0x300 to 0x4FF for which func_001B79E0 is nonzero, neither
 * suspended nor marked skip, with flags0 bit 2 clear, within 1 in height. One with flags2 bit 10
 * gets twice the range, 1.5 in height and 1.25 times the turn limit, so it can beat a target that
 * needs a smaller turn. An equal turn goes to the later one. With flag 0 or 2 a clear line of
 * sight is needed too, except to those four enemy kinds and to objects with flags2 bit 7. */
__attribute__((section(".text.cEmManage_GetTargetNear"))) cGameObj *
cEmManage_GetTargetNear(cEmManage *self, cVec *pos, float dir, float range, float angle,
                        cObj *skip, unsigned int flag) {
    cVec eye;
    cVec at;
    cVec opos;
    cEmSlot *slot;
    cGameObj *em;
    cGameObj *best;
    cOmBase *o;
    void **it;
    void **end;
    float extra;
    float dy;
    float turn;
    float dist;

    best = 0;
    cVec_zero(&eye);
    cVec_zero(&at);
    cVec_copy3(&eye, pos);
    eye.y += 1.0f;
    for (slot = self->list.top; slot != 0; slot = slot->next) {
        /* (cGameObj *): a listed enemy starts with cGameObj's fields; (cObj *) below likewise */
        em = (cGameObj *)slot->em;
        /* skip is the previous result, an enemy or another object seen as its cObj */
        if (em == 0 || (cObj *)em == skip)
            continue;
        if (!(cGameObj_idInRange(em, 0x200, 0x300) & 0xFF))
            continue;
        /* through the helper for retail's slti/xori pair (0x290AF8, 0x290AFC); with the test
         * written in the if, 158 words differ (of 385) */
        if (cGameObj_actorIdFrom280(em))
            continue;
        if (flag != 2 &&
            /* (char *), here and at each method call below: the table's deltas are in bytes */
            cGameObj_vt(em)->ckTarget((char *)em + cGameObj_vt(em)->ckTargetDelta) == 0) {
            /* absf in its own statement: folded into the test or the subtraction, 1 word differs */
            dy = pos->y -
                 cGameObj_vt(em)->getLockOnPos((char *)em + cGameObj_vt(em)->getLockOnPosDelta)->y;
            dy = absf(dy);
            if (dy > 1.5f)
                continue;
        }
        extra = 0.0f;
        switch (em->emNo) {
        case 0x260:
        case 0x264:
        case 0x265:
            extra = 4.0f;
            break;
        case 0x26A:
            extra = 8.0f;
            break;
        }
        dist = capVu0MagnitudeSqXZ(
            /* (char *): deltas in bytes, as above */
            &pos->x, &cGameObj_vt(em)->getLockOnPos
                ((char *)em + cGameObj_vt(em)->getLockOnPosDelta)->x);
        if ((range + extra) * (range + extra) < dist)
            continue;
        /* absf in its own statement, here and for the other objects: nested around
         * Turn_dest at all three, 380 instructions for 385 */
        turn = Turn_dest(&pos->x, dir,
                         &cGameObj_vt(em)->getLockOnPos
                             ((char *)em + cGameObj_vt(em)->getLockOnPosDelta)->x,
                         3.1415927f);
        turn = absf(turn);
        if (angle < turn)
            continue;
        switch (em->emNo) {
        case 0x260:
        case 0x264:
        case 0x265:
        case 0x26A:
            break;
        default:
            if (flag == 0 || flag == 2) {
                /* (char *): deltas in bytes, as above */
                cVec_copy3(&at, cGameObj_vt(em)->getLockOnPos
                    ((char *)em + cGameObj_vt(em)->getLockOnPosDelta));
                at.y += 1.0f;
                if (ChkLine(&eye, &at, 0, 0, 7, 0x13C, 0, 0, 0, 0, 0, 0, 1) != 0)
                    continue;
            }
            break;
        }
        best = em;
        angle = turn;
    }
    end = D_00754C58.v->end;
    it = D_00754C58.v->begin;
    while (it != end) {
        /* retail reads through a copy of the iterator (0x290D5C, 0x290D60) and steps the
         * iterator itself (0x290D70); o = *it++ is one instruction short */
        {
            void **cur = it++;

            o = *cur;
        }
        if (o->objFlags & GAMEOBJ_OBJ_SUSPEND)
            continue;
        if (o->objFlags < 0)
            continue;
        /* (cGameObj *), (cObj *): a cOmBase starts with cGameObj's fields, cObj's among them */
        if (!(cGameObj_idInRange((cGameObj *)o, 0x300, 0x500) & 0xFF))
            continue;
        if (func_001B79E0(o) == 0)
            continue;
        if ((cObj *)o == skip)             /* the other objects' cObj part */
            continue;
        /* the two bit tests of flags0 and flags2 below, on the int fields directly: 384
         * instructions for 385 */
        {
            /* (unsigned int): as in targetBig */
            long f0 = (unsigned int)o->flags0;
            long off = f0 >> 2 & 1;

            if (off != 0)
                continue;
        }
        /* (char *): deltas in bytes; (cGameObj *): a cOmBase starts with cGameObj's fields */
        /* cVec_copy3 here: 390 for 385 instructions */
        CVEC_COPY(opos, cGameObj_vt((cGameObj *)o)
                            ->getLockOnPos((char *)o + cGameObj_vt((cGameObj *)o)
                                ->getLockOnPosDelta));
        dist = capVu0MagnitudeSqXZ(&pos->x, &opos.x);
        {
            /* its own local: sharing dy with the enemy loop, 10 words differ */
            float height;

            if (targetBig(o) == 1) {
                if ((range + range) * (range + range) < dist)
                    continue;
                /* absf in its own statement in both arms: folded into the test or the
                 * subtraction, one instruction short */
                height = pos->y - opos.y;
                height = absf(height);
                if (height > 1.5f)
                    continue;
                turn = Turn_dest(&pos->x, dir, &opos.x, 3.1415927f);
                turn = absf(turn);
                if (angle * 1.25f < turn)
                    continue;
            } else {
                if (range * range < dist)
                    continue;
                height = pos->y - opos.y;
                height = absf(height);
                if (height > 1.0f)
                    continue;
                turn = Turn_dest(&pos->x, dir, &opos.x, 3.1415927f);
                turn = absf(turn);
                if (angle < turn)
                    continue;
            }
        }
        if (flag == 0 || flag == 2) {
            /* (unsigned int): as in targetBig */
            long f2 = (unsigned int)o->flags2;
            long noLine = f2 >> 7 & 1;

            if (noLine == 0) {
                cVec_copy3(&at, &opos);
                at.y += 1.0f;
                if (ChkLine(&eye, &at, 0, 0, 7, 0x13C, 0, 0, 0, 0, 0, 0, 1) != 0)
                    continue;
            }
        }
        best = (cGameObj *)o;
        angle = turn;
    }
    return best;
}
