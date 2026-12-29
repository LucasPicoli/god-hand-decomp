/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cGameObj.h"
#include "godhand/cOl40.h"
#include "godhand/angle.h"
#include "godhand/cCamera.h"
#include "godhand/player.h"
#include "godhand/cEmManage.h"
#include "godhand/mtx.h"
#include "godhand/objField.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"

/* No header prototypes: many files declare these themselves. MtxMulScaleVec's definition
 * (00147bb0.c) takes ints. */
extern void MtxMulScaleVec(int dst, int src, int scale);
extern void MtxCopy(void *dst, void *src);
/* objField.h leaves this one local: other callers read an int. */
extern unsigned char GetField_54_173900(unsigned char *a0);

/* The casts in the two getters: obj starts with cGameObj's fields, and a virtual call adds its
 * delta in bytes. */
static __inline__ cVec *get_pos(void *obj)
{
    cGameObjVt *vt = cGameObj_vt((cGameObj *)obj); /* cast: as above */
    /* (char *): the delta is in bytes */
    return vt->lockOn((char *)obj + vt->lockOnDelta);
}

static __inline__ cVec *get_rot(void *obj)
{
    cGameObjVt *vt = cGameObj_vt((cGameObj *)obj); /* cast: as above */
    /* (char *): the delta is in bytes */
    return vt->getRot((char *)obj + vt->getRotDelta);
}

static __inline__ void vec_scale_to(cVec *out, const cVec *in, float s)
{
    cVec tmp;

    VU0_LQC2_SQC2_MEM(4, &tmp, in);
    VU0_VSCALE_XYZ_MEM(&tmp, 0, s);
    VU0_LQC2_SQC2_MEM(4, out, &tmp);
}

static __inline__ void debris_update(cOmBreakDebris *rec)
{
    /* (unsigned char *): the accessor takes the record's bytes */
    if (GetField_54_173900((unsigned char *)rec) == 1) {
        float rate = cEmManage_GetSpeedRate(&D_005864F0);
        cVec step;

        vec_scale_to(&step, &rec->vel, rate);
        CVEC_ADD_TO(rec->pos, &step);

        vec_scale_to(&step, &rec->spin, rate);
        CVEC_ADD_TO(rec->rot, &step);

        Adjust_theta_vec(&rec->rot.x);
        {
            float mtx[16];

            MtxInitRotVec(mtx, &rec->rot, 0);
            CopyVec3ToField30_147C40(mtx, &rec->pos);
            /* (int): as the definition takes them */
            MtxMulScaleVec((int)mtx, (int)mtx, (int)&rec->scale);
            MtxCopy(rec->mtx, mtx);
        }
        rec->vel.y += rec->gravity * rate;
        if (rec->vel.y < -1000.0f) {
            Obj0000_Set_Byte_54(rec, 0);
        }
    }
}

/* Mode 0 of cOl40's phase table D_003BDB38, run by func_001841E8. While the
 * object stands: func_001846D8, the shake (func_00186398), then offer the
 * action (func_001B7EE0, 3.5) if the part on the player's side is still
 * there: part 1 within 45 degrees of rot.y, part 4 of rot.y + 90, part 3 of
 * rot.y - 90, part 2 otherwise. Then update the six parts while any is left, or break the
 * whole object (func_00185180) once all are dead, and move the debris. */
__attribute__((section(".text.func_001842B0")))
void func_001842B0(cOl40 *self)
{
    unsigned int i;

    /* (unsigned char *): the definition takes the object's bytes */
    if (cOl40_isDead((unsigned char *)self) == 0) {
        float ang0;
        float ang1;
        float ang2;

        func_001846D8(self);
        func_00186398(self);

        /* + 0.0f is retail's add.s (0x184338); without it, 264 for 266 instructions */
        ang0 = Adjust_theta(get_rot(self)->y + 0.0f);
        ang1 = Adjust_theta(get_rot(self)->y + 1.5707964f);
        ang2 = Adjust_theta(get_rot(self)->y + -1.5707964f);

        if (Dest_ck(&get_pos(self)->x, ang0, &get_pos(Getplayer())->x, 0.7853982f) != 0) {
            if (self->unk65B[1] == 0) {
                func_001B7EE0(self, 3.5f);
            }
        } else if (Dest_ck(&get_pos(self)->x, ang1, &get_pos(Getplayer())->x, 0.7853982f) != 0) {
            if (self->unk65B[4] == 0) {
                func_001B7EE0(self, 3.5f);
            }
        } else if (Dest_ck(&get_pos(self)->x, ang2, &get_pos(Getplayer())->x, 0.7853982f) != 0) {
            if (self->unk65B[3] == 0) {
                func_001B7EE0(self, 3.5f);
            }
        } else {
            if (self->unk65B[2] == 0) {
                func_001B7EE0(self, 3.5f);
            }
        }
    }

    if (self->unk65B[1] == 0 || self->unk65B[2] == 0 ||
        self->unk65B[3] == 0 || self->unk65B[4] == 0 ||
        self->unk65B[5] == 0 || self->unk65B[6] == 0) {
        func_00184A40(self);
        func_00184B60(self);
        func_00184CE0(self);
        func_00184E60(self);
        func_00184FE0(self);
        func_001850B0(self);
    } else {
        /* (unsigned char *): as for cOl40_isDead */
        func_00185180((unsigned char *)self);
    }

    for (i = 0; i < OL40_DEBRIS_NUM; i++) {
        debris_update(&self->debris[i]);
    }
}
