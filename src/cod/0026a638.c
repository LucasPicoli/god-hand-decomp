/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cOm60.h"
#include "godhand/cVec.h"
#include "godhand/player.h"
#include "godhand/vu0.h"
#include "godhand/vecInline.h"

/* 1 when lo <= v < hi. Same flag form as cOmBase_inRange. The helper is our guess. */
static __inline__ long inRange(int v, int lo, int hi)
{
    long in = 0;

    if (v >= lo) {
        int below = v < hi;

        in = below;
    }
    return in;
}

/* Child idx of b, or 0 when it is out of range. Retail stores the count and never
 * reads it back (0x26A6F8). The helper is our guess; cOmBase_childAtRangeFrame is the
 * same one for C++ units. */
static __inline__ cParts *childAtRange(cOmBase *b, int *frame, int idx)
{
    int n = b->partNum;

    *frame = n;
    if (inRange(idx, 0, n) & 0xFF) {
        return b->children[idx];
    }
    return 0;
}

/* Create the object held in hand slot no: slot 1 on part 16, slot 0 on part 10. */
__attribute__((section(".text.cEm00_createHeld")))
void cEm00_createHeld(cEm00 *self, int no)
{
    cVec ofs;
    cVec rot;
    int frame[3];                       /* childAtRange's dead count store (0x26A6F8) */
    int part;
    cParts *hand;
    cOm60 *obj;
    /* i holds no from the start: retail copies no to $s2 at 0x26A644. Without it,
     * 125 for 127 instructions. */
    int i = no;

    CVEC_ZERO(ofs);
    CVEC_ZERO(rot);
    {
        /* in its own int: retail's slti + xori + bnez (0x26A668). With no >= 2,
         * 125 for 127 instructions. */
        int bad = no >= 2;

        if (bad) {
            return;
        }
    }
    if (self->held[no] != 0) {
        return;
    }
    switch (no) {
    default:
    case 0:
        vec3_set(&ofs.x, -0.1f, -0.2f, -0.05f);
        part = 10;
        break;
    case 1:
        vec3_set(&ofs.x, 0.1f, -0.2f, -0.05f);
        part = 16;
        break;
    }
    /* (cOmBase *): cEm00 starts with cOmBase's fields. */
    hand = childAtRange((cOmBase *)self, frame, part);
    if (hand == 0) {
        return;
    }
    /* (cOm60 *): CreateObj kind 0x364 is a cOm60. */
    obj = (cOm60 *)CreateObj(0x364, 0xFFFF);
    /* i = no again: retail forms no * 4 for the store (0x26A738). Without it,
     * 125 for 127 instructions. */
    i = no;
    self->held[i] = obj;
    if (obj == 0) {
        return;
    }
    /* (char *): initial is called on obj moved by initialDelta bytes (0x26A754, 0x26A758). */
    cGameObj_vt(&obj->base)->initial((char *)obj + cGameObj_vt(&obj->base)->initialDelta);
    cVec_copy3(obj->base.pos, hand->pos);
    cVec_copy3(&obj->base.posA, obj->base.pos);
    /* vec3_set: with the three field stores, 126 for 127 instructions. */
    vec3_set(&obj->base.rot.x, 0.0f, 0.0f, 0.0f);
    SetEntryParams_1B1928(obj, 1, GetSeqSEBase(self) + 0x11);
    vec3_set(&rot.x, 0.0f, 0.0f, 0.0f);
    /* (int): func_001B15C8 takes the parent as int. */
    func_001B15C8(obj, (int)self, part, &ofs.x, &rot.x);
    self->unk1714 = 150.0f;
}
