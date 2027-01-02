/* include/godhand/pl00.h - pl00, the player object.
 *
 * pl00 derives from cGameObj. Past the base part it keeps the objects that
 * fight beside the player: three of them sit in a row of pointers at 0x698,
 * 0x6A0 and 0x6A8, and the player forwards the state changes that concern
 * them (suspend, for one) through their method table at 0x214.
 *
 * Only the fields the methods drawn so far touch are named. Offsets are
 * exact; a span nobody has named stays unkNNN padding.
 */
#ifndef GODHAND_PL00_H
#define GODHAND_PL00_H

#include "godhand/cGameObj.h"
#include "godhand/cDamageGive.h"

struct cActionButtonEnt;
struct cEm00;
struct cModelNode;

/* Entry 12 of the table at 0x214 (offset 0x60) is setSuspend. */
#define PL00_VT_SETSUSPEND  12

/* func_00108AB0's: the value unk15F0 takes, the one it takes while unk5D8 is 4, and how far child
 * part 0 is lowered, eased each frame (0x1093A4, 0x10962C). */
extern float D_003BD468;
extern float D_003BD46C;
extern float D_003BD470;
/* The two debug print formats of func_00108AB0, for unk15F8 and unk15FC. */
extern char D_0041B900[];
extern char D_0041B910[];

