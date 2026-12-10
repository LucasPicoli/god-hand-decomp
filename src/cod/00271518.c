/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136 */
#include "godhand/cEm00.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cOmBase.h"
#include "godhand/player.h"
#include "godhand/rand.h"
#include "godhand/capVu0.h"
#include "godhand/mtx.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

#define EM_HIT_LIFT_LOW   0.4f      /* lift of the spark for most enemies */
#define EM_HIT_LIFT_HIGH  0.8f      /* lift for enemies 0x260, 0x264 and 0x265 */
#define EM_HIT_JITTER     0.1f      /* random spread of the spark point */
#define EM_HIT_SPREAD     0.2f      /* random spread across the hit direction */
#define EM_CHILD_HIT      4         /* the enemy's child used when no take is linked */
#define PL_CHILD_HAND     20        /* the player's child the throw kinds put the spark on */
#define TAKE_KIND_THROW_A 0x21
#define TAKE_KIND_THROW_B 0x2B

/* The frame of func_00271518: one block retail addresses by sp offset. */
typedef struct HitPointFrame {
    float rot[16];                  /* 0x00 rotation about y toward the hit direction */
    cVec ofs;                       /* 0x40 offset in that frame */
    cVec tmp;                       /* 0x50 */
    cVec dir;                       /* 0x60 hit point minus the enemy's position */
} HitPointFrame;

/* The child at idx of b, or 0. The part count is stored at frame (retail keeps
 * the dead store) inside the test, as the house helper of cOmBase does. */
static __inline__ cOmBase *HitPoint_child(cOmBase *b, int idx, int *frame)
{
    int cnt;

    if ((*frame = cnt = b->partNum), (idx >= 0 && idx < cnt))
        return b->children[idx];
    return 0;
}

/* Where the spark of the enemy's current hit goes, into pos. With a linked
 * take: its hit point, pushed out along the hit direction with a random spread
 * (most enemies), or jittered in place (enemies 0x260, 0x264, 0x265, 0x26A).
 * With no take: the position of the enemy's child 4. A take of the two throw
 * kinds then moves it onto the player's child 20. */
__attribute__((section(".text.func_00271518")))
void func_00271518(cEm00 *self, cVec *pos)
{
    HitPointFrame fr __attribute__((aligned(16)));
    cGameObj *pl;
    cDamageTake *take;
    float lift;
    float *tmp;

    pl = Getplayer();
    switch (self->emNo) {
    default:
        lift = EM_HIT_LIFT_LOW;
        break;
    case 0x264:
        lift = EM_HIT_LIFT_HIGH;
        break;
    case 0x260:
        lift = EM_HIT_LIFT_HIGH;
        break;
    case 0x265:
        lift = EM_HIT_LIFT_HIGH;
        break;
    }
    take = (cDamageTake *)self->unk698;
    if (take != 0) {
        VU0_SQC2_VF0(&fr, 0x40);
        VU0_LQC2_SQC2_MEM(4, &fr.tmp, &take->unk20);
        tmp = (float *)&fr.tmp;
        if ((float *)pos != tmp) {
            float x = fr.tmp.x;
            float y = fr.tmp.y;
            float z = fr.tmp.z;

            pos->x = x;
            pos->y = y;
            pos->z = z;
        }
        switch (self->emNo) {
        default: {
            cVec *at = self->pos;
            float x, y, z;

            /* The zero store as its own statement keeps pos and at live one
             * instruction longer, which gives retail's register pick. */
            VU0_SQC2_VF0_MEM(&fr, 0x60);
            VU0_VSUB_XYZ_MEM(&fr, 0x60, pos, at);
            VU0_LQC2(4, &fr.dir, 0);
            VU0_SQC2(4, &fr, 0x50);
            x = fr.tmp.x;
            y = fr.tmp.y;
            z = fr.tmp.z;
            fr.ofs.x = x;
            fr.ofs.y = y;
            fr.ofs.z = z;
            MtxInitRotY(fr.rot, capVu0Atan2(x, z));
            fr.ofs.x = fRand1_1() * EM_HIT_SPREAD;
            fr.ofs.y = fRand1_1() * EM_HIT_SPREAD;
            fr.ofs.z = lift + fRand1_1() * EM_HIT_JITTER;
            sceVu0ApplyMatrix(&fr.ofs, fr.rot, &fr.ofs);
            pos->x = self->pos->x + fr.ofs.x;
            pos->z = self->pos->z + fr.ofs.z;
            break;
        }
        case 0x260:
        case 0x264:
        case 0x265:
        case 0x26A:
            pos->x = pos->x + fRand1_1() * EM_HIT_JITTER;
            pos->y = pos->y + fRand1_1() * EM_HIT_JITTER;
            pos->z = pos->z + fRand1_1() * EM_HIT_JITTER;
            break;
        }
    } else {
        cVec *at = HitPoint_child((cOmBase *)self, EM_CHILD_HIT, (int *)&fr)->pos;

        if (pos != at) {
            pos->x = at->x;
            pos->y = at->y;
            pos->z = at->z;
        }
    }
    {
        short kind = ((cDamageTake *)self->unk698)->kind;

        if (kind == TAKE_KIND_THROW_A || kind == TAKE_KIND_THROW_B) {
            cVec *at = HitPoint_child((cOmBase *)pl, PL_CHILD_HAND, (int *)&fr)->pos;

            if (pos != at) {
                pos->x = at->x;
                pos->y = at->y;
                pos->z = at->z;
            }
        }
    }
}
