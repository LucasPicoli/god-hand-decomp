/* include/godhand/objField.h - small field helpers the effect setup code calls.
 *
 * Obj0000_Set_Field_50_173998, Obj0000_Set_Byte_54 and the three CopyVec3
 * helpers write fixed offsets of the record the caller passes. In the setup
 * code at 0x160E78 and its siblings that record is a 0x60-byte slot from the
 * array at owner + 0x628, and field 0x50 gets a pointer to node + 0x80. The
 * breakable objects keep the same record for their debris (cOmBreakDebris).
 *
 * Set_Field_50 and Set_Byte_54 are defined in the monolith 000000.c, the
 * CopyVec3 helpers in the carved TU 0014b6f8.c, ForwardVec3At30_147C60 in
 * 00124f60.c. Each definition includes this header, so a drifted prototype
 * fails to compile.
 */
#ifndef GODHAND_OBJFIELD_H
#define GODHAND_OBJFIELD_H

#include "godhand/angle.h"
#include "godhand/cEmManage.h"
#include "godhand/cVecType.h"
#include "godhand/mtx.h"
#include "godhand/vu0.h"

/* One piece of debris a breakable object throws (the 0x60-byte record above). */
typedef struct cOmBreakDebris {
    cVec pos;                           /* 0x00 */
    cVec rot;                           /* 0x10 Euler angles */
    cVec vel;                           /* 0x20 */
    cVec spin;                          /* 0x30 */
    cVec scale;                         /* 0x40 */
    float *mtx;                         /* 0x50 matrix the piece follows until it falls */
    unsigned char active;               /* 0x54 */
    char unk55[3];
    float gravity;                      /* 0x58 */
    char unk5C[4];
} cOmBreakDebris;                       /* 0x60 */

/* Store the pointer value at offset 0x50 of rec. */
extern void Obj0000_Set_Field_50_173998(void *rec, void *value);

/* Store the low byte of value at offset 0x54 of rec. */
extern void Obj0000_Set_Byte_54(void *rec, int value);

/* The byte at offset 0x54 of rec. It returns int: the callers compare $v0 as it comes back. */
extern int GetField_54_173900(void *rec);

/* Copy x, y and z from src into the vector at offset 0x20 of rec. */
extern void CopyVec3ToField20_173908(char *rec, float *src);

/* Copy x, y and z from src into the vector at offset 0x30 of rec. */
extern void CopyVec3ToField30_173938(char *rec, float *src);

/* Copy x, y and z from src into the vector at offset 0x40 of rec. */
extern void CopyVec3ToField40_173968(char *rec, float *src);

/* Write the translation row of the 4x4 matrix mtx (floats 12 to 14) to dst.
 * dst reaches func_00150710 untouched in $a0. */
extern void ForwardVec3At30_147C60(void *dst, float *mtx);

/* Start the piece moving from mtx, with the scale reset to 1. The helper is our guess. */
static __inline__ void cOmBreakDebris_launch(cOmBreakDebris *rec, float *mtx, cVec *vel, cVec *spin,
                                             float gravity)
{
    cVec scale;

    Obj0000_Set_Byte_54(rec, 1);
    Obj0000_Set_Field_50_173998(rec, mtx);
    ForwardVec3At30_147C60(rec, mtx);
    func_00147C88(&rec->rot, mtx, 0);
    /* (char *): the three take the record as bytes */
    CopyVec3ToField20_173908((char *)rec, &vel->x);
    CopyVec3ToField30_173938((char *)rec, &spin->x);
    cVec_set4(&scale, 1.0f, 1.0f, 1.0f, 1.0f);
    CopyVec3ToField40_173968((char *)rec, &scale.x); /* (char *): as above */
    rec->gravity = gravity;
}

/* *out = *in * s, x, y and z, through a work copy (0x1C2F3C to 0x1C2F5C). */
static __inline__ void cVec_scaleTo(cVec *out, const cVec *in, float s)
{
    cVec tmp __attribute__((aligned(16)));

    VU0_LQC2_SQC2_MEM(4, &tmp, in);
    VU0_VSCALE_XYZ_MEM(&tmp, 0, s);
    VU0_LQC2_SQC2_MEM(4, out, &tmp);
}

/* *dst += *rhs, x, y and z. */
static __inline__ void cVec_addTo(cVec *dst, const cVec *rhs)
{
    VU0_VADD_XYZ_IP(dst, 0, rhs);
}

/* The matrix the piece is drawn with, from its rotation, position and scale; then the fall:
 * gravity, and off once the piece falls faster than minVelY. */
static __inline__ void cOmBreakDebris_finish(cOmBreakDebris *rec, float rate, float minVelY)
{
    float mtx[16] __attribute__((aligned(16)));

    MtxInitRotVec(mtx, &rec->rot, 0);
    CopyVec3ToField30_147C40(mtx, &rec->pos);
    MtxMulScaleVec(mtx, mtx, &rec->scale);
    MtxCopy(rec->mtx, mtx);
    rec->vel.y += rec->gravity * rate;
    if (rec->vel.y < minVelY) {
        Obj0000_Set_Byte_54(rec, 0);
    }
}

/* One step of the piece's fall at the frame's speed rate: move and turn it, then the rest. The
 * helpers are our guess. */
static __inline__ void cOmBreakDebris_update(cOmBreakDebris *rec, float minVelY)
{
    if (GetField_54_173900(rec) == 1) {
        float rate = cEmManage_GetSpeedRate(&D_005864F0);
        cVec step __attribute__((aligned(16)));

        cVec_scaleTo(&step, &rec->vel, rate);
        cVec_addTo(&rec->pos, &step);
        cVec_scaleTo(&step, &rec->spin, rate);
        cVec_addTo(&rec->rot, &step);
        Adjust_theta_vec(&rec->rot.x);
        cOmBreakDebris_finish(rec, rate, minVelY);
    }
}

/* The same with the turn added to rot through the record's address (lqc2 and sqc2 0x10($s1) at
 * 0x1C2F9C and 0x1C2FA8, 0x1BCA44 and 0x1BCA50), where cOmBreakDebris_update goes through rot's
 * own: with that, 2 words differ in func_001C2DA0 (of 180) and in func_001BC748 (of 243). */
static __inline__ void cOmBreakDebris_updateByRec(cOmBreakDebris *rec, float minVelY)
{
    if (GetField_54_173900(rec) == 1) {
        float rate = cEmManage_GetSpeedRate(&D_005864F0);
        cVec step __attribute__((aligned(16)));
        cVec *rot;

        cVec_scaleTo(&step, &rec->vel, rate);
        cVec_addTo(&rec->pos, &step);
        cVec_scaleTo(&step, &rec->spin, rate);
        rot = &rec->rot;
        /* (int): the member's offset, which the macro takes */
        VU0_VADD_XYZ_IP(rec, (int)&((cOmBreakDebris *)0)->rot, &step);
        Adjust_theta_vec(&rot->x);
        cOmBreakDebris_finish(rec, rate, minVelY);
    }
}

#endif
