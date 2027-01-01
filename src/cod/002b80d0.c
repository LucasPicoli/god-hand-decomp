/* sn-2.95.3-136 matched TU. */
#include "godhand/cObjSimple.h"
#include "godhand/cOmBase.h"
#include "godhand/cutCmd.h"
#include "godhand/cEvent.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

/* Swings one limb by lean (plus the accumulated swing) and swing, clamped to the limb's range. */
__attribute__((section(".text.cObjSimple_SwingLimb")))
void cObjSimple_SwingLimb(cObjSimple *self, unsigned int limb, float lean, float swing)
{
    cVec ang;
    int frame[3];                       /* cOmBase_childAtIdx's dead count store (0x2B8128) */

    CVEC_ZERO(ang);
    if (limb < 8) {
        /* (cOmBase *): the helper takes one. cObjSimple has partNum (0x2B4) and children (0x278)
         * at the same offsets (0x2B8118, 0x2B813C). */
        cParts *part = cOmBase_childAtIdx((cOmBase *)self, frame, D_003C2560[limb]);

        if (part != 0) {
            if (cEvent_getCutFrame(&D_00586AF0) == 0.0f || (self->unk2F0 & 1)) {
                swing = 0.0f;
                self->swingAccum = 0.0f;
                self->swing[limb] = 0.0f;
                lean = 0.0f;
            }
            part->partFlags |= CPARTS_NO_BLEND | CPARTS_NO_MOTION_POS;
            lean += self->swingAccum;
            {
                /* one add: retail reuses $f12 (0x2B81EC, 0x2B8228); two locals, 2 words */
                float add;

                add = lean * ((0.0f < lean) ? D_003C2580[limb] : D_003C25A0[limb]);
                self->swing[limb] += add;
                add = swing * ((0.0f < swing) ? D_003C2580[limb] : D_003C25A0[limb]);
                self->swing[limb] += add;
            }
            {
                cVec pos;

                cVec_set4(&pos, part->mtxLocal[12], part->mtxLocal[13], part->mtxLocal[14], 1.0f);
                cVec_copy3(&ang, &pos);
            }
            ang.x += self->swing[limb];
            if (ang.x < D_003C25C0[limb]) {
                ang.x = D_003C25C0[limb];
                self->swing[limb] = 0.0f;
            }
            if (D_003C25E0[limb] < ang.x) {
                ang.x = D_003C25E0[limb];
                self->swing[limb] = 0.0f;
            }
            cVec_copy3(part->anchor, &ang);
        }
    }
}