typedef struct pl00 {
    cGameObj base;
    cDamageGiveVol hit[5];              /* 0x5B0 attack volumes, set up by func_0010A438 */
    int unk5D8;                         /* 0x5D8 4: turn toward unk15FC instead of running on */
    float unk5DC;                       /* 0x5DC the catch sets it to 1.25 with speedRate */
    unsigned short comboSlot;           /* 0x5E0 slot of the combo being run */
    unsigned short comboSet;            /* 0x5E2 combo set */
    unsigned short comboTicks;          /* 0x5E4 cleared when a combo starts */
    unsigned short comboStage;          /* 0x5E6 cleared when a combo starts */
    int unk5E8;                         /* 0x5E8 set to 0x72 at setup (0x108944) */
    int unk5EC;                         /* 0x5EC set to 0x72 at setup (0x10893C) */
    char unk5F0[0x5F2 - 0x5F0];
    unsigned short unk5F2;              /* 0x5F2 style: func_001269E0 picks each motion's records by it */
    int unk5F4;                         /* 0x5F4 hits raise it; 0x82 knocks down (0x109F68) */
    int unk5F8;                         /* 0x5F8 frames; unk5F4 clears at 0 (0x108D1C) */
    int unk5FC;                         /* 0x5FC frames left; at 0, KillEffect kind 5 (0x108E18) */
    float power;                        /* 0x600 1.0 to 2.4 by level (00108ab0.c) */
    float unk604;                       /* 0x604 its sign picks the side the run step turns to */
    float unk608;                       /* 0x608 how far the run step turns (past pi/6); past pi/2 the rush punch takes its 0x254 motions */
    float unk60C;                       /* 0x60C at 10000 or more the run step sets unk1602 to 2 */
    float unk610;                       /* 0x610 the second stick's angle (0x108C98) */
    float unk614;                       /* 0x614 |unk610| (0x108CB8) */
    float unk618;                       /* 0x618 the second stick's squared length (0x108C54) */
    unsigned char unk61C;               /* 0x61C 1 the frame unk60C passes 100 (0x108BB0) */
    unsigned char unk61D;               /* 0x61D 1 the frame unk60C passes 10000 (0x108BF0) */
    unsigned char unk61E;               /* 0x61E 1 the frame unk618 passes 100 (0x108CD4) */
    unsigned char unk61F;               /* 0x61F while set, the hit countdown at 0x568 also sets unk15F4 bit 0x8000 */
    unsigned char unk620;               /* 0x620 1 while unk618 is past 100 (0x108D00) */
    /* 0x621..0x628: frame counts func_00108AB0 counts down to 0 (0x108D20..0x108DBC); a pad
     * button sets 0x621, 0x622, 0x625, 0x623 and 0x624 to 3 (0x108F24..0x108F88). */
    signed char unk621;                 /* 0x621 */
    signed char unk622;                 /* 0x622 */
    signed char unk623;                 /* 0x623 */
    signed char unk624;                 /* 0x624 */
    signed char unk625;                 /* 0x625 */
    signed char unk626;                 /* 0x626 */
    signed char unk627;                 /* 0x627 */
    signed char unk628;                 /* 0x628 */
    char unk629[0x630 - 0x629];
    cVec unk630;                        /* 0x630 func_0012A578 scales the player's offset from this point */
    cGameObj *held;                     /* 0x640 the object the player holds, 0 while none */
    int unk644;                         /* 0x644 cleared at setup (0x1088D4) */
    signed char unk648;                 /* 0x648 set to 0x14 while an object is held, 0x3C by
                                         * func_00123938 (0x123CA8); read signed (lb) */
    unsigned char unk649;               /* 0x649 */
    char unk64A[0x650 - 0x64A];
    cVec clothCarry;                    /* 0x650 how far something moved the player:
                                         * func_0017D798 adds one vector to pos
                                         * and stores it here (0x17D9A0), and
                                         * PenClothMove moves the player's cloth
                                         * by it (0x10437C) */
    cVec jumpPos;                       /* 0x660 where the jump-down starts, set by
                                         * SetActionJumpDown (0x2DCC6C) */
    float jumpAngle;                    /* 0x670 and the heading it faces (0x2DCC8C) */
    float clothPush;                    /* 0x674 how far PenClothMove pushes the
                                         * player's cloth away from pos in XZ each
                                         * step (0x1043DC); for a cloth with
                                         * pWindSin, times 0.8 plus the sine of
                                         * the joint's wind phase (0x104840) */
    struct cDamageTake *damage;         /* 0x678 the hit the player took this frame, 0 if none */
    int unk67C[4];                      /* 0x67C ids of the take's four spheres (0x108238 to
                                         * 0x108338); func_00108AB0 switches the first three
                                         * (0x1093C8) */
    cGameObj *jacket;                   /* 0x68C object 0x101, hung on part 0x11 (0x108068) */
    struct cEm00 *unk690;               /* 0x690 an enemy; func_00262AA8 compares it with the enemy it runs for */
    struct cEm00 *unk694;               /* 0x694 the enemy that has caught the player (cEmManage_SetPlCatched) */
    cGameObj *sub698;                   /* 0x698 */
    cGameObj *unk69C;                   /* 0x69C copied into sub698 */
    struct cOmThrow *sub6A0;            /* 0x6A0 the object the player carries to throw; while set,
                                         * func_0012A108 offers no bomb */
    cGameObj *carryTarget;              /* 0x6A4 what the player can pick up: func_0012B328's
                                         * result (0x124364) */
    cGameObj *sub6A8;                   /* 0x6A8 */
    char unk6AC[0x6B0 - 0x6AC];
    char shadowWork[2][0x750];          /* 0x6B0 cObjBase_KageInit's two shadow work areas
                                         * (0x108098) */
    struct cModelNode *meshGh;          /* 0x1550 mesh GH_00, 0 in costumes 1, 3, 5 and 7 */
    struct cModelNode *meshRh[4];       /* 0x1554 meshes RH_00 to RH_03 */
    struct cModelNode *meshLh[4];       /* 0x1564 meshes LH_00 to LH_03 */
    struct cModelNode *meshGha;         /* 0x1574 mesh GHA_00 */
    char unk1578[0x1588 - 0x1578];
    float unk1588;                      /* 0x1588 */
    char unk158C[0x4];
    cVec unk1590;                       /* 0x1590 where the player was on the walk step's last
                                         * frame (0x114BE8) */
    char unk15A0[0x15B0 - 0x15A0];
    /* func_001191A0, the struggle while caught, uses the next three: unk15B0 counts frames since
     * the last press, stepCount is the pace (0 to 4), and unk15B8 counts frames until the pace
     * drops one level (10 after a press, then 5 per drop). */
    int unk15B0;                        /* 0x15B0 pl00_stepCountedAttack: 1 once a unit is near, 2 once the hit is counted */
    int stepCount;                      /* 0x15B4 frames left of the current step's count */
    int unk15B8;                        /* 0x15B8 */
    int unk15BC;                        /* 0x15BC frames to the rush punch's shout, 0 while none */
    float stepScale;                    /* 0x15C0 scale on nullSpeed x and z while a knockdown motion runs */
    float unk15C4;                      /* 0x15C4 */
    char unk15C8[0x15D0 - 0x15C8];
    float unk15D0;                      /* 0x15D0 frames, func_00108AB0 counts it down (0x108DC0) */
    char unk15D4[0x15F0 - 0x15D4];
    float unk15F0;                      /* 0x15F0 the run step sets it from D_003BD484 */
    int unk15F4;                        /* 0x15F4 flag word */
    float unk15F8;                      /* 0x15F8 the camera's heading (0x109078) */
    float unk15FC;                      /* 0x15FC heading turned toward while unk5D8 is 4 */
    char unk1600;                       /* 0x1600 frames, counted down by func_00108AB0 */
    char unk1601;                       /* 0x1601 frames, counted down by func_00108AB0 */
    char unk1602;                       /* 0x1602 set to 2 by the run step (see unk60C) */
    char unk1603;                       /* 0x1603 */
    float unk1604;                      /* 0x1604 taken off unk1608 each frame (0x10959C) */
    float unk1608;                      /* 0x1608 added to pos.y each frame (0x1095A0) */
    int unk160C;                        /* 0x160C quarter of a hit's power some kinds hold back */
    float unk1610;                      /* 0x1610 scales the attack volumes' power (0x10A5D8) */
    unsigned char unk1614;              /* 0x1614 which of three counter motions runs next, 0 to 2 */
    signed char comboCount;             /* 0x1615 hits in the current combo */
    short comboTimer;                   /* 0x1616 frames left before the combo ends */
    short unk1618;                      /* 0x1618 */
    char unk161A[0x161C - 0x161A];
    int unk161C;                        /* 0x161C */
    int unk1620;                        /* 0x1620 sound handle, stopped with cSnd_SeStop */
    char unk1624[0x165C - 0x1624];
    struct cActionButtonEnt *prompt;    /* 0x165C the catch prompt, 0 once answered; index is the
                                         * command chosen (0x125F80) */
    int unk1660[2];                     /* 0x1660 [0] blend record 0, [1] blend record 1 */
    int moveA;                          /* 0x1668 the move being run (blend record 0) */
    int moveB;                          /* 0x166C blend record 1 */
    int unk1670[2];                     /* 0x1670 */
    int unk1678[2];                     /* 0x1678 */
    short unk1680[2];                   /* 0x1680 */
    char unk1684;                       /* 0x1684 cleared when a motion starts */
} pl00;

