/* sn-2.95.3-136 matched TU. */
#include "godhand/cObjBase.h"
#include "godhand/cModel.h"
#include "godhand/motion.h"
#include "godhand/angle.h"
#include "godhand/cOmBase.h"

/* Evaluates the playing motion at the current frame. The parameter list is read in order: the
 * root's translation (to unk310), rotation (to quat[0..2], wrapped) and scale (to motScale),
 * kind -1, then each part's (kind = its index). A root channel without an entry is 0, or 1 for
 * scale. A part with CPARTS_IK_ROOT gets CPARTS_IK_PENDING, and one with CPARTS_ZERO_UNKEYED_ROT
 * gets CPARTS_IK_ANCHOR_TARGET. CPARTS_MOTION_SET is cleared, then set when a channel is read.
 * When motion flag 2 is set the motion is mirrored: the root's x and its y and z rotations are
 * negated, and a part with a link and without CPARTS_NO_MIRROR has its entries applied to the
 * link, with x negated; y and z rotations are negated too unless the part has one of the
 * CPARTS_NO_MIRROR_ROT bits. A part (or link) with CPARTS_NO_MOTION only has its entries
 * skipped, as does each channel group that its CPARTS_NO_MOTION_* bit turns off. Without an
 * entry, a position is set to the part's trans while blending (unless CPARTS_NO_BLEND), a
 * rotation is zeroed only with CPARTS_ZERO_UNKEYED_ROT, and a scale is left alone. */
