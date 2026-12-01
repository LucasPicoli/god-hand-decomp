/* sn-2.95.3-136 matched TU. */
#include "godhand/cEm00.h"
#include "godhand/cEmManage.h"
#include "godhand/gameWork.h"
#include "godhand/vu0.h"
#include "godhand/capVu0.h"
#include "godhand/cCamera.h"
#include "godhand/mtx.h"
#include "godhand/rand.h"
#include "godhand/sceVu0.h"

#define SPAWN_EM_NO      0x278
#define SPAWN_BLOCK_EM   0x20F          /* no copy while an enemy with this number is listed */
#define SPAWN_FLAGS      0x4000000
#define SPAWN_APP        0xD
#define ROOM_RAND        0x40           /* room where the copy appears at a random offset */
#define ROOM_FIXED       0x303          /* room where it appears at a fixed point */

/* Stack frame in retail's order: rot matrix, spawn base, direction, return slot, temp, entry data. */
typedef struct SpawnFrame {
    float mtx[16];
    cVec pos;
    cVec dir;
    cVec work;
    cVec diff;
    SET_EM_DATA data;
} SpawnFrame;

/* SET_EM_DATA's constructor: pos zero, no entry number. */
static __inline__ void SET_EM_DATA_init(SET_EM_DATA *d)
{
    VU0_SQC2_VF0_MEM(&d->pos, 0);
    d->entryNo = EM_ENTRY_NONE;
}

/* Enemy 0x278: returns immediately for any other emNo; otherwise sets unk1728 to 1800 and returns
 * if an enemy 0x20F is already listed, else enters another of its actor 5 above a base point (10
 * ahead and 5 up in its own frame, or a random or fixed point in rooms 0x40 and 0x303), facing
 * from that point toward self. */
__attribute__((section(".text.func_00260438")))
void func_00260438(cEm00 *self)
{
    SpawnFrame f;
    float ang;

    /* XOR form for retail's xori + bnez; a plain != is 3 words off. */
    if ((self->emNo ^ SPAWN_EM_NO) != 0) {
        return;
    }
    self->unk1728 = 1800.0f;
    if (func_002919C0(&D_005864F0, self->actorId, SPAWN_BLOCK_EM) != 0) {
        return;
    }
    VU0_SQC2_VF0_MEM(&f.pos, 0);
    /* Switch with default first for retail's beq chain; an if/else chain is 132 words, 50 off. */
    switch (D_007474A0.room) {
    default:
        MtxInitRotY(f.mtx, self->rot.y);
        f.pos.x = 0.0f;
        f.pos.y = 5.0f;
        f.pos.z = 10.0f;
        cVec_applyMatrix(&f.pos, f.mtx);
        VU0_VADD_XYZ_IP(&f.pos, 0, self->pos);
        break;
    case ROOM_RAND:
        f.pos.x = fRand1_1() * 5.0f;
        f.pos.y = 6.0f;
        f.pos.z = fRand1_1() * 5.0f;
        break;
    case ROOM_FIXED:
        f.pos.x = 90.0f;
        f.pos.y = 10.0f;
        f.pos.z = -21.0f;
        break;
    }
    VU0_SQC2_VF0_MEM(&f.dir, 0);
    /* a, t and b bound so lw(self->pos) comes before addiu(&f.diff) and addiu(&f.pos); the vsub
     * written on the fields by name is 9 words off. */
    {
        cVec *a = self->pos;
        cVec *t = &f.diff;
        cVec *b = &f.pos;

        VU0_SQC2_VF0_MEM(t, 0);
        VU0_LQC2(4, a, 0);
        VU0_LQC2(5, b, 0);
        VU0_VSUB_XYZ(4, 4, 5);
        VU0_SQC2_MEM(4, t, 0);
        VU0_LQC2(4, t, 0);
        VU0_SQC2_MEM(4, &f.work, 0);
    }
    f.dir.x = f.work.x;
    f.dir.y = f.work.y;
    f.dir.z = f.work.z;
    /* ang before SET_EM_DATA_init (after it: 21 words off) and pos stored x, z, y (x, y, z: 5 off),
     * as retail schedules them. */
    ang = capVu0Atan2(f.dir.x, f.dir.z);
    SET_EM_DATA_init(&f.data);
    f.data.objId = self->actorId;
    f.data.pos.x = f.pos.x;
    f.data.pos.z = f.pos.z;
    f.data.pos.y = f.pos.y + 5.0f;
    /* rot is stored twice, as retail does; one store of Adjust_theta(ang) is 16 words off */
    f.data.rot = ang;
    f.data.rot = Adjust_theta(f.data.rot);
    f.data.flags = SPAWN_FLAGS;
    f.data.appPattern = SPAWN_APP;
    f.data.seBank = SPAWN_BLOCK_EM;     /* 0x28 holds an emNo; renaming seBank is its own change */
    f.data.seNo = 0;
    /* Retail writes entryNo = EM_ENTRY_NONE again after SET_EM_DATA_init (0x2605C4, 0x260620);
     * one store is 36 words off. */
    f.data.entryNo = EM_ENTRY_NONE;
    cEmManage_EntryEm(&D_005864F0, &f.data, 0, self);
}
