/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136, fp_hazard_rules sqrt,fdiv,mtc1, c_flags_add -f=-ffast-math */
#include "godhand/cEm00.h"
#include "godhand/cCoreSave.h"
#include "godhand/motion.h"
#include "godhand/player.h"
#include "godhand/mtx.h"
#include "godhand/vu0.h"

extern void CopyVec3ToField30_147C40(float *a0, float *a1);
extern void sceVu0ApplyMatrix(void *dst, void *m, void *src);
extern float Tramp_001F7DF8_00101E28(void *a0);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void func_0026DB00(void *a0, int a1, int a2);

/* Byte offset of a field, for the VU0 macros that take an immediate. */
#define CEM00_OFFSET(field) ((int)&((cEm00 *)0)->field)
#define EM_JUMP_MAX_SPEED   5.0f    /* cap of the horizontal speed toward the player */
#define EM_JUMP_DRAG        0.1f    /* share of unk580 the jump loses each frame */
/* unk176C of cEm00 (padding there): frames the enemy waits after the jump, by game level. */
#define EM_JUMP_WAIT(self)  (*(float *)&(self)->unk176C)

/* The frame: a rotation matrix and four quadword temporaries. */
typedef struct JumpFrame {
    float rot[16];                  /* 0x00 */
    cVec ofs;                       /* 0x40 the jump offset in the enemy's frame, then in the world */
    cVec vel;                       /* 0x50 */
    cVec tmp;                       /* 0x60 */
    cVec dir;                       /* 0x70 */
    cVec scaled;                    /* 0x80 */
} JumpFrame;

/* An enemy's jump toward the player. Step 0 plays the jump motion, wakes the
 * three sub-objects (starting phase 3 of the first on game level 5), puts the
 * fixed offset (-0.0904, 0, 0.9754) times scale into the world, and stores in
 * unk580 the horizontal direction from that point to the player, scaled to at
 * most 5. Step 1 moves the position by that speed, lets it decay by a tenth a
 * frame, sets the wait by game level and, at the motion end, switches to state
 * (0, 0xA5, 0, 0). A move flag 1 then calls func_0026DB00. */
