/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cModel.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"
#include "godhand/player.h"
#include "godhand/fpu.h"

#define EM_NO_HEAD_TRACK    0x264   /* the enemy whose part 37 tracks the player (cEm00.h 0x744) */
#define HEAD_PART           37

/* Enemy 0x264 turns its head toward the player. Returns at once for any other emNo, or when
 * child 37 is missing; otherwise turns the head part toward a point 1.7 above the player,
 * pitch clamped to 45 degrees from level and yaw to 45 degrees off the body's back direction,
 * by speedRate * 3 degrees a frame, and sets CPARTS_EXTRA_YAW. */
__attribute__((section(".text.cEm00_turnHeadToPlayer")))
void cEm00_turnHeadToPlayer(cEm00 *self)
{
    /* As 001482c0.c tests emNo; with ==, 10 words differ. */
    if ((self->emNo ^ EM_NO_HEAD_TRACK) == 0) {
        cGameObj *pl = Getplayer();
        cVec target;
        cVec dir;
        cVec ang;
        int frame[4];   /* the child accessor's copy of partNum lands here */
        CVEC_TEMPS;
        cOmBase *head;
        float yaw;
        float len;

        VU0_SQC2_VF0_MEM(&target, 0);
        VU0_SQC2_VF0_MEM(&dir, 0);
        VU0_SQC2_VF0_MEM(&ang, 0);
        CVEC_ASSIGN(target, pl->pos);
        target.y += 1.7f;
        head = cOmBase_childAt((cOmBase *)self, frame, HEAD_PART); /* defined on cOmBase */
        if (head != 0) {
            yaw = Adjust_theta(self->rot.y + 3.1415927f);
            /* target - head->pos, as pl00_throwWeapon (0012afe8.c) writes it, with
             * head->pos bound before the zero store as CVEC_SET_SUB_Z (cVec.h) binds it:
             * unbound, 4 words differ; binding &target too gives 123 for 122 instructions.
             * The copy into dir has no self-check, so it is written out. */
            {
                cVec *b_ = head->pos;

                VU0_SQC2_VF0_MEM(&tmp_, 0);
                VU0_VSUB_XYZ_MEM(&tmp_, 0, &target, b_);
            }
            VU0_LQC2(4, &tmp_, 0);
            VU0_SQC2_MEM(4, &ret_, 0);
            dir.x = ret_.x;
            dir.y = ret_.y;
            dir.z = ret_.z;
            FPU_SQRT_S(len, dir.x * dir.x + dir.z * dir.z);
            ang.x = -capVu0Atan2(dir.y, len);
            ang.y = capVu0Atan2(dir.x, dir.z);
            ang.x = Turn_dest_dir(ang.x, 0.0f, 0.7853982f);
            ang.y = Turn_dest_dir(yaw, ang.y, 0.7853982f);
            head->rot.x += Turn_dest_dir(head->rot.x, ang.x, self->speedRate * 0.05235988f);
            head->extraYaw += Turn_dest_dir(head->extraYaw, ang.y, self->speedRate * 0.05235988f);
            head->partFlags |= CPARTS_EXTRA_YAW;
        }
    }
}
