/* include/godhand/cEma5.h - cEma5, an enemy class built on cEmBase.
 *
 * Retail's type info names the class "5cEma5" (0x448F10). Its type-info
 * function func_0028B0A0 registers cEmBase's (func_0028FDD0, "7cEmBase")
 * as the base, and its constructor EnemyBase_constructAimQuad (0x289728)
 * runs cEmBase's (func_0028EB00), then stores the method table D_00448E20
 * at 0x214 (0x289748) and the kind name D_00448DB0 "cEma5" at 0x4AC
 * (0x289778). Its functions are 0x289728..0x28B0EF; func_002897F0 is the
 * init slot of the table (0x448EBC). The allocator at 0x3138B4 asks for
 * 0x1600 bytes.
 *
 * damageTake, hitSphere, shadow, setData and escPos sit where cEma2's do.
 * After them the layouts part: the flag word is at 0x15A0, where cEma2
 * keeps its goal, the mesh pointers are at 0x15B4, and aim, pitchRate and
 * the byte after them are 0x10 lower than in cEma2. func_0028AE18 does on
 * aim and pitchRate what func_002890A0 does on cEma2's: both are 0x284
 * bytes, the same code apart from the two offsets and the rodata copy of
 * one float constant (D_003C0488 here, D_003C0460 there).
 *
 * Field names are ours, taken from the functions that read and write them.
 * Offsets are exact. A field we can't name yet keeps its offset as its name
 * (unkNNN).
 */
#ifndef GODHAND_CEMA5_H
#define GODHAND_CEMA5_H

#include "godhand/cGameObj.h"
#include "godhand/cEmManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/emPhaseTable.h"

#define EMA5_MESH_NUM  8                /* meshes it shows and hides */

typedef struct cEma5 {
    cGameObj base;                      /* 0x0000 */
    char unk5B0[0x616 - 0x5B0];
    unsigned char unk616;               /* 0x616 set to 1 by func_002897F0 */
    char unk617[0x618 - 0x617];
    float playerDist;                   /* 0x618 squared distance to the player, ground plane */
    char unk61C[0x670 - 0x61C];
    cDamageTake *damageTake;            /* 0x670 from cDamageManage_CreateDamageTake */
    int hitSphere[4];                   /* 0x674 damage spheres on four joints */
    char unk684[0x690 - 0x684];
    char shadow[0x10];                  /* 0x690 shadow record handed to KageInit, size not known */
    char unk6A0[0x1530 - 0x6A0];
    SET_EM_DATA setData;                /* 0x1530 the room record it was entered with */
    char unk1564[0x1590 - 0x1564];
    cVec escPos;                        /* 0x1590 (x, y, z only) func_002897F0 copies the position here, as cEma2's init does */
    unsigned int flags;                 /* 0x15A0 bit 0x40 set by func_002897F0 and func_0028A2E8; no cEma5 function tests it */
    float unk15A4;                      /* 0x15A4 0.02 from func_002897F0, read by func_00289E38 */
    float unk15A8;                      /* 0x15A8 zeroed by func_002897F0, read and written by func_00289E38 */
    float unk15AC;                      /* 0x15AC a random 90 to 180 from func_002897F0, read and written by func_00289E38 */
    int unk15B0;                        /* 0x15B0 handle the destructor and UpdateStateTableWithPendingEntry release with SetField_630_1C2370 */
    cModelNode *mesh[EMA5_MESH_NUM];    /* 0x15B4 mesh nodes it hides and shows */
    char unk15D4[0x15E0 - 0x15D4];
    cVec aim;                           /* 0x15E0 where the head turns to */
    float pitchRate;                    /* 0x15F0 head pitch rate */
    unsigned char unk15F4;              /* 0x15F4 1 from func_002897F0, read by func_00289E38 */
    char unk15F5[0x1600 - 0x15F5];
} cEma5;

#define EMA5_OFFSET(field) ((int)&((cEma5 *)0)->field)
typedef char cEma5_chk_616[EMA5_OFFSET(unk616) == 0x616 ? 1 : -1];
typedef char cEma5_chk_dist[EMA5_OFFSET(playerDist) == 0x618 ? 1 : -1];
typedef char cEma5_chk_dmg[EMA5_OFFSET(damageTake) == 0x670 ? 1 : -1];
typedef char cEma5_chk_sphere[EMA5_OFFSET(hitSphere) == 0x674 ? 1 : -1];
typedef char cEma5_chk_shadow[EMA5_OFFSET(shadow) == 0x690 ? 1 : -1];
typedef char cEma5_chk_set[EMA5_OFFSET(setData) == 0x1530 ? 1 : -1];
typedef char cEma5_chk_esc[EMA5_OFFSET(escPos) == 0x1590 ? 1 : -1];
typedef char cEma5_chk_flags[EMA5_OFFSET(flags) == 0x15A0 ? 1 : -1];
typedef char cEma5_chk_15a4[EMA5_OFFSET(unk15A4) == 0x15A4 ? 1 : -1];
typedef char cEma5_chk_15a8[EMA5_OFFSET(unk15A8) == 0x15A8 ? 1 : -1];
typedef char cEma5_chk_15ac[EMA5_OFFSET(unk15AC) == 0x15AC ? 1 : -1];
typedef char cEma5_chk_15b0[EMA5_OFFSET(unk15B0) == 0x15B0 ? 1 : -1];
typedef char cEma5_chk_mesh[EMA5_OFFSET(mesh) == 0x15B4 ? 1 : -1];
typedef char cEma5_chk_aim[EMA5_OFFSET(aim) == 0x15E0 ? 1 : -1];
typedef char cEma5_chk_pitch[EMA5_OFFSET(pitchRate) == 0x15F0 ? 1 : -1];
typedef char cEma5_chk_15f4[EMA5_OFFSET(unk15F4) == 0x15F4 ? 1 : -1];
typedef char cEma5_chk_size[sizeof(cEma5) == 0x1600 ? 1 : -1];

/* The hit reaction func_00289E38 runs each frame (0028a2e8.c), and the step it runs after building
 * the parts and IK, which turns the head toward aim (0028ae18.c). */
void func_0028A2E8(cEma5 *self);
void func_0028AE18(cEma5 *self);

/* {0.015, 0}: [0] is how far in front of the head func_0028AE18 puts aim. An array because retail
 * loads it after two stores to a local vector (0x28B04C). */
extern float D_003C0488[2];
extern EmPhaseTable D_003C0468;         /* the per-mode handlers */

#endif /* GODHAND_CEMA5_H */
