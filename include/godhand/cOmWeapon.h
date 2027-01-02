/* include/godhand/cOmWeapon.h - a weapon lying on the map or carried by a fighter.
 *
 * cOmWeapon extends cOmBase: the first 0x5E0 bytes are the cOmBase record, and
 * the weapon adds its own state from 0x600. A weapon can be held (parent set),
 * thrown, falling or broken. Its child list entry 0 is the collision body, a
 * second cOmBase that the weapon repositions every time it changes hands.
 *
 * Field offsets are exact: every body that uses this header builds
 * byte-identical to retail. A field nobody has named yet is unkNNN padding.
 */
#ifndef GODHAND_COMWEAPON_H
#define GODHAND_COMWEAPON_H

#include "godhand/cOmBase.h"

#define COMWEAPON_PIECE_NUM 7

/* One piece of debris. rot is the spin per frame, vel the launch velocity. */
typedef struct cOmWeaponPiece {
    float rot[3];                       /* 0x00 */
    float unk0C;
    float vel[3];                       /* 0x10 */
    float unk1C;
} cOmWeaponPiece;

/* Ids of thrown weapons with a stronger hit than the rest (cOmWeapon_moveSpinThrow,
 * func_001CD1A0). */
#define SPIN_KIND_A             0x3B9
#define SPIN_KIND_B             0x3BA

/* The two enemy kinds that hold a weapon their own way, and the holder's part numbers for the
 * right and the left hand (cOmBase_attachWeaponGrip, cOmBase_attachWeaponGripB). */
#define EM_KIND_LEFTY_A    0x225
#define EM_KIND_LEFTY_B    0x24D
#define GRIP_RIGHT         0xA
#define GRIP_LEFT          0x10

typedef struct cOmWeapon {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x20];
    struct cGameObj *parent;                /* 0x600 the fighter holding it, 0 when free */
    int parentIdx;                          /* 0x604 index of the held slot on the parent */
    char unk608[0x8];
    cVec heldPos;                           /* 0x610 */
    cVec heldRot;                           /* 0x620 */
    float fallSpeed;                        /* 0x630 */
    char unk634[0xC];
    cVec vel;                               /* 0x640 launch velocity */
    struct cDamageGive *give;               /* 0x650 the thrown weapon's hit volume */
    int giveNode;                           /* 0x654 its collision node id */
    struct cDamageGive *give2;              /* 0x658 a second hit volume (0x1CD6C4) */
    char unk65C[0x4];
    float life;                             /* 0x660 frames left before a dropped weapon breaks */
    unsigned char unk664;                   /* 0x664 */
    unsigned char unk665;                   /* 0x665 */
    char unk666[0x2];
    int timer;                              /* 0x668 frame countdown, see cOmWeapon_SetDamage */
    float unk66C;                           /* 0x66C */
    struct cGameObj *thrower;               /* 0x670 the fighter that threw it (setThrow's cGameObj argument) */
    /* vertical speed while dropping; func_001C9AF0, func_001CA5C8, func_001CBA28 and
     * cOmWeapon_moveCircleTarget (0x1CCB78, 0x1CCDA4) use it as a frame countdown */
    float fallVel;                          /* 0x674 */
    /* cOmWeapon_moveCircleTarget adds it to pos.y (0x1CCAD0), then to spin (0x1CCCD4);
     * func_001CA5C8 uses it as a sound countdown: 1.0 at the start (0x1CA688), lowered each frame,
     * back to 4.0 when it runs out (0x1CAF74) */
    float speed;                            /* 0x678 */
    float unk67C;                           /* 0x67C radians: func_001CD9C0's turn rate (0x1CDB8C);
                                             * func_001CE068 steps it as an angle (0x1CE298) */
    /* the XZ distance from the thrower (0x1CA8EC); func_001CA5C8 keeps the weapon that far out
     * toward the player (0x1CAA24) */
    float throwerDist;                      /* 0x680 */
    char unk684[0x4];
    unsigned char waterHit;                 /* 0x688 set once LineObj_checkWaterHit finds water */
    char unk689[0x7];
    struct cGameObj *target;                /* 0x690 object the weapon was thrown at */
    float spin;                             /* 0x694 angle about the target, radians (0x1CCC74) */
    char unk698[0x8];
    /* the offset from the target that cOmWeapon_moveCircleTarget turns by spin (0x1CCC9C);
     * func_001CFD60 sets x, y and z to 0, 2..4 and 7..9, and with a target, step 2 of
     * cOmWeapon_moveCircleTarget replaces them with 0, the height and the XZ distance (0x1CCC2C,
     * 0x1CCC0C, 0x1CCC38) before the first turn */
    cVec orbit;                             /* 0x6A0 */
    cOmWeaponPiece piece[COMWEAPON_PIECE_NUM];/* 0x6B0 debris pieces spawned when it breaks */
} cOmWeapon;

/* cOmWeapon::setParent: attach the weapon to body part idx of par with the hold offsets heldPos and heldRot, and start the held state. */
void cOmWeapon_setParent(cOmWeapon *self, struct cGameObj *par, unsigned int idx, const cVec *heldPos, const cVec *heldRot);
/* Set the four state bytes to mode 0, phase 6 (7, 8 or 9), step 0, stepArg 0. */
void Obj1D00_ClearState_6(cOmBase *self);
void Obj1D00_ClearState_7(cOmBase *self);
void Obj1D00_ClearState_8(cOmBase *self);
void Obj1D00_ClearState_9(cOmBase *self);
/* setThrow's siblings: let go of the holder, launch with velocity vel, keep thrower and enter a throw state.
 * func_001CFB28 also zeroes the body's anchor (state 4); func_001D0140 enters 0x11, func_001D0240 0x12. */