__attribute__((section(".text.func_00158328")))
void func_00158328(cObjBase *self)
{
    /* cOmBase_childAtIdx's dead store of the part count, at sp+0 (0x158678); the loop count is
     * at 0x10 (0x158650). int frame[3] is the usual form; one int is 614 for 616 instructions. */
    int frame[3];
    MotionData *mot;
    MotionParam *prm;
    float t;
    float v;
    int mirror;
    int i;
    int n;
    cParts *part;
    cParts *dst;
    int flip;
    int flipRot;

    /* (MotionData *): cObjBase keeps the motion blob as bytes */
    mot = (MotionData *)self->motion;
    mirror = (self->motionFlags >> 1) & 1;
    prm = mot->param;
    t = self->motionFrame;
    /* The curve evaluator (func_00159AD0) reads the same 12-byte entry as a RecHdr and takes
     * the motion as the blob of bytes its offsets count from, hence the casts on its calls.
     * The D_003BD910 handlers that get the frame are called as MotionParamTimeFn. */
    if (prm->kind == -1 && prm->sub == MOTION_CH_POS_X) {
        v = func_00159AD0(&self->track[0], (char *)mot, (RecHdr *)prm++, t);
    } else {
        v = 0.0f;
    }
    self->unk310.x = v;
    if (mirror)
        self->unk310.x = -v;
    if (prm->kind == -1 && prm->sub == MOTION_CH_POS_Y) {
        v = func_00159AD0(&self->track[1], (char *)mot, (RecHdr *)prm++, t);
    } else {
        v = 0.0f;
    }
    self->unk310.y = v;
    if (prm->kind == -1 && prm->sub == MOTION_CH_POS_Z) {
        v = func_00159AD0(&self->track[2], (char *)mot, (RecHdr *)prm++, t);
    } else {
        v = 0.0f;
    }
    self->unk310.z = v;

    if (prm->kind == -1 && prm->sub == MOTION_CH_ROT_X) {
        v = ((MotionParamTimeFn)D_003BD910[prm->func])(mot, prm++, t);
    } else {
        v = 0.0f;
    }
    self->quat[0] = v;
    if (prm->kind == -1 && prm->sub == MOTION_CH_ROT_Y) {
        v = ((MotionParamTimeFn)D_003BD910[prm->func])(mot, prm++, t);
    } else {
        v = 0.0f;
    }
    self->quat[1] = v;
    if (prm->kind == -1 && prm->sub == MOTION_CH_ROT_Z) {
        v = ((MotionParamTimeFn)D_003BD910[prm->func])(mot, prm++, t);
    } else {
        v = 0.0f;
    }
    self->quat[2] = v;
    Adjust_theta_vec(self->quat);
    if (mirror) {
        self->quat[1] = -self->quat[1];
        self->quat[2] = -self->quat[2];
    }

    if (prm->kind == -1 && prm->sub == MOTION_CH_SCALE_X) {
        v = ((MotionParamTimeFn)D_003BD910[prm->func])(mot, prm++, t);
    } else {
        v = 1.0f;
    }
    self->motScale.x = v;
    if (prm->kind == -1 && prm->sub == MOTION_CH_SCALE_Y) {
        v = ((MotionParamTimeFn)D_003BD910[prm->func])(mot, prm++, t);
    } else {
        v = 1.0f;
    }
    self->motScale.y = v;
    if (prm->kind == -1 && prm->sub == MOTION_CH_SCALE_Z) {
        v = ((MotionParamTimeFn)D_003BD910[prm->func])(mot, prm++, t);
    } else {
        v = 1.0f;
    }
    self->motScale.z = v;

    n = self->partNum;
    for (i = 0; i < n; i++) {
        /* (cOmBase *): cObjBase has partNum and children where cOmBase has them */
        part = cOmBase_childAtIdx((cOmBase *)self, frame, i);
        /* dst receives the motion: the part, or its link when mirrored. Retail copies the
         * pointer before the first test (0x1586A0) and keeps both (0x1586FC). */
        dst = part;
        if (cParts_has(part, CPARTS_IK_ROOT))
            part->partFlags |= CPARTS_IK_PENDING;
        if (cParts_has(part, CPARTS_ZERO_UNKEYED_ROT))
            part->partFlags |= CPARTS_IK_ANCHOR_TARGET;
        flip = mirror && part->link != 0 && !cParts_has(part, CPARTS_NO_MIRROR);
        flipRot = mirror && part->link != 0 && !cParts_has(part, CPARTS_NO_MIRROR)
            && !cParts_has(part, CPARTS_NO_MIRROR_ROT2) && !cParts_has(part, CPARTS_NO_MIRROR_ROT);
        if (flip)
            dst = part->link;
        dst->partFlags &= ~CPARTS_MOTION_SET;

        if (cParts_has(dst, CPARTS_NO_MOTION)) {
            while (prm->kind == i)
                prm++;
            continue;
        }

        if (!cParts_has(dst, CPARTS_NO_MOTION_POS)) {
            if (prm->kind == i && prm->sub == MOTION_CH_POS_X) {
                v = ((MotionParamTimeFn)D_003BD910[prm->func])(mot, prm++, t);
                dst->anchor->x = flip ? -v : v;
                dst->partFlags |= CPARTS_MOTION_SET;
            } else if (self->blend > 0.0f && !cParts_has(dst, CPARTS_NO_BLEND)) {
                dst->anchor->x = dst->trans.x;
            }
            if (prm->kind == i && prm->sub == MOTION_CH_POS_Y) {
                dst->anchor->y = ((MotionParamTimeFn)D_003BD910[prm->func])(mot, prm++, t);
                dst->partFlags |= CPARTS_MOTION_SET;
            } else if (self->blend > 0.0f && !cParts_has(dst, CPARTS_NO_BLEND)) {
                dst->anchor->y = dst->trans.y;
            }
            if (prm->kind == i && prm->sub == MOTION_CH_POS_Z) {
                dst->anchor->z = ((MotionParamTimeFn)D_003BD910[prm->func])(mot, prm++, t);
                dst->partFlags |= CPARTS_MOTION_SET;
            } else if (self->blend > 0.0f && !cParts_has(dst, CPARTS_NO_BLEND)) {
                dst->anchor->z = dst->trans.z;
            }
        } else {
            if (prm->kind == i && prm->sub == MOTION_CH_POS_X)
                prm++;
            if (prm->kind == i && prm->sub == MOTION_CH_POS_Y)
                prm++;
            if (prm->kind == i && prm->sub == MOTION_CH_POS_Z)
                prm++;
        }

        if (!cParts_has(dst, CPARTS_NO_MOTION_ROT)) {
            if (prm->kind == i && prm->sub == MOTION_CH_ROT_X) {
                dst->rot.x = func_00159AD0(&dst->track[0], (char *)mot, (RecHdr *)prm++, t);
                dst->partFlags |= CPARTS_MOTION_SET;
            } else {
                if (cParts_has(dst, CPARTS_ZERO_UNKEYED_ROT))
                    dst->rot.x = 0.0f;
            }
            if (prm->kind == i && prm->sub == MOTION_CH_ROT_Y) {
                dst->rot.y = func_00159AD0(&dst->track[1], (char *)mot, (RecHdr *)prm++, t);
                if (flipRot)
                    dst->rot.y = -dst->rot.y;
                dst->partFlags |= CPARTS_MOTION_SET;
            } else {
                if (cParts_has(dst, CPARTS_ZERO_UNKEYED_ROT))
                    dst->rot.y = 0.0f;
            }
            if (prm->kind == i && prm->sub == MOTION_CH_ROT_Z) {
                dst->rot.z = func_00159AD0(&dst->track[2], (char *)mot, (RecHdr *)prm++, t);
                if (flipRot)
                    dst->rot.z = -dst->rot.z;
                dst->partFlags |= CPARTS_MOTION_SET;
            } else {
                if (cParts_has(dst, CPARTS_ZERO_UNKEYED_ROT))
                    dst->rot.z = 0.0f;
            }
        } else {
            if (prm->kind == i && prm->sub == MOTION_CH_ROT_X)
                prm++;
            if (prm->kind == i && prm->sub == MOTION_CH_ROT_Y)
                prm++;
            if (prm->kind == i && prm->sub == MOTION_CH_ROT_Z)
                prm++;
        }

        if (!cParts_has(dst, CPARTS_NO_MOTION_SCALE)) {
            if (prm->kind == i && prm->sub == MOTION_CH_SCALE_X) {
                dst->scale.x = ((MotionParamTimeFn)D_003BD910[prm->func])(mot, prm++, t);
                dst->partFlags |= CPARTS_MOTION_SET;
            }
            if (prm->kind == i && prm->sub == MOTION_CH_SCALE_Y) {
                dst->scale.y = ((MotionParamTimeFn)D_003BD910[prm->func])(mot, prm++, t);
                dst->partFlags |= CPARTS_MOTION_SET;
            }
            if (prm->kind == i && prm->sub == MOTION_CH_SCALE_Z) {
                dst->scale.z = ((MotionParamTimeFn)D_003BD910[prm->func])(mot, prm++, t);
                dst->partFlags |= CPARTS_MOTION_SET;
            }
        } else {
            if (prm->kind == i && prm->sub == MOTION_CH_SCALE_X)
                prm++;
            if (prm->kind == i && prm->sub == MOTION_CH_SCALE_Y)
                prm++;
            if (prm->kind == i && prm->sub == MOTION_CH_SCALE_Z)
                prm++;
        }
    }
}