typedef char pl00_chk_sub698[((int)&((pl00 *)0)->sub698 == 0x698) ? 1 : -1];
typedef char pl00_chk_sub6A0[((int)&((pl00 *)0)->sub6A0 == 0x6A0) ? 1 : -1];
typedef char pl00_chk_sub6A8[((int)&((pl00 *)0)->sub6A8 == 0x6A8) ? 1 : -1];
typedef char pl00_chk_combo[((int)&((pl00 *)0)->comboCount == 0x1615) ? 1 : -1];
typedef char pl00_chk_timer[((int)&((pl00 *)0)->comboTimer == 0x1616) ? 1 : -1];
typedef char pl00_chk_comboSlot[((int)&((pl00 *)0)->comboSlot == 0x5E0) ? 1 : -1];
typedef char pl00_chk_5E8[((int)&((pl00 *)0)->unk5E8 == 0x5E8) ? 1 : -1];
typedef char pl00_chk_held[((int)&((pl00 *)0)->held == 0x640) ? 1 : -1];
typedef char pl00_chk_648[((int)&((pl00 *)0)->unk648 == 0x648) ? 1 : -1];
typedef char pl00_chk_clothCarry[((int)&((pl00 *)0)->clothCarry == 0x650) ? 1 : -1];
typedef char pl00_chk_jumpPos[((int)&((pl00 *)0)->jumpPos == 0x660) ? 1 : -1];
typedef char pl00_chk_jumpAngle[((int)&((pl00 *)0)->jumpAngle == 0x670) ? 1 : -1];
typedef char pl00_chk_clothPush[((int)&((pl00 *)0)->clothPush == 0x674) ? 1 : -1];
typedef char pl00_chk_67C[((int)&((pl00 *)0)->unk67C == 0x67C) ? 1 : -1];
typedef char pl00_chk_jacket[((int)&((pl00 *)0)->jacket == 0x68C) ? 1 : -1];
typedef char pl00_chk_1590[((int)&((pl00 *)0)->unk1590 == 0x1590) ? 1 : -1];
typedef char pl00_chk_15B0[((int)&((pl00 *)0)->unk15B0 == 0x15B0) ? 1 : -1];
typedef char pl00_chk_stepScale[((int)&((pl00 *)0)->stepScale == 0x15C0) ? 1 : -1];
typedef char pl00_chk_1620[((int)&((pl00 *)0)->unk1620 == 0x1620) ? 1 : -1];
typedef char pl00_chk_694[((int)&((pl00 *)0)->unk694 == 0x694) ? 1 : -1];
typedef char pl00_chk_carryTarget[((int)&((pl00 *)0)->carryTarget == 0x6A4) ? 1 : -1];
typedef char pl00_chk_shadowWork[((int)&((pl00 *)0)->shadowWork == 0x6B0) ? 1 : -1];
typedef char pl00_chk_meshGh[((int)&((pl00 *)0)->meshGh == 0x1550) ? 1 : -1];
typedef char pl00_chk_meshRh[((int)&((pl00 *)0)->meshRh == 0x1554) ? 1 : -1];
typedef char pl00_chk_meshLh[((int)&((pl00 *)0)->meshLh == 0x1564) ? 1 : -1];
typedef char pl00_chk_meshGha[((int)&((pl00 *)0)->meshGha == 0x1574) ? 1 : -1];
typedef char pl00_chk_15C4[((int)&((pl00 *)0)->unk15C4 == 0x15C4) ? 1 : -1];
typedef char pl00_chk_161C[((int)&((pl00 *)0)->unk161C == 0x161C) ? 1 : -1];
typedef char pl00_chk_prompt[((int)&((pl00 *)0)->prompt == 0x165C) ? 1 : -1];
typedef char pl00_chk_1684[((int)&((pl00 *)0)->unk1684 == 0x1684) ? 1 : -1];

