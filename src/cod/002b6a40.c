/* sn-2.95.3-136 matched TU. */
#include "godhand/cObjSimple.h"
#include "godhand/cOmBase.h"
#include "godhand/mtx.h"
#include "godhand/capVu0.h"
#include "godhand/cutCmd.h"
#include "godhand/cEvent.h"
#include "godhand/sceVu0.h"
#include "godhand/cVec.h"
#include "godhand/fpu.h"

#define BUST_CHILD     29
#define BUST_MAX_TILT  0.5235988f

/* Swing child 29 (the bust) of the prop: the anchor's motion since last frame,
 * taken into the bust's frame, tilts it about x (up to 30 degrees either way)
 * and a damped spring pulls the tilt back. A cut at frame 0, or bit 0 at 0x2F0,
 * resets the swing.
 * rate is 1.0 held in a variable: retail multiplies by $f20, which holds 1.0 (0x2B6AD8), at
 * 0x2B6CDC and 0x2B6D20, where a literal factor of 1.0 would be folded away. The variable and
 * its name are our guess. */
__attribute__((section(".text.cObjSimple_MoveBust")))
void cObjSimple_MoveBust(cObjSimple *self)
{
    int frame[3];                  /* cOmBase_childAt's dead count store */
    float inv[16];
    cVec v;
    CVEC_TEMPS;
    cOmBase *root;
    cOmBase *bust;
    float tilt;
    float len;
    float rate;
    cVec *vel;

    /* cOmBase_childAt takes a cOmBase *; it reads only the model's partNum and children */
    root = cOmBase_childAt((cOmBase *)self, frame, 0);
    bust = cOmBase_childAt((cOmBase *)self, frame, BUST_CHILD);
    if (bust == 0) {
        return;
    }
    CVEC_ZERO(v);
    rate = 1.0f;
    cVec_set4(&ret_, root->mtx[12], root->mtx[13], root->mtx[14], 1.0f);
    CVEC_PUT(&self->bustPos, ret_);
    CVEC_SUB(&self->bustPos, &self->bustPrevPos);
    v.x = ret_.x;
    v.y = 0.0f;
    v.z = ret_.z;
    /* retail forms this address before the add (0x2B6B30) and reuses it (0x2B6B6C, 0x2B6D30);
     * the local is our guess */
    vel = &self->bustVel;
    CVEC_ADD_TO(self->bustVel, &v);
    MtxInverse(inv, bust->mtx);
    CVEC_APPLY(inv, vel);
    v.x = ret_.x;
    v.y = ret_.y;
    v.z = ret_.z;
    FPU_SQRT_S(len, v.x * v.x + v.z * v.z);
    tilt = -capVu0Atan2(v.y, len);
    if (tilt > BUST_MAX_TILT) {
        tilt = BUST_MAX_TILT;
    }
    if (tilt < -BUST_MAX_TILT) {
        tilt = -BUST_MAX_TILT;
    }
    tilt *= 0.5f;
    bust->rot.x += tilt;
    bust->rot.x += self->bustSwing;
    if (cEvent_getCutFrame(&D_00586AF0) == 0.0f || (self->unk2F0 & 1)) {
        bust->rot.x = 0.0f;
        self->bustSwing = 0.0f;
    }
    if (bust->rot.x > BUST_MAX_TILT) {
        bust->rot.x = BUST_MAX_TILT;
        self->bustSwing = 0.0f;
    }
    if (bust->rot.x < -BUST_MAX_TILT) {
        bust->rot.x = -BUST_MAX_TILT;
        self->bustSwing = 0.0f;
    }
    self->bustSwing *= 1.0f - rate * 0.2f;
    self->bustSwing += -bust->rot.x * 0.5f * rate;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.03f;
    cVec_applyMatrix(&v, bust->mtx);
    CVEC_ASSIGN_VEC(self->bustVel, v);
    cVec_copy3(&self->bustPrevPos, &self->bustPos);
}
