/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cOmBase.h"
#include "godhand/cVec.h"
#include "godhand/sceVu0.h"

/* Normalize unk480 and ease unk1758 toward the slope, then lower child 0's anchor. */
__attribute__((section(".text.cEm00_lowerOnSlope")))
void cEm00_lowerOnSlope(cEm00 *self)
{
    int frame[3];                       /* cOmBase_childAt's dead count store (0x2756EC) */
    CVEC_TEMPS;
    cParts *body;
    float max;
    float rate;
    float sink;
    float keep;

    rate = 0.5f;
    max = 0.4f;
    switch (self->emNo) {
    case 0x205:
    case 0x206:
    case 0x207:
    case 0x208:
    case 0x209:
    case 0x21F:
    case 0x224:
    case 0x241:
        rate = 0.7f;
        max = 0.06f;
        break;
    case 0x20F:
    case 0x210:
    case 0x223:
    case 0x226:
    case 0x260:
    case 0x264:
    case 0x265:
    case EM_NO_SCREEN_GHOST:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
    case 0x274:
        return;
    }
    /* (cOmBase *): cEm00 starts with cOmBase's fields. */
    body = cOmBase_childAt((cOmBase *)self, frame, 0);
    if (body == 0) {
        return;
    }
    rate *= self->scale.y;
    max *= self->scale.y;
    {
        /* unit = &ret_: retail forms &ret_ before the length call (0x27570C).
         * Without the pointer, or with CVEC_COPY(ret_, &tmp_), 134 for 136. */
        cVec *unit = &ret_;

        cVec_unitOf(&tmp_, &self->unk480);
        CVEC_COPY(*unit, &tmp_);
        cVec_copy3(&self->unk480, &ret_);
    }
    /* y == 0 and hp <= 0 each set sink to 0 (0x2757A4, 0x2757B8). With ||, 26 words. */
    if (self->unk480.y == 0.0f) {
        sink = 0.0f;
    } else if (self->hp <= 0) {
        sink = 0.0f;
    } else {
        sink = (1.0f - self->unk480.y) * rate;
        if (max < sink) {
            sink = max;
        }
        /* 0x2757E8; what these bits of the motion mean isn't known, so they have no name */
        if (self->seqFlags & 0x42C) {
            sink = 0.0f;
        }
        if (self->mode == 2) {
            sink = 0.0f;
        }
    }
    keep = 1.0f - self->speedRate * 0.15f;
    self->unk1758 = self->unk1758 * keep + sink * (1.0f - keep);
    if (self->unk1758 < 0.0f) {
        self->unk1758 = 0.0f;
    }
    body->anchor->y -= self->unk1758;
}
