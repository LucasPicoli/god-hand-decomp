/* sn-2.95.3-136 matched TU. */
#include "godhand/cPlCamera.h"
#include "godhand/cCamera.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"
#include "godhand/player.h"
#include "godhand/pl00.h"
#include "godhand/sceVu0.h"
#include "godhand/mtx.h"
#include "godhand/fpu.h"
#include "godhand/cVec.h"

/* 1 while none of the top three object flags is set (0x13B040 to 0x13B05C). Retail builds the
 * 0/1 with a branch and then compares it with 1. */
static __inline__ unsigned char cGameObj_isFree(cGameObj *obj)
{
    if ((obj->objFlags & 0xE0000000) == 0)
        return 1;
    return 0;
}

/* The lock-on camera: count down the wait, blend the target toward the pose object, probe
 * the ground ahead of the player, turn the heading, blend the eye and the fov. */
__attribute__((section(".text.func_0013AD90")))
void func_0013AD90(struct cPlCamera *self)
{
    float m[4][4];
    cVec hit;
    cVec at;
    cVec ahead;
    cVec probe;
    cVec ofs;
    cVec back;
    cVec rot;
    cVec dir;                   /* the up vector, then the eye direction (both at sp+0xE0) */
    cVec look;
    CVEC_TEMPS;
    float t;
    float drop;
    cGameObj *pl;
    float len;
    float s;
    float fov;

    cVec_zero(&hit);
    if (self->unk518 != 0)
        self->unk518--;
    t = ((pl00 *)Getplayer())->unk15F0;
    cVec_zero(&at);
    MtxInitRotVec(m[0], &self->pose.obj->rot, 0);
    m[3][0] = self->pose.obj->pos->x;
    m[3][1] = self->pose.obj->pos->y;
    m[3][2] = self->pose.obj->pos->z;
    sceVu0ApplyMatrix(&at, m[0], &self->pose.ofs);
    self->base.target.x = self->base.target.x * t + at.x * (1.0f - t);
    self->base.target.y =
        self->base.target.y * t + (at.y + self->unk510) * (1.0f - t);
    self->base.target.z = self->base.target.z * t + at.z * (1.0f - t);
    cVec_zero(&ahead);
    cVec_zero(&probe);
    ahead.x = 0.0f;
    ahead.y = 0.0f;
    ahead.z = 1.0f;
    pl = Getplayer();
    drop = 0.0f;
    cVec_applyMatrix(&ahead, pl->mtx);
    ahead.y = Getplayer()->pos->y + 1.0f;
    CVEC_ASSIGN(probe, Getplayer()->pos);
    probe.y += 1.0f;
    if (func_0012ED60(&D_005CAE50, &probe, &ahead, &hit, 0, 1, 0, 0, 0, 0, 0, 0, 0,
                      1) != 1) {
        probe.x = ahead.x;
        probe.y = ahead.y;
        probe.z = ahead.z;
        probe.y = Getplayer()->pos->y - 1.0f;
        if (ChkLine(&ahead, &probe, &hit, 0, 7, 0, 0, 0, 0, 0, 0, 0, 1) == 1)
            drop = hit.y - Getplayer()->pos->y;
        drop *= -1.5f;
    }
    self->groundDrop = self->groundDrop * 0.8f + drop * 0.2f;
    cVec_zero(&ofs);
    cVec_zero(&back);
    cVec_zero(&rot);
    if (((pl00 *)Getplayer())->held != 0 &&
        cGameObj_isFree(((pl00 *)Getplayer())->held) == 1) {
        D_003BD6DC += Turn_dest_dir(D_003BD6DC,
                                    Adjust_theta(self->pose.obj->rot.y + self->pose.rotOfs.y),
                                    0.049087387f);
    } else {
        int keys = D_007474A0.padHeld;
        if (keys & 8)
            D_003BD6DC += 0.08726646f;
        if (keys & 4)
            D_003BD6DC -= 0.08726646f;
        if (D_007474A0.padBtn & 0x400)
            D_003BD6DC = Getplayer()->rot.y;
    }
    wrapThetaInPlace(&D_003BD6DC);
    rot.x = Adjust_theta(self->pose.obj->rot.x + self->pose.rotOfs.x);
    rot.y = D_003BD6DC;
    rot.z = 0.0f;
    MtxInitRotVec(m[0], &rot, 0);
    m[3][0] = at.x;
    m[3][1] = at.y;
    m[3][2] = at.z;
    back.x = 0.0f;
    back.y = 0.0f;
    back.z = -self->pose.dist;
    sceVu0ApplyMatrix(&ofs, m[0], &back);
    self->base.eye.x = self->base.eye.x * t + ofs.x * (1.0f - t);
    self->base.eye.y = self->base.eye.y * t +
                       (ofs.y + self->groundDrop - self->unk510 * 0.6f) * (1.0f - t);
    self->base.eye.z = self->base.eye.z * t + ofs.z * (1.0f - t);
    cVec_set4(&dir, 0.0f, 1.0f, 0.0f, 1.0f);        /* the up vector */
    cVec_copy3(&self->up, &dir);
    cVec_zero(&dir);                                /* then from the target to the eye */
    CVEC_COPY(look, self->pose.obj->pos);
    look.y += self->pose.ofs.y;
    CVEC_SUB(&self->base.eye, &self->base.target);
    dir.x = ret_.x;
    dir.y = ret_.y;
    dir.z = ret_.z;
    FPU_SQRT_S(len, dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    s = (len + D_003BD6D8) / len;
    dir.x *= s;
    dir.y *= s;
    dir.z *= s;
    fov = self->unk510 * 15.0f + 31.0f;
    if (fov > 45.0f)
        fov = 45.0f;
    self->base.fov = self->base.fov * 0.9f + fov * 0.1f;
}