__attribute__((section(".text.cEm00_moveJumpToPlayer")))
void cEm00_moveJumpToPlayer(cEm00 *self)
{
    cVec *sc;
    JumpFrame fr __attribute__((aligned(16)));
    cVec *dir;
    cGameObj *pl;
    cVec *src;
    float *step;
    float speed, len, inv, k, x, z;
    float one;
    int sel, res, sub;

    VU0_SQC2_VF0(&fr, 0x40);
    VU0_SQC2_VF0(&fr, 0x50);
    self->emFlags = self->emFlags | 0x30400;
    switch (self->step) {
    case 0:
        /* retail clears unk1864 twice */
        self->unk1864 = 0;
        self->unk1864 = 0;
        sel = Obj0000_Get_Byte_17C3_NZ_2_276468(self) & 0xFFFF;
        res = EM_RES(self);
        func_002A8578(self, EM_RES_REC(res, 0x3D70), EM_RES_REC(res, 0x3D74), 0xA, 0.0f, sel, 0);
        if (cCoreSave_getGameLevel(&D_00569B70) == 5) {
            if (self->sub0 != 0) {
                cGameObj_startPhase3((struct cGameObj *)self->sub0, 0, 1);
            }
            if (self->sub1 != 0) {
                func_002831C8((struct cGameObj *)self->sub1, 0, 1);
            }
            if (self->sub2 != 0) {
                ClearBytes2F4To2F7_283170((char *)self->sub2);
            }
        } else {
            if (self->sub0 != 0) {
                cGameObj_startPhase3((struct cGameObj *)self->sub0, 0, 0);
            }
            sub = self->sub1;
            if (sub != 0) {
                func_002831C8((struct cGameObj *)self->sub1, 0, 0);
            }
            if (self->sub2 != 0) {
                ClearBytes2F4To2F7_283170((char *)self->sub2);
            }
        }
        sc = &self->scale;
        fr.ofs.x = -0.0904000029f;
        fr.ofs.z = 0.975399971f;
        *(int *)&fr.ofs.y = 0;
        VU0_LQC2(4, &fr, 0x40);
        VU0_LQC2(5, sc, 0);
        VU0_VMUL_XYZ(4, 4, 5);
        VU0_SQC2(4, &fr, 0x40);
        MtxInitRotY(fr.rot, self->rot.y);
        CopyVec3ToField30_147C40(fr.rot, (float *)self->pos);
        {
            cVec *ofs = &fr.ofs;

            sceVu0ApplyMatrix(ofs, fr.rot, ofs);
            ofs = 0;
        }
        do { } while (0);
        pl = Getplayer();
        dir = &fr.dir;
        VU0_ZERO_VSUB_XYZ_MEM(&fr, 0x70, pl->pos, &fr.ofs);
        VU0_LQC2(4, dir, 0);
        VU0_SQC2(4, &fr, 0x60);
        x = fr.tmp.x;
        z = fr.tmp.z;
        fr.vel.x = x;
        fr.vel.z = z;
        /* volatile keeps the store out of the clamp's delay slot */
        *(volatile int *)&fr.vel.y = 0;
        speed = __builtin_sqrtf(x * x + z * z);
        /* a barrier: without it the 5.0 load is hoisted above the sqrt */
        do { } while (0);
        if (EM_JUMP_MAX_SPEED < speed) {
            speed = EM_JUMP_MAX_SPEED;
        }
        VU0_SQC2_VF0(&fr, 0x70);
        {
            cVec *vel = &fr.vel;

            len = Tramp_001F7DF8_00101E28(vel);
            vel = 0;
        }
        if (len > 0.0f) {
            inv = 1.0f / len;
            fr.dir.w = fr.vel.w;
            fr.dir.x = fr.vel.x * inv;
            fr.dir.y = fr.vel.y * inv;
            fr.dir.z = fr.vel.z * inv;
        }
        VU0_LQC2(4, dir, 0);
        VU0_SQC2(4, &fr, 0x60);
        fr.vel.x = fr.tmp.x;
        fr.vel.y = fr.tmp.y;
        fr.vel.z = fr.tmp.z;
        VU0_LQC2(4, &fr, 0x50);
        VU0_LOAD_SCALAR(5, speed);
        VU0_VMULX_XYZ(4, 4, 5);
        VU0_SQC2(4, &fr, 0x50);
        src = &self->unk580;
        if (src != &fr.vel) {
            float *d = (float *)src;
            float vx = fr.vel.x;
            float vy = fr.vel.y;
            float vz;

            /* volatile on the middle store and the last read: retail's order */
            d[0] = vx;
            *(volatile float *)&d[1] = vy;
            vz = *(volatile float *)&fr.vel.z;
            d[2] = vz;
        }
        self->step += 1;
        /* fallthrough */
    case 1:
        k = EM_JUMP_DRAG;
        step = (float *)&fr.scaled;
        VU0_LQC2(4, &self->unk580, 0);
        VU0_SQC2(4, &fr, 0x80);
        VU0_LQC2(4, &fr, 0x80);
        VU0_LOAD_SCALAR(5, k);
        VU0_VMULX_XYZ(4, 4, 5);
        VU0_SQC2(4, &fr, 0x80);
        VU0_LQC2(4, step, 0);
        VU0_SQC2(4, &fr, 0x70);
        k = self->speedRate;
        VU0_LQC2(4, &fr.dir, 0);
        VU0_SQC2(4, &fr, 0x80);
        VU0_LQC2(4, &fr, 0x80);
        VU0_LOAD_SCALAR(5, k);
        VU0_VMULX_XYZ(4, 4, 5);
        VU0_SQC2(4, &fr, 0x80);
        VU0_LQC2(4, step, 0);
        VU0_SQC2(4, &fr, 0x60);
        step = (float *)&fr.vel;
        fr.vel.x = fr.tmp.x;
        fr.vel.y = fr.tmp.y;
        fr.vel.z = fr.tmp.z;
        VU0_LQC2(4, self, CEM00_OFFSET(unk580));
        VU0_LQC2(5, step, 0);
        VU0_VSUB_XYZ(4, 4, 5);
        VU0_SQC2(4, self, CEM00_OFFSET(unk580));
        VU0_VADD_XYZ_IP(self->pos, 0, step);
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        case 1:
        default:
            EM_JUMP_WAIT(self) = 150.0f;
            break;
        case 2:
            EM_JUMP_WAIT(self) = 120.0f;
            break;
        case 3:
            EM_JUMP_WAIT(self) = 90.0f;
            break;
        case 4:
            EM_JUMP_WAIT(self) = 90.0f;
            break;
        case 5:
            EM_JUMP_WAIT(self) = 60.0f;
            break;
        }
        if (moveMotion(self) != 0) {
            self->mode = 0;
            self->phase = 0xA5;
            self->emFlags = self->emFlags | 0x1000000;
            self->step = 0;
            self->stepArg = 0;
        }
        one = 1.0f;
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, one);
        cObjBase_addNullSpeed((cObjBase *)self, one);
        break;
    }
    if (self->seqFlags & 1) {
        func_0026DB00(self, 0, 0);
    }
}
