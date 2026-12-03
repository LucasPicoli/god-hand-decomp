/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/gameWork.h"
#include "godhand/mtx.h"
#include "godhand/pl00.h"
#include "godhand/player.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"

extern void CopyVec3ToField30_147C40(float *a0, float *a1);

typedef struct Frame270 {
    float mtx[16];
    float inv[16];
    cVec box;
    cVec local;     /* retail stores the local point here (sp+0xC0) and never reads it */
    cVec p0;
    cVec p1;
} Frame270;

/* 1 when the enemy can reach the player: the player is alive, not flashing
 * and catchable, hit checks are on, the player stands inside the box for
 * the enemy's emNo in front of it, and nothing blocks the line between
 * them half a unit up. Then the enemy flashes for 30 frames and stops being
 * solid. */
__attribute__((section(".text.func_00270DB0")))
int func_00270DB0(cEm00 *self)
{
    cGameObj *pl;
    unsigned long gameFlags;            /* unsigned long: retail shifts with dsrl */
    unsigned long noHit;
    Frame270 f;
    cVec *p1;
    float lx, ly, lz, bx, by;

    pl = Getplayer();
    if (pl->hitFlash > 0.0f)
        return 0;
    gameFlags = D_00747A2C.unk00;
    noHit = (gameFlags >> 3) & 1;   /* bit 3 skips hit checks; testing (gameFlags >> 3) & 1 directly is 231 words, 3 off */
    if (noHit)
        return 0;
    if (pl->hp <= 0)
        return 0;
    if (Obj0000_IsSet_Field_15F4_Bit_1000_12C530((pl00 *)pl) != 0)
        return 0;

    VU0_SQC2_VF0_MEM(&f.box, 0);
    switch (self->emNo) {
    case 0x275:
    case 0x276:
        f.box.x = 0.4f;
        f.box.y = 0.5f;
        f.box.z = 1.5f;
        break;
    case 0x220:
    case 0x221:
    case 0x222:
    case 0x223:
        f.box.x = 1.0f;
        f.box.y = 0.5f;
        f.box.z = 2.0f;
        break;
    case 0x20A:
    case 0x20B:
    case 0x20E:
    case 0x218:
    case 0x245:
    case 0x246:
    case 0x247:
    case 0x250:
    case 0x251:
    case 0x278:
    case 0x279:
        f.box.x = 0.7f;
        f.box.y = 0.5f;
        f.box.z = 1.8f;
        break;
    case 0x260:
    case 0x265:
        /* the same box as 0x220-0x223, a second copy as in retail; one merged arm is 33 words off */
        f.box.x = 1.0f;
        f.box.y = 0.5f;
        f.box.z = 2.0f;
        break;
    case 0x264:
        f.box.x = 1.0f;
        f.box.y = 0.5f;
        f.box.z = 4.0f;
        break;
    case 0x21C:
        if (self->weapon366 != 0) {
            f.box.x = 1.5f;
            f.box.y = 0.5f;
            f.box.z = 2.5f;
            break;
        }
        /* fallthrough */
    default:
        f.box.x = 0.7f;
        f.box.y = 0.5f;
        f.box.z = 1.5f;
        break;
    case 0x211:
        f.box.x = 1.0f;
        f.box.y = 10.0f;
        f.box.z = 1.0f;
        break;
    }

    VU0_SQC2_VF0_MEM(&f.local, 0);
    MtxInitRotY(f.mtx, self->rot.y);
    CopyVec3ToField30_147C40(f.mtx, (float *)self->pos);
    MtxInverse(f.inv, f.mtx);
    p1 = &f.p1;     /* bound: &f.p1 at the three uses is 11 words off */
    VU0_LQC2(4, pl->pos, 0);
    VU0_SQC2_MEM(4, &f.p1, 0);
    sceVu0ApplyMatrix(p1, f.inv, p1);
    VU0_LQC2(4, p1, 0);
    VU0_SQC2_MEM(4, &f.p0, 0);

    bx = f.box.x;
    lx = f.p0.x;
    ly = f.p0.y;
    lz = f.p0.z;
    /* dead stores retail makes; without them 34 words off */
    f.local.x = lx;
    f.local.y = ly;
    f.local.z = lz;
    if (lx < -bx)
        return 0;
    if (bx < lx)
        return 0;
    by = f.box.y;
    if (ly < -by)
        return 0;
    if (by < ly)
        return 0;
    if (lz < 0.0f)
        return 0;
    if (f.box.z < lz)
        return 0;

    VU0_SQC2_VF0_MEM(&f.p0, 0);
    VU0_SQC2_VF0_MEM(&f.p1, 0);
    cVec_copy3(&f.p0, self->pos);
    cVec_copy3(&f.p1, Getplayer()->pos);
    f.p0.y += 0.5f;
    f.p1.y += 0.5f;
    if (ChkLine(&f.p0, &f.p1, 0, 0, 1, 0x10, 0, 0, 0, 0, 0, 0, 1) == 1)
        return 0;

    self->hitFlash = 30.0f;
    cCollisionSolidManage_SetActive(&D_00462FC0, (cGameObj *)self, 0);
    return 1;
}