/* Names in the player's pack: the model "MD", the texture "TM3", "T3L" or "T32" (tried in that
 * order), and the meshes "GH_00", "GHA_00", "RH_00" to "RH_03", "LH_00" to "LH_03", "cort",
 * "L_arm", "GHA_01", "ZglabR" and "ZglabL". */
extern char D_0041B808[];
extern char D_0041B810[];
extern char D_0041B818[];
extern char D_0041B820[];
extern char D_0041B828[];
extern char D_0041B830[];
extern char D_0041B838[];
extern char D_0041B840[];
extern char D_0041B848[];
extern char D_0041B850[];
extern char D_0041B858[];
extern char D_0041B860[];
extern char D_0041B868[];
extern char D_0041B870[];
extern char D_0041B878[];
extern char D_0041B880[];
extern char D_0041B888[];
extern char D_0041B890[];
extern char D_0041B898[];
/* 000000.c; returns 1 and does not read self. Passing no argument, func_00107F58 has 2 words
 * differing (of 726), at 0x107F60. */
int cPlBase_Initialize(pl00 *self);
/* Hang the jacket object obj on parent's part `part` (00100ed8.c). */
void pl01__SetParent(cGameObj *obj, cGameObj *parent, int part);
/* Make the paper object, 0x376, in sub6A8 unless there is one (0012c8d8.c). */
void pl00_setPaper(pl00 *self);
/* Set the player up: model, jacket, collision and damage volumes, meshes and starting state. */
int func_00107F58(pl00 *self);

/* Release the object the player holds (held, 0x640) when the hold count at
 * 0x648 has run out, or by the object's actorId (0x2FE): for ids 0x200..0x2FF
 * when cEmManage_ChkActiveEm says it is not active, its byte 0x617 is set, or
 * its hp (0x54A) is 0 or less and its vtable call at 0xE4 returns 0; for ids
 * 0x300..0x4FF when objFlags (0x250) has 0x80008000 set or func_001B79E0
 * returns 0. With flag set, also when the object is more than 6 away on the
 * ground plane, or more than 0.5 away and over 90 degrees off the player's
 * facing. s1 is the player; it stays char * as the definition in 00124c30.c
 * takes it until that is typed. */
