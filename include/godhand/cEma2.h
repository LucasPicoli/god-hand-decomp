/* include/godhand/cEma2.h - cEma2, an enemy class built on cEmBase.
 *
 * Retail's type info names the class "5cEma2" (0x448D90). Its type-info
 * function func_002896D8 registers cEmBase's (func_0028FDD0, "7cEmBase")
 * as the base, and its constructor EnemyBase_constructAimQuad5 (0x284A28)
 * runs cEmBase's (func_0028EB00), then stores the method table D_00448CA0
 * at 0x214 (0x284A48) and the kind name D_00448A00 "cEma2" at 0x4AC
 * (0x284A7C). Its functions are 0x284A28..0x289727; func_00284AF8 is the
 * init slot of the table (0x448D3C). The allocator at 0x313844 asks for
 * 0x1610 bytes. cEma5 (cEma5.h) and cEma6 (cEma6.h) are other classes on
 * cEmBase, with their own fields after cGameObj's.
 *
 * cEma2 keeps a copy of the SET_EM_DATA record it was created from, an
 * escape position, a goal, a flag word, eight mesh pointers it hides and
 * shows, and a held object. Its methods read the base class fields (hp,
 * state bytes, motion flags) and the player.
 *
 * Method names are the game's own, from the script binding table in the
 * retail ELF. Field names are ours, taken from the methods that read and
 * write them. Offsets are exact. Of cEmBase's words only timer and timer2
 * are named here, with cEm00.h's names for them. A field we can't name yet
 * keeps its offset as its name (unkNNN).
 */
#ifndef GODHAND_CEMA2_H
#define GODHAND_CEMA2_H

#include "godhand/cGameObj.h"
#include "godhand/cEmManage.h"
#include "godhand/cDamageUnit.h"
#include "godhand/emPhaseTable.h"

#define EMA2_MESH_NUM  8                /* meshes it shows and hides */

/* Bits of cEma2.flags. */
#define EMA2_F_SELF_HIT  0x02           /* the last hit came from this enemy itself */
#define EMA2_F_ESCAPE    0x08           /* set by func_00289028, which cEmWrap::StartEscape calls (0x2961B8) */
#define EMA2_F_GOTO      0x80           /* gotoSwitch: it is heading for the goal */
#define EMA2_F_KISS      0x100          /* ckKiss reads this bit */
/* Bit 0x40 has no name yet. func_00284AF8 sets it for appearance 14 and for
 * setData.flags bit 0x10000000 (0x285168, 0x285644), func_00285C58 sets it
 * at 0x285D48, and cEma2_stepPatrolAttackDrop and cEma2_updateKnockDrift
 * skip their tests of the player distance at 0x618 while it is set
 * (0x285F9C, 0x286140, 0x286898). */

typedef struct cEma2 {
    cGameObj base;                      /* 0x0000 */
    char unk5B0[0x5C0 - 0x5B0];
    cVec home;                          /* 0x5C0 the point it turns to at the goal
                                         * (func_002873B8) */
    char unk5D0[0x600 - 0x5D0];
    float timer;                        /* 0x600 countdown: 30.0 from func_00284AF8 in appearance 9, counted down by func_00287E50 */
    float timer2;                       /* 0x604 second countdown, set and counted down with timer */
    char unk608[0x618 - 0x608];
    float playerDist;                   /* 0x618 squared distance to the player, ground plane */
    char unk61C[0x623 - 0x61C];
    unsigned char unk623;               /* 0x623 nonzero keeps CMODEL_F_SHOWN set */
    char unk624[0x670 - 0x624];
    cDamageTake *damageTake;            /* 0x670 from cDamageManage_CreateDamageTake */
    int hitSphere[4];                   /* 0x674 damage spheres on four joints */
    char unk684[0x690 - 0x684];
    char shadow[0x10];                  /* 0x690 shadow record handed to KageInit, size not known */
    char unk6A0[0x1530 - 0x6A0];
    SET_EM_DATA setData;                /* 0x1530 the room record it was entered with */
    char unk1564[0x1570 - 0x1564];
    cVec unk1570;                       /* 0x1570 the point func_002A7CA0 gives it to walk to */
    char unk1580[0x1590 - 0x1580];
    cVec escPos;                        /* 0x1590 (x, y, z only) where it runs to */
    cVec goal;                          /* 0x15A0 where gotoSwitch sends it */
    unsigned int flags;                 /* 0x15B0 EMA2_F_* */
    float unk15B4;                      /* 0x15B4 0.02 from func_00284AF8, read by func_002856C0 */
    float unk15B8;                      /* 0x15B8 zeroed by func_00284AF8, read and written by func_002856C0 */
    float unk15BC;                      /* 0x15BC a random 90 to 180 from func_00284AF8 */
    float unk15C0;                      /* 0x15C0 150.0 from func_00284AF8, read by func_00285C58 */
    int unk15C4;                        /* 0x15C4 the item it dropped, 0 while none; the destructor
                                         * and func_00288930 release it with SetField_630_1C2370 */
    char unk15C8[0x15CC - 0x15C8];
    cModelNode *mesh[EMA2_MESH_NUM];    /* 0x15CC mesh nodes it hides and shows */
    cGameObj *weapon;                   /* 0x15EC object 0x3B1 held in appearance 9; ChildOwner_releaseChild lets it go */
    cVec aim;                           /* 0x15F0 where the head turns to */
    float pitchRate;                    /* 0x1600 head pitch rate, damped every frame */
    unsigned char unk1604;              /* 0x1604 1 from func_00284AF8; read by func_002856C0, written by func_002873B8 */
    char unk1605[0x1610 - 0x1605];
} cEma2;