void func_001CFB28(cOmWeapon *self, const cVec *vel, struct cGameObj *thrower);
void func_001D0140(cOmWeapon *self, const cVec *vel, struct cGameObj *thrower);
void func_001D0240(cOmWeapon *self, const cVec *vel, struct cGameObj *thrower);
/* Break the weapon into its debris pieces. */
void cOmWeapon_SetBreak(cOmWeapon *self);
/* Let the weapon drop (001cf340.c). */
void cOmWeapon_setFall(cOmWeapon *self);
/* Throw the weapon with velocity v for thrower: let go of the holder, aim the collision
 * body and enter state 3 (001c6968.c). */
void cOmWeapon_setThrow(cOmWeapon *self, const cVec *v, struct cGameObj *thrower);
/* Throw the weapon with velocity v, as the player throws it: like setThrow, with a random
 * spin on the collision body and state 5 (retail setThrowPL__9cOmWeaponRC4cVec). */
void cOmWeapon_setThrowPL(cOmWeapon *self, const cVec *v);

typedef char cOmWeapon_size_check[(sizeof(cOmWeapon) == 0x790) ? 1 : -1];
typedef char cOmWeapon_chk_speed[(int)&((cOmWeapon *)0)->speed == 0x678 ? 1 : -1];
typedef char cOmWeapon_chk_throwerDist[(int)&((cOmWeapon *)0)->throwerDist == 0x680 ? 1 : -1];
typedef char cOmWeapon_chk_waterHit[(int)&((cOmWeapon *)0)->waterHit == 0x688 ? 1 : -1];
typedef char cOmWeapon_chk_orbit[(int)&((cOmWeapon *)0)->orbit == 0x6A0 ? 1 : -1];
typedef char cOmWeapon_chk_piece[(int)&((cOmWeapon *)0)->piece == 0x6B0 ? 1 : -1];

/* Once per weapon: cast a line from posA to pos and, on a water surface,
 * splash and play the splash sound. */
void LineObj_checkWaterHit(cOmWeapon *self);
/* Set unk66C to 450.0 (0x1D0AD0). */
void func_001D0AD0(cOmWeapon *self);
/* Nonzero when the weapon can be picked up (001d00.c). */
int cOmWeapon_ckGetEnable(cOmWeapon *self);

/* How a holder holds a weapon. */
typedef struct GripBuf {
    cVec ofs;                           /* 0x00 grip offset */
    cVec rot;                           /* 0x10 grip rotation */
} GripBuf;

/* Let go of the weapon and send it toward the player (001cfe88.c). */
void func_001CFE88(cOmWeapon *self, int alt);

void Obj1D00_SetState6_Variant6_a1(cOmBase *self, int arg);
void Obj1D00_SetState_6_2_a1(cOmBase *self, int arg);
void Obj1D00_SetState_6_4_a1(cOmBase *self, int arg);
void Obj1D00_SetState_6_8_a1(cOmBase *self, int arg);
void Obj1D00_SetState_6_C_a1(cOmBase *self, int arg);
void Obj1D00_SetState_6_E_a1(cOmBase *self, int arg);
void Obj1D00_SetState_7_1A_a1(cOmBase *self, int arg);
void Obj1D00_SetState_6_A(cOmBase *self);
void Obj1D00_SetState_7_16(cOmBase *self);
int Obj1D00_GetField_665(cOmWeapon *self);
/* A dropped weapon, state 0x13: spin, sink and fade out. Row 19 of D_003BDE98 (word 0x3BDF34).
 * Steps 0 and 1 only. */
void cOmWeapon_moveSinkFade(cOmWeapon *self);
/* Circle the thrown weapon round its target, state 0xC: row 12 of D_003BDE98 (word 0x3BDEFC). */
void cOmWeapon_moveCircleTarget(cOmWeapon *self);
/* Released weapon, state 0x14: row 20 of D_003BDE98 (word 0x3BDF3C). Step 0 aims
 * at a nearby enemy; step 1 flies; any other step returns. */
void cOmWeapon_arcNearEnemy(cOmWeapon *self);
/* Throw a weapon at target with a random arc and spin and enter state 0xC. */
void func_001CFD60(cOmWeapon *self, struct cGameObj *target);
/* Hand weapon a1 to parent a0 with the hold offsets of type a2 (two loaders with the same table). */
void SetOrientByType_26AF20(void *a0, int a1, unsigned int a2);
/* Attach weapon to parent a0 with the part and hold offsets type a2 picks; nothing when weapon is 0. */
void cOmWeapon_loadEffectParamsByType(void *a0, cOmWeapon *weapon, unsigned int a2);
/* Hand weapon to self's right or left hand with self's kind's grip. */
void cOmBase_attachWeaponGrip(cOmBase *self, void *weapon, int left);

/* Set the four state bytes: mode 0, phase 0xA, step 0, stepArg 0. */
void cOmWeapon_setWing(cOmBase *self);
/* Put weapon in the object's left or right hand. */
void cOmBase_attachWeaponGripB(cOmBase *self, void *weapon, int left);

#endif