void func_00124C30(char *s1, int flag);
/* Set blend record 0: moveA and the [0] words of 0x1660, 0x1670, 0x1678, 0x1680. */
void Obj0000_Set_Fields_1668_1660_1670_1678_1680_10A408(pl00 *self, int move, int a2, int a3, int a4, short a5);
/* Set blend record 1: moveB and the [1] words of 0x1660, 0x1670, 0x1678, 0x1680. */
void Obj0000_Set_Fields_166C_1664_1674_167C_Short_1682_10A420(pl00 *self, int move, int a2, int a3, int a4, short a5);
/* Start player motion `motion` for the current style (style 1, no blend, when `now` is set). */
void func_001269E0(pl00 *self, int motion, int now);
/* Start the next combo of the current set (wrapping to set 0, slot 0 past the
 * set's size) and advance the slot; returns the combo id. */
int ComboObj_startNext(pl00 *self);
/* Whether combo set `set` is used up: it is the current set and the slot has
 * reached the set's size. */
int func_0012C000(pl00 *self, unsigned int set);

/* 1 when bit 0x400000 of the flag word at 0x15F4 is set, else 0 (000000.c). */
int Obj0000_IsSet_Field_15F4_Bit_400000_10B698(pl00 *self);
/* 1 when bit 0x80 of the flag word at 0x15F4 is set, else 0 (000000.c). */
unsigned long Obj0000_Get_Byte_15F4_Bit7_12CEF0(pl00 *self);
/* Keep carry, what the player was just moved by (00107de0.c). */
void StoreVec3Field_12CDF0(pl00 *self, const cVec *carry);
/* 1 when bit 0x1000 of the flag word at 0x15F4 is set, else 0. */
int Obj0000_IsSet_Field_15F4_Bit_1000_12C530(pl00 *self);
/* Start the player's 600-frame timer at 0x5FC and effect 0x4E on him (0012c708.c). */
void func_0012C708(char *self);
/* 1 when bit 0x100000 of the flag word at 0x15F4 is set, else 0. */
int Obj0000_IsSet_Field_15F4_Bit_100000_12CA48(pl00 *self);
/* 1 when bit 0x1000000 of the flag word at 0x15F4 is set, else 0. */
int Obj0000_IsSet_Field_15F4_Bit_1000000_12CED8(pl00 *self);
/* Choose the player's (a0) next action from the pad and switch to it (00123938.c); 1 when it
 * switched or cEm00_startRoomHitAim took over, else 0. */
int func_00123938(void *a0, int a1);
/* Pick the enemy the player (obj) catches: kind selects the ranges and angles
 * tried in order; returns 1 and sets unk648 when one is found. obj stays
 * void *: callers hold the player as pl00 *, cGameObj * or cObjBase *. */
int pl00_catchTarget(void *obj, int kind);
/* Go through the objects the last hit of each of the player's (a0) five attack volumes struck.
 * With flag set, 1 at the first. Otherwise 0 at the first that is enemy number 0x2A2 or 0x2A5, 1 at
 * the first with actor id 0x200..0x2FF, 0x31F, 0x359, 0x35A, 0x35D, 0x3B3 or 0x440, else 0. */
int func_0010B2E8(void *a0, int flag);

struct cOmWeapon;

/* The player throws weapon from the weapon's first part toward the object it
 * holds, or straight ahead (0012afe8.c). */
void pl00_throwWeapon(pl00 *self, struct cOmWeapon *weapon);
/* The player throws the weapon in sub698 from its child part 10 at speed 0.7,
 * toward the held object or ahead along its matrix, and clears sub698. Actor
 * 0x3AF always goes ahead. No weapon or no part 10: returns (0012ac98.c). */
void pl00_throwHeldWeapon(pl00 *self);
/* Throw sub6A0 at the held object, or along the player's matrix when it holds
 * nothing, then clear sub6A0. Does nothing when sub6A0 is 0 (0012b618.c). */
void func_0012B618(pl00 *self);

/* Nonzero mode hands the player to the sub screen, 0 takes it back (0010b888.c). */
void pl00_SubscreenMode(pl00 *self, int mode);
/* Show motion on the player in the sub screen (0010b888.c). */
void pl00_SubscreenMotSet(pl00 *self, int motion);

#endif