#define EMA2_OFFSET(field) ((int)&((cEma2 *)0)->field)
typedef char cEma2_chk_timer[EMA2_OFFSET(timer) == 0x600 ? 1 : -1];
typedef char cEma2_chk_timer2[EMA2_OFFSET(timer2) == 0x604 ? 1 : -1];
typedef char cEma2_chk_dist[EMA2_OFFSET(playerDist) == 0x618 ? 1 : -1];
typedef char cEma2_chk_623[EMA2_OFFSET(unk623) == 0x623 ? 1 : -1];
typedef char cEma2_chk_dmg[EMA2_OFFSET(damageTake) == 0x670 ? 1 : -1];
typedef char cEma2_chk_sphere[EMA2_OFFSET(hitSphere) == 0x674 ? 1 : -1];
typedef char cEma2_chk_shadow[EMA2_OFFSET(shadow) == 0x690 ? 1 : -1];
typedef char cEma2_chk_set[EMA2_OFFSET(setData) == 0x1530 ? 1 : -1];
typedef char cEma2_chk_esc[EMA2_OFFSET(escPos) == 0x1590 ? 1 : -1];
typedef char cEma2_chk_goal[EMA2_OFFSET(goal) == 0x15A0 ? 1 : -1];
typedef char cEma2_chk_flags[EMA2_OFFSET(flags) == 0x15B0 ? 1 : -1];
typedef char cEma2_chk_15b4[EMA2_OFFSET(unk15B4) == 0x15B4 ? 1 : -1];
typedef char cEma2_chk_15b8[EMA2_OFFSET(unk15B8) == 0x15B8 ? 1 : -1];
typedef char cEma2_chk_15bc[EMA2_OFFSET(unk15BC) == 0x15BC ? 1 : -1];
typedef char cEma2_chk_15c0[EMA2_OFFSET(unk15C0) == 0x15C0 ? 1 : -1];
typedef char cEma2_chk_15c4[EMA2_OFFSET(unk15C4) == 0x15C4 ? 1 : -1];
typedef char cEma2_chk_mesh[EMA2_OFFSET(mesh) == 0x15CC ? 1 : -1];
typedef char cEma2_chk_weapon[EMA2_OFFSET(weapon) == 0x15EC ? 1 : -1];
typedef char cEma2_chk_aim[EMA2_OFFSET(aim) == 0x15F0 ? 1 : -1];
typedef char cEma2_chk_pitch[EMA2_OFFSET(pitchRate) == 0x1600 ? 1 : -1];
typedef char cEma2_chk_1604[EMA2_OFFSET(unk1604) == 0x1604 ? 1 : -1];
typedef char cEma2_chk_size[sizeof(cEma2) == 0x1610 ? 1 : -1];

/* Loads the model and texture its actor id and enemy number pick from the
 * data pack, swapping textures for enemy 0x2A7 when bit 0 of setData.seNo is
 * set; the model setup's result, or 0 when the texture is missing. */
int func_00288DA8(cEma2 *self);
/* The hit reaction func_002856C0 runs each frame. */
void func_00285C58(cEma2 *self);
/* func_002856C0 runs it after building the parts and IK: turns the head toward aim (002890a0.c). */
void func_002890A0(cEma2 *self);
/* 00289328.c */
int cEma2_ckLineToPlayer(cEma2 *self);
/* Nonzero when the enemy may catch the player now (002894b8.c). */
int cEma2_startHitCooldown(cEma2 *self);

/* One of retail's three "cEma2" strings: the constructor stores D_00448A00,
 * cEmManage compares kindName with this one (0x292D60, 0x292E10), and
 * cEmWrap_StartEscape and cEmWrap_SetEscPos with D_0044A878 (0x2961A4,
 * 0x2961F8). */
extern char D_0044A7A8[];

/* {0.015, 0}: [0] is how far in front of the head func_002890A0 puts aim. An array because retail
 * loads it after two stores to a local vector (0x2892D4). */
extern float D_003C0460[2];
extern EmPhaseTable D_003C03E0;         /* the per-mode handlers, three entries */

#endif /* GODHAND_CEMA2_H */
