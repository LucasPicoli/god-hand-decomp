/* include/godhand/cEm00.h - the enemy object record.
 *
 * cEm00 is one enemy class. Retail's type info gives it the base cEmBase,
 * whose base is cGameObj, and cEm63, cEm66 and the other enemies derive from
 * cEmBase as well. So they share the start of this record, but they are not
 * cEm00s (a cEm63 is only 0x15E0 bytes). The record is 0x1980 bytes:
 * AllocZeroedAndInit_3130E0 allocates and zeroes that much (0x313104) before
 * the constructor func_00201FA0 runs. Most of an enemy's behaviour is a
 * phase machine: an AI function reads the speed rate, calls the motion code
 * and switches on the step byte (0x2F6), moving to the next step when a
 * motion ends.
 *
 * The record starts with cGameObj's fields (CGAMEOBJ_FIELDS, 0x000..0x5AC);
 * no cEmBase field before 0x5AC is known. The method table at 0x214 is
 * cGameObj's vtable; its entries are g++ 2.x delta and pfn pairs, CEM00_VT
 * types it and CEM00_VCALL makes the call.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field nobody has named yet stays as unkNNN padding.
 */
#ifndef GODHAND_CEM00_H
#define GODHAND_CEM00_H

#include "godhand/cOmBase.h"
#include "godhand/cGameObj.h"
#include "godhand/cEmManage.h"

struct cOmWeapon;
struct cDamageTake;
struct cDamageGive;

/* One of the enemy's five attack volumes: the give record and its collision
 * index, -1 when none. */
typedef struct cEm00Give {
    struct cDamageGive *give;
    int colIdx;
} cEm00Give;

/* One of the enemy's two attack parameter sets. func_00260B30 reads atk[1] when bit 0x2
 * of seqFlags is set and atk[0] when only bit 0x1 is (0x260B78 to 0x260BA8). */
typedef struct cEm00Atk {
    int kind;                       /* 0x00 picks the hit volumes' setup (table D_00443FF0) */
    int power;                      /* 0x04 stored in the give's power once scaled (0x260E04) */
    int dmgKind;                    /* 0x08 stored in the give's attack kind (0x260DFC) */
    int unk0C;                      /* 0x0C stored in the give's unk40 (0x260D08) */
    short unk10;                    /* 0x10 stored in the give's unk44 (0x260D04) */
} cEm00Atk;

#define EM_NO_WEAPON_HOLDER  0x211    /* emNo of the enemy that holds heldWeapon[] */
#define EM_NO_TWIN_A         0x220
#define EM_NO_TWIN_B         0x221
#define EM_NO_TWIN_C         0x222
#define EM_NO_SCREEN_GHOST   0x26A
#define EM_WEAPON_NUM        8

/* The address of a record in the resource blob. The blob starts with a
 * table of offsets from its own start; res is the blob's address as an int
 * and off the table slot. */
#define EM_RES_REC(res, off) (EM_RES_SLOT(res, off) + (res))
/* Table slot off itself: the record's offset from the blob's start. */
#define EM_RES_SLOT(res, off) (*(int *)((res) + (off)))
/* The blob's address as an int: the data pack at 0x304. */
#define EM_RES(obj) ((int)(obj)->pack)

/* The hand child, grip offset and grip rotation enemy self holds a weapon of
 * CreateObj kind with, into hand, pos and rot (cVec, zeroed first). Enemy
 * 0x279 holds it mirrored, in hand 0xA. When left is set, 0x209 and 0x21F
 * keep the grip, 0x223 mirrors it into hand 0x12, 0x279 mirrors it back into
 * hand 0x10, and every other enemy mirrors it into hand 0xA. Shared by
 * func_0026AB20 and func_0028D138. */
#define CEM00_WEAPON_GRIP(self, kind, left, pos, rot, hand) \
    {                                    \
        (hand) = 0x10;                   \
        switch (kind) {                  \
        case 0x361:                      \
        case 0x375:                      \
        case 0x3B7:                      \
        default:                         \
            (pos).x = 0.2f;              \
            (pos).y = -0.03f;            \
            (pos).z = 0.3f;              \
            (rot).x = 0.0f;              \
            (rot).y = 0.34906584f;       \
            (rot).z = 0.0f;              \
            break;                       \
        case 0x363:                      \
            (pos).x = 0.3f;              \
            (pos).y = -0.07f;            \
            (pos).z = 0.6f;              \
            (rot).x = 0.0f;              \
            (rot).y = 0.34906584f;       \
            (rot).z = 0.0f;              \
            break;                       \
        case 0x366:                      \
        case 0x369:                      \
            (pos).x = 0.0f;              \
            (pos).y = 0.0f;              \
            (pos).z = 0.0f;              \
            (rot).x = 0.0f;              \
            (rot).y = 0.0f;              \
            (rot).z = 0.0f;              \
            break;                       \
        case 0x36D:                      \
            if ((self)->emNo != 0x223) { \
                (hand) = 0x10;           \
            } else {                     \
                (hand) = 0xC;            \
            }                            \
            (pos).x = -0.5452f;          \
            (pos).y = -0.0683f;          \
            (pos).z = 0.6069f;           \
            (rot).x = 0.47145009f;       \
            (rot).y = 0.17922089f;       \
            (rot).z = -2.01402092f;      \
            break;                       \
        case 0x377:                      \
        case 0x378:                      \
            (hand) = 0x10;               \
            (pos).x = 0.57f;             \
            (pos).y = -0.04f;            \
            (pos).z = 0.47f;             \
            (rot).x = 0.0f;              \
            (rot).y = 0.7853982f;        \
            (rot).z = 0.0f;              \
            break;                       \
        }                                \
        if ((self)->emNo == 0x279) {     \
            (hand) = 0xA;                \
            (pos).x = -(pos).x;          \
            (rot).y = -(rot).y;          \
        }                                \
        if (left) {                      \
            switch ((self)->emNo) {      \
            case 0x209:                  \
            case 0x21F:                  \
                break;                   \
            case 0x223:                  \
                (hand) = 0x12;           \
                (pos).x = -(pos).x;      \
                (rot).y = -(rot).y;      \
                break;                   \
            case 0x279:                  \
                (hand) = 0x10;           \
                (pos).x = -(pos).x;      \
                (rot).y = -(rot).y;      \
                break;                   \
            default:                     \
                (hand) = 0xA;            \
                (pos).x = -(pos).x;      \
                (rot).y = -(rot).y;      \
                break;                   \
            }                            \
        }                                \
    }

/* Bits of emFlags (0x16D0). */
#define EMFLAG_ARMOR         0x1000      /* set: kinds 0x2E, 0x2F ignored (0x20A3E8) */
#define EMFLAG_NO_SOLID      0x10000     /* set with the solid collision turned off (func_00243408 every frame, func_00210EE8) */
#define EMFLAG_RUSH          0x800000    /* set every frame of an attack's approach steps; func_00208BE0 and func_0020A178 test it */

/* An enemy's turn toward the player per frame at speed rate 1: pi/32. */
#define EM_TURN_RATE         0.09817477f
#define EM_TURN_RATE_FAST    0.19634955f /* pi / 16 per frame at full speed */

/* The counter attack's phase in the enemy phase table D_003BF738. */
#define CEM00_PHASE_COUNTER     0x14

/* The mode 0 phases of a counter attack on a hit, the second for enemies 0x220 to 0x222 (0x20D0A0
 * and 0x20D0F4, 0x20D634 and 0x20D66C). */
#define CEM00_PHASE_HIT_COUNTER  0x0A
#define CEM00_PHASE_TWIN_COUNTER 0x12

/* The jump's phase in the enemy phase table D_003BF1C8 (func_0023FA88). */
#define CEM00_PHASE_JUMP        0x74

/* Bits of setData.flags (0x1644). */
#define CEM00_SET_STAY_DOWN 0x800000 /* keeps the body down: Em_endFlinchDown picks phase 3 */

/* Bits of seqFlags (0x3AC) in the hit reactions func_00253DE8 and cEm00_stepKnockBack.
 * Other units read the same bits for other things (00214de0.c, 0010d3a8.c). */
#define CEM00_SEQ_COUNTER_FRAME 0x08    /* func_00253DE8 may start a counter attack */
#define CEM00_SEQ_FALL_FRAME    0x10    /* an enemy with no hp dies from here; in
                                         * cEm00_stepKnockBack the others may counter attack */

/* No counter attack on a hit (0x20CD64 in func_0020CD00, 0x20D460 in func_0020D398). */
#define CEM00_SEQ_NO_COUNTER    0x100

/* Bits of emFlags2 (0x16D4). */
#define CEM00_FLAG2_SWAPPED 0x10    /* the textures were swapped (cEm00_swapTextureAndShowMesh) */
#define CEM00_FLAG2_HAND2_OFF 0x200 /* the second hand's pose is not shown (func_00268DC8) */
#define CEM00_FLAG2_SWAP_FX 0x800000    /* the texture swap's effect is running (func_00268DC8) */
#define CEM00_FLAG2_TEX_SWAP 0x4400000  /* either bit turns the texture swap on (func_00268DC8) */
#define CEM00_FLAG2_ATTACKING 0x400 /* set while an attack runs (func_00224A28, func_002269F0, func_0021FD50) */
/* Set when func_00273960 sends the enemy along a clear line (0x273BE8); func_00262AA8 tests it
 * (first at 0x266528) and clears it (first at 0x266558). */
#define CEM00_FLAG2_RAY_GOTO 0x800
/* func_0020D398: counters from any side (0x20D3F8); func_0023E6B0 sets it. */
#define CEM00_FLAG2_COUNTER_ALL 0x40000
/* The enemy dies with the dark fade and its death effect (func_0025F1F0), without a fall first. */
#define CEM00_FLAG2_DEATH_EFFECT 0x100000
/* Counters while the heat gauge's mode is set too (0x20CD20, 0x20D528). */
#define CEM00_FLAG2_ALWAYS_COUNTER 0x4000000
/* Set when func_002A7CA0 returns a nonzero wait byte with the stored point, cleared otherwise
 * (func_0023F028, func_0023AAD0, func_0020F3C0, func_0020FBB8, func_002112F0, func_00244CF8). */
#define CEM00_FLAG2_STORED_WAIT 0x08000000
/* Bit 31 of emFlags2: set by cEm00::setNeckMoveOff, cleared by setNeckMoveOn.
 * While it is set, func_00269B50 holds neckYaw at 0. */
#define CEM00_FLAG2_NECK_OFF 0x80000000

struct cIDBase;                             /* cIDBaseObj (cIDBase.h) */

/* The method table at 0x214, typed. */
#define CEM00_VT(self) ((cGameObjVt *)(self)->vtable)

/* Call method m of the object's table: the delta of entry m goes to this. */
#define CEM00_VCALL0(self, m) \
    (CEM00_VT(self)->m((char *)(self) + CEM00_VT(self)->m##Delta))
#define CEM00_VCALL(self, m, args...) \
    (CEM00_VT(self)->m((char *)(self) + CEM00_VT(self)->m##Delta, args))

/* The low byte of a word field (the record is little endian). */
#define CEM00_LOBYTE(field) (*(unsigned char *)&(field))

/* Emits no code in the object. gcc reduces the pair to a byte load and a
 * store of the same value, which it deletes only after register allocation.
 * While it exists the byte holds a register, so the pointers of the next
 * vector copy move to other registers; cEm00_stepMotionThenTimedEnd needs a0 and v1 there
 * and no other spelling of the pointers gave them. Put it between two
 * statements and score. */
#define CEM00_REGALLOC_NUDGE(self) (self)->phase++; (self)->phase--

typedef struct cEm00 {
    CGAMEOBJ_FIELDS                         /* 0x000..0x5AC, through cEmBase */
    char unk5AC[0x4];
    int unk5B0;                             /* 0x5B0 flag word of the derived enemy, bit 0 is set when the step ends */
    int unk5B4;                             /* 0x5B4 func_0028ED78 takes 30 off each time unk5B8
                                             * runs out, down to 0 */
    float unk5B8;                           /* 0x5B8 countdown by speedRate, refilled with 90
                                             * (0x28ED78) */
    char unk5BC[0x4];
    cVec home;                              /* 0x5C0 the point the position is eased toward */
    cVec posB;                              /* 0x5D0 the point the turn aims at (cOmBase posB) */
    cVec unk5E0;                            /* 0x5E0 how far the body is thrown per frame
                                             * (0x252E3C), or a copy of the vector at 0x1690 or
                                             * 0x16A0 (0x217FB0, 0x2194D0) */
    int timerA;                             /* 0x5F0 countdown of the turn toward the target, one per frame */
    int timerB;                             /* 0x5F4 second counter */
    int unk5F8;                             /* 0x5F8 set again when moveFlags bit 0 is clear; the first set bit calls the effect once */
    int timerC;                             /* 0x5FC third counter, also used as a 0 or 1 latch like 0x5F8 */
    float timer;                            /* 0x600 countdown, counted down by speedRate */
    float timer2;                           /* 0x604 second countdown */
    float timer3;                           /* 0x608 third countdown, counted down by speedRate */
    float unk60C;                           /* 0x60C zeroed when a hit step starts */
    char unk610[0x4];
    unsigned char unk614;                   /* 0x614 set by func_002022D0 for some enemies */
    unsigned char unk615;                   /* 0x615 as unk614 */
    unsigned char active;                   /* 0x616 */
    unsigned char unk617;                   /* 0x617 set to 1 when the step starts */
    float playerDist;                       /* 0x618 squared distance to the player, ground plane */
    char unk61C[0x3];
    unsigned char unk61F;                   /* 0x61F while set, the hit countdown at 0x568 also sets unk15F4 bit 0x8000 */
    char unk620[0x2];
    unsigned char unk622;                   /* 0x622 */
    unsigned char unk623;                   /* 0x623 func_00208BE0 tests it */
    int unk624;                             /* 0x624 0 at entry; func_00273230 sets 2000 to 4000 */
    char unk628[0x4];
    unsigned short unk62C;                  /* 0x62C */
    char unk62E[2];
    float unk630;                           /* 0x630 HUD bar entry 2 width, eases to hp / hpMax */
    float unk634;                           /* 0x634 hp, a float, when the bar last saw it change */
    float unk638;                           /* 0x638 width of bar entry 3, unk630 at that change */
    float unk63C;                           /* 0x63C alpha of bar entries 2 and 3, decays by 0.7 */
    unsigned short entryNo;                 /* 0x640 the room table's number for it */
    char unk642[2];
    float unk644;                           /* 0x644 HUD bar alpha, faded while unk62C bit 4 */
    unsigned char unk648;                   /* 0x648 set to 0x14 while the 0x640 link is held */
    char unk649[0x7];
    cVec barPos;                            /* 0x650 where the HUD bar is (0x28EF6C, 0x28F074) */
    struct cIDBase *barAnim;                /* 0x660 the enemy's HUD bar (0x28F260, 0x28F9AC) */
    char unk664[0xC];
    cEm00Give give[5];                      /* 0x670 the attack volumes, set up by func_002022D0 */
    struct cDamageTake *take;               /* 0x698 the take record the enemy's hits arrive in */
    int sphereId[5];                        /* 0x69C sphere ids, -1 once the take is released */
    char unk6B0[0x4];
    struct cEm00 *foe;                      /* 0x6B4 the other enemy this one works with */
    char unk6B8[0x8];
    cVec walkGoal;                          /* 0x6C0 the point the enemy walks to (func_00245538 fills it from FindNodeByHit_2C2490) */
    cVec unk6D0;                            /* 0x6D0 goal of phases 0x74 (jump) to 0x76 and 0x7A of
                                             * D_003BF1C8, and of phase 0x17 of D_003BF738 */
    float unk6E0;                           /* 0x6E0 copied to the facing angle (rot.y) at the start of a step */
    struct cOm60 *held[2];                  /* 0x6E4 held in the hands, made by cEm00_createHeld */
    struct cOmWeapon *unk6EC;               /* 0x6EC weapon released by ReleaseField6ECByTag564_26B1E8; any kind func_0026AB20 doesn't slot */
    struct cOmWeapon *weapon366;            /* 0x6F0 weapon of kind 0x366 (func_0026AB20) */
    struct cOmWeapon *weapon36D;            /* 0x6F4 weapon of kind 0x36D (func_0026AB20; 00212c08.c passes it to Obj1D00_ClearState_9) */
    int fx2;                                /* 0x6F8 object, released with cOmBase_dieCommon */
    int fx3;                                /* 0x6FC object, released with cOmBase_dieCommon */
    int fx4;                                /* 0x700 object, released with cOmBase_dieCommon */
    struct cOmWeapon *weapon375;            /* 0x704 weapon of kind 0x375, 0x377 or 0x378 (func_0026AB20) */
    int fx6;                                /* 0x708 object address: Obj1D00_ClearState_7 (0023afd8.c and others), Obj1D00_SetState_7_16 (00138240.c) */
    int unk70C;                             /* 0x70C attached object, updated with func_001C2378 */
    struct cOmWeapon *heldWeapon[EM_WEAPON_NUM]; /* 0x710 enemy 0x211's weapons, 0 = empty slot */
    int unk730;                             /* 0x730 object, released when moveFlags bit 0 is set */
    struct cOmWeapon *weapon369;            /* 0x734 weapon of kind 0x369 (func_0026AB20) */
    void *gotoEffect;                       /* 0x738 effect a goto drops (func_001D0408) */
    struct cObj *unk73C;                    /* 0x73C kind 0x103 (a pl03), for enemy 0x252 */
    int subA;                               /* 0x740 child object started with a variant number */
    void *unk744;                           /* 0x744 child enemy whose motion pairs follow this one's (a cEm66 for kind 0x264) */
    int sub0;                               /* 0x748 child object, its own state bytes follow the enemy's */
    int sub1;                               /* 0x74C */
    int sub2;                               /* 0x750 */
    struct cObj *unk754[2];                 /* 0x754 objects cEm00_Release releases */
    float unk75C;                           /* 0x75C */
    float unk760;                           /* 0x760 */
    float unk764;                           /* 0x764 compared with 0.0 (0x2126D4) */
    float unk768;                           /* 0x768 angle tested against pi/4 before the attack */
    float unk76C;                           /* 0x76C scale on the damage the enemy's catch moves deal the player (func_0012C0F8) */
    float unk770;                           /* 0x770 */
    char unk774[0xC];
    /* func_002022D0 hands this to cObjBase_KageInit (0x204B28), which sets up two KagePackets
     * from here, 0x780 to 0x1620; the members below from 0x900 on lie inside them. */
    char shadowWork[0x900 - 0x780];         /* 0x780 */
    int unk900;                             /* 0x900 countdown of the derived enemy, ticks down once per frame */
    char unk904[0xC58];
    int unk155C;                            /* 0x155C bits 0 and 1 pick the alternate textures of enemies 0x2A7, 0x2A9 and 0x2AB */
    int unk1560;                            /* 0x1560 the low byte is also read and cleared as a byte, see CEM00_LOBYTE */
    float turnSpeed;                        /* 0x1564 */
    int turnArg;                            /* 0x1568 */
    char unk156C[0x4];
    cVec unk1570;                           /* 0x1570 */
    struct cEm00 *target;                   /* 0x1580 the enemy this one watches */
    int watchArg;                           /* 0x1584 */
    float unk1588;                          /* 0x1588 the walk to unk580 counts as stalled within half of it */
    char unk158C[0x4];
    cVec unk1590;                           /* 0x1590 */
    cVec gotoPos;                           /* 0x15A0 goal of a goto, see cEma2_gotoSwitch */
    union {                                 /* 0x15B0 flags, or the held object (0x27D740) */
        int gotoFlags;                      /* bit 0x80 is set by cEma2_gotoSwitch */
        cGameObj *heldObj;                  /* held object pointer in the throw */
    };
    union {
        int count;                          /* attacks left, or stalled walk frames */
        float time;                         /* a timer, counted down by frames */
        float angle;                        /* a wobble phase in radians */
    } stepVar;                              /* 0x15B4 the current step's counter: an int in some steps, a float in others */
    int unk15B8;                            /* 0x15B8 */
    float unk15BC;                          /* 0x15BC countdown, restarts at a random 90 to 180 frames */
    float stepScale;                        /* 0x15C0 scale on stepVec x and z while a knockdown motion runs */
    int unk15C4;                            /* 0x15C4 handle of the item this enemy dropped, 0 while none */
    char unk15C8[0x8];
    float hitWait;                          /* 0x15D0 frames before the next hit check, 90 after one */
    float partYaw;                          /* 0x15D4 yaw of child part 0, turned toward the player */
    char unk15D8[0x8];
    cVec hitPos;                            /* 0x15E0 where the last hit check found a unit */
    char unk15F0[0x4];
    int unk15F4;                            /* 0x15F4 flag word of the derived enemy, 0x10000 is set while the counter runs */
    char unk15F8[0xB];
    unsigned char unk1603;                  /* 0x1603  */
    char unk1604[0x10];
    unsigned char unk1614;                  /* 0x1614 selector of the derived enemy, 0 to 2 */
    char unk1615[0xB];
    /* The room record the enemy was entered with (SET_EM_DATA_copy at 0x2022F4). Later code
     * rewrites setData.appPattern. */
    SET_EM_DATA setData;                    /* 0x1620 */
    char unk1654[0xC];
    cVec keepPos;                           /* 0x1660 cEmWrap_SetKeepPos's point; *pos at first */
    float unk1670;                          /* 0x1670 rot.y at entry (0x207E38) */
    char unk1674[0xC];
    cVec aimPos;                            /* 0x1680 the point the player aims at on this enemy */
    cVec wallPoint;                         /* 0x1690 the wall point the dodge checks against */
    cVec unk16A0;                           /* 0x16A0 */
    cVec unk16B0;                           /* 0x16B0 the point the turn aims at when hitKind is 12 */
    float slideTime;                        /* 0x16C0 countdown of the knock-back slide, zeroed when it ends */
    unsigned int hitKind;                   /* 0x16C4 which hit this reaction answers, 0 to 16 */
    float keepLength;                       /* 0x16C8 cEmWrap_SetKeepLength's; 30.0 at first */
    float unk16CC;                          /* 0x16CC set by func_002022D0 by enemy number */
    int emFlags;                            /* 0x16D0 */
    unsigned int emFlags2;                  /* 0x16D4 CEM00_FLAG2_* */
    unsigned int unk16D8;                   /* 0x16D8 */
    int unk16DC;                            /* 0x16DC  */
    int unk16E0;                            /* 0x16E0  */
    float idleTimer;                        /* 0x16E4 countdown set when a motion ends: 150 to 300 frames */
    int unk16E8;                            /* 0x16E8 */
    int unk16EC;                            /* 0x16EC */
    float unk16F0;                          /* 0x16F0 func_00268788 fades mesh colours by it */
    /* Neck yaw: func_00269B50 turns it toward the player, holds it at 0 while CEM00_FLAG2_NECK_OFF is set
     * (cEm00::setNeckMoveOff), and copies it to parts 3 and 4's extraYaw. The motion starts in 0025b9f0.c
     * zero it with an int store and pass it as the float argument. */
    float neckYaw;                          /* 0x16F4 */
    int unk16F8;                            /* 0x16F8 */
    /* Yaw nudge of parts 1 and 2: func_0026A338 (called from func_0020A178, func_0020DCF0 and func_0020E480)
     * sets it to +-15 or +-7 degrees, the sign alternating with the count at 0x1700.
     * func_0026A3D8 copies it to parts 1 and 2's extraYaw and scales it by 0.6 a frame (by -0.6 for enemies 0x223,
     * 0x275 and 0x276). */
    float unk16FC;                          /* 0x16FC */
    char unk1700[0x8];
    float pitch;                            /* 0x1708 body pitch toward the ground slope */
    float unk170C;                          /* 0x170C scaled by 10.0 into unk1710 on a hard hit */
    float unk1710;                          /* 0x1710 0.5 from func_00271EB0 (0x2722E0), ten times
                                             * unk170C from func_0024F638 (0x24F8E8), cleared at the
                                             * start of a step */
    float unk1714;                          /* 0x1714 */
    float unk1718;                          /* 0x1718 countdown by speedRate, refilled with 15 */
    float unk171C;                          /* 0x171C countdown by speedRate; func_00262AA8 refills it with 600 below level 3, else 300 */
    float unk1720;                          /* 0x1720 */
    float unk1724;                          /* 0x1724 countdown; func_00273EE0 tests it run out */
    float unk1728;                          /* 0x1728 func_00260438 sets it to 1800.0 on enemy 0x278 */
    float unk172C;                          /* 0x172C 450 at entry */
    float unk1730;                          /* 0x1730 */
    float unk1734;                          /* 0x1734 while positive, func_00262AA8 moves the enemy to phase 0x89 */
    float unk1738;                          /* 0x1738 */
    float unk173C;                          /* 0x173C > 0: guard calls func_00274238 */
    float unk1740;                          /* 0x1740 */
    char unk1744[0x4];
    float unk1748;                          /* 0x1748 countdown by speedRate */
    float unk174C;                          /* 0x174C set by game level (1500 down to 600) when emFlags2 bit 0x04000000 clears */
    float unk1750;                          /* 0x1750 set to 450 when emFlags2 bit 0x04000000 is set */
    float unk1754;                          /* 0x1754 0 at entry */
    float unk1758;                          /* 0x1758 0 at entry */
    float unk175C;                          /* 0x175C at game levels 1 and 2, counts up by
                                             * speedRate while unk16D8 equals the level
                                             * (0x20F538); zeroed past 150 and otherwise */
    float unk1760;                          /* 0x1760 countdown by speedRate (0x209350), set to 90
                                             * when unk175C passes 150 (0x20F548) */
    float unk1764;                          /* 0x1764 */
    float unk1768;                          /* 0x1768 */
    char unk176C[0x4];
    float unk1770;                          /* 0x1770 set to 15.0 by two of enemy 0x25B's attacks (func_0021A538) */
    struct cModelNode *unk1774[3];          /* 0x1774 the first hand's meshes for poses 0 to 2
                                             * (func_00268DC8); func_00268788 tints them */
    struct cModelNode *unk1780[3];          /* 0x1780 the second hand's */
    struct cModelNode *tintMesh[3];         /* 0x178C meshes func_00268788 tints */
    struct cModelNode *unk1798;             /* 0x1798 mesh func_00268788 tints */
    struct cModelNode *unk179C;             /* 0x179C mesh cEm00_setMeshHookDisplay uses */
    int unk17A0;                            /* 0x17A0 the object this enemy turns toward, cleared when its motion ends */
    int unk17A4;                            /* 0x17A4 func_0020A178 adds to it with unk17A8 */
    int unk17A8;                            /* 0x17A8 */
    int counterVital;                       /* 0x17AC hp a counter attack restores, capped at hpMax (func_0020A178 saves hp here before kind 0x54 zeroes it); 0 or less: no counter */
    char unk17B0[0x1];
    unsigned char unk17B1;                  /* 0x17B1 index passed to func_002948C8 */
    char unk17B2[0x2];
    int unk17B4;                            /* 0x17B4 the last hit's power (func_0020A178) */
    /* 0x17B8 on game level 2 and up; func_00253DE8: 1 counters half the time, 2 two times in
     * three; cEm00_rollCounterOnHit: 1 gives 1 in 6, 2 gives 1 in 4 */
    unsigned char counterChance;
    unsigned char counterReady;             /* 0x17B9 nonzero lets the enemy start a counter attack */
    unsigned char unk17BA;                  /* 0x17BA 0, 2 or 3 by enemy number (func_002022D0) */
    unsigned char unk17BB;                  /* 0x17BB */
    unsigned char unk17BC;                  /* 0x17BC 0, 1 or 2 by enemy number (func_002022D0): func_0020CAC8 starts phase 0x46 never, half the time, or always */
    unsigned char unk17BD;                  /* 0x17BD by enemy number; func_0020A178 reads it */
    unsigned char unk17BE;                  /* 0x17BE */
    unsigned char unk17BF;                  /* 0x17BF counted up to 100 by func_0020D140, which acts once it passes a random limit and then sets it to 0..2 */
    unsigned char unk17C0;                  /* 0x17C0 */
    unsigned char slowFlinch;               /* 0x17C1 nonzero keeps the slow flinch speed of stepArg 3 */
    unsigned char splashed;                 /* 0x17C2 set by cGameObj_checkWaterSplash, once */
    unsigned char unk17C3;                  /* 0x17C3 */
    int hitSeSlot;                          /* 0x17C4 sound-effect slot func_00208BE0 plays when a hit lands, -1 for none */
    short hitSeKey;                         /* 0x17C8 its key */
    short unk17CA;                          /* 0x17CA 30 before a motion ends */
    float unk17CC;                          /* 0x17CC set to 150.0 by func_0026F120, tested positive by func_0026F1D8 */
    /* 0x17D0 cEmManage_getNextNo's number; its low 3 bits pick the frames periodic checks run on
     * (D_007476B0 & 7 for func_00272588) */
    int unk17D0;
    float unk17D4;                          /* 0x17D4 set to 6.0 with unk1865 = 2 when enemy 0x222's motion flag 2 fires */
    char unk17D8[0x88];
    struct PEN_INFO *clothPen;              /* 0x1860 cloth pendulum records (func_00271410) */
    unsigned char unk1864;                  /* 0x1864 */
    unsigned char unk1865;                  /* 0x1865 */
    unsigned char unk1866;                  /* 0x1866 */
    unsigned char hitCount;                 /* 0x1867 the hits taken in a row, counted up to 4 */
    char unk1868[0x1];
    signed char unk1869;                    /* 0x1869 picks the start point of func_0026BBD0's throw, counted down to 0 there */
    unsigned char unk186A;                  /* 0x186A */
    unsigned char unk186B;                  /* 0x186B a scalar byte */
    char unk186C[0x4];
    cEm00Atk atk[2];                        /* 0x1870 attack parameter sets, for func_00260B30 */
    char unk1898[0x8];
    /* 0x18A0 the last positions of the four part pairs whose sway cEm00_swayParts computes */
    cVec swayPos[8];
    float sway[8];              /* 0x1920 the sway angle of joint 0 to 7 (func_00270160) */
    /* 0x1940 set to -0.05 by a hit (func_0020A178), added to the sway by func_00270160, cleared by
     * cEm00_swayParts */
    float unk1940;
    char unk1944[0x20];
    /* The companion objects func_002022D0 makes with CreateObj for five enemy
     * kinds and cEm00_Release releases with ReleaseObj; 0 for other enemies. */
    struct cObj *obj212;                    /* 0x1964 kind 0x212 (a cEm12), for enemy 0x211 */
    struct cObj *obj27A;                    /* 0x1968 kind 0x27A (a cEm7a), for enemy 0x279 */
    struct cObj *obj253;                    /* 0x196C kind 0x253 (a cEm53), for enemy 0x252 */
    struct cObj *obj257;                    /* 0x1970 kind 0x257/0x259 (a cEm57), for enemy 0x256 */
    struct cObj *obj27F;                    /* 0x1974 kind 0x27F (a cEm7f), for enemy 0x27E */
    char unk1978[0x8];
} cEm00;

/* The sway of enemies 0x250 and 0x251 (0026f478.cc). */
void cEm00_swayParts(cEm00 *self);
/* Pushes sway joint no (0 to 7) by a and then by b, and poses its part. */
void func_00270160(cEm00 *self, unsigned int no, float a, float b);
/* Starts the hit volume of the current attack; the kind of the atk[] set in use picks the setup. */
void func_00260B30(cEm00 *self);
/* When self is enemy 0x21F: enter another at its position; kind (0 to 4) picks the byte at 0x30 of
 * the entry data, 0x12 to 0x16 (00260890.c). */
void func_00260890(cEm00 *self, int kind);
/* 1, and sets unk1864, when one of the linked hit records' attackers is the player. */
int CheckSlotsShort2FEAndSetByte1864_262A10(cEm00 *self);
/* Fills both attack parameter sets, atk[0] and atk[1], with the same values. */
void StoreMotionParamsBoth_2609A8(cEm00 *self, int power, int kind, int dmgKind, int unk0C,
                                  short unk10);
/* atk[0] alone and atk[1] alone. */
void StoreMotionParams_2609E0(cEm00 *self, int power, int kind, int dmgKind, int unk0C,
                              short unk10);
void Set_Fields_1884_1894_2609F8(cEm00 *self, int power, int kind, int dmgKind, int unk0C,
                                 short unk10);
/* The next three take any enemy: callers pass cEm00s and their 0x740 and
 * 0x744 children, which for kind 0x264 are a cEm63 and a cEm66. */
/* Starts the motion pair index of the enemy resource. */
void ForwardAnimParamPairByIndex_27EA50(void *self, int index);
/* Restarts the enemy in phase 4 with mode, step and stepArg cleared. */
void Obj0000_Set_Bytes_2F4_2F5_2F6_2F7_27DB08(void *self);
/* Restarts the enemy in phase 9 with stepArg as its step argument. */
void Obj0000_Set_Bytes_2F4_2F7_2F5_2F6_27DCB8(void *self, char stepArg);
/* 1 when mode is 1 or 2, when self is within 10 units of the camera eye in
 * the ground plane, in front of the camera, or moving; else 0 (at
 * 0x20987C func_00208BE0 then sets bit 31 of unk258). */
int cEm00_ckInView(cGameObj *self);
/* The area hit: when self's position lies in an area unit, take hp off and enter mode 1 phase 7.
 * 1 when it hit. */
int cEm00_areaHitCheck(cEm00 *self);
/* Start on the player motion a1 of those in a0's data. */
void cEm00_GetPlMotion(void *a0, int a1, float f12, float f13);
/* 1 when self can see the player (kept in its flags; some kinds always see). */
int func_0026F328(cEm00 *self);
/* 1 after a cEm00_setGoto to the end of the first clear line of three, each reach + 0.5 deep in
 * the player's facing; 0 when all three hit. */
int func_00273960(cEm00 *self, float reach);
/* Starts a goto toward pos with hitKind kind (retail's EM00_GOTO_TYPE) and slideTime time, and
 * releases gotoEffect (0x26EA08). A nonzero reset also restarts the enemy at phase 0x13
 * (0x26E9CC); kind 0xF also calls cEm00_setAlphaMode(self, 0) and sets hp and hpMax to 1
 * (0x26E9E8 to 0x26E9F8). */
void cEm00_setGoto(cEm00 *self, const cVec *pos, int kind, unsigned int reset, float time);
/* Overrides cObj's Release, which ReleaseObj calls; the destructor
 * func_00202058 calls it too. Releases what the enemy owns: its cloth records,
 * take and gives, weapons and other objects, companion and child objects, and
 * collision unit. */
void cEm00_Release(cEm00 *self);
/* Empty in retail; self is not read. cEm00_Release calls it first. */
void NoOp_208260(cEm00 *self);
/* Frees the cloth's pendulum records (clothPen) and clears the word. */
void func_002714B0(cEm00 *self);
/* Creates the object held in hand slot no. */
void cEm00_createHeld(cEm00 *self, int no);
int func_0025FE30(cEm00 *self, int flags, int force);

/* Draw the shadow and, unless one of the tests at 0x28EDF4 to 0x28EE48 ends it, the enemy's HUD
 * bar, with barPos eased toward the enemy. Slot 7 of D_004479C8 (word 0x447A04) and of the other
 * enemy tables. */
void cEm00_drawHudBar(cEm00 *self);
/* Place, fade and draw the enemy's HUD bar, barAnim, at pos (0028f108.c, 0028f5b0.c). */
void func_0028F108(cEm00 *self, cVec *pos);
void func_0028F5B0(cEm00 *self, cVec *pos);
void func_0026B600(cEm00 *self);
void func_0026BEF0(cEm00 *self, int kind, unsigned int arg);
/* 1 when it switched the enemy to another action, else 0. */
int func_00262AA8(cEm00 *self);
/* Clears the 0x5B4 counter and sets unk17CC once it reaches 200; 0 before that. */
int func_0026F120(cEm00 *self);
/* Picks the next action once the enemy's motion ends. */
void func_00270C78(cEm00 *self);
/* Writes the point self's hit effects start from to *pos. */
void func_00271518(cEm00 *self, cVec *pos);
/* Empty in retail; self is not read. */
void func_00273630(cEm00 *self);
/* Sets bit 1 of emFlags2 once and drops the enemy's item. */
void func_00273D30(cEm00 *self);
void func_00274238(cEm00 *self, unsigned char kind);
/* Marks the enemy's room slot (0x640) dead in the room save. */
void func_0028FB08(cEm00 *self);
/* Moves the enemy around the anchor point by angle on a fixed radius and turns it a step toward facing the anchor. */
void func_00249770(cEm00 *self, float angle);
/* Throws held object no; keepTime leaves its flight timer as it is. */
void EmThrower_throwHeld(cEm00 *self, int no, int keepTime);

/* Flight timer and spreads of a held object (EmThrower_throwHeld, func_0026A838). */
#define THROW_KEEP_TIME    0.0f         /* setThrow leaves the timer alone */
#define THROW_TIME         150.0f
#define THROW_SIDE         0.02f        /* random scale, x and z */
#define THROW_UP_RAND      0.01f        /* random scale, y */

/* Phase 4 of the enemy phase table D_003BF738: the knock-back hit reaction (002508d8.cc). */
void cEm00_stepKnockBack(cEm00 *self);
/* Phase 6 of it: turned from its attacker, then held in front of the player (00253048.cc). */
void func_00253048(cEm00 *self);

/* Arms give 4 for attack kind 0 to 4 (00262750.c). */
void cEm00_armAttackGive(cEm00 *self, unsigned int kind);

/* Lets go of held object no and throws it forward, faster the farther away the player is. */
void func_0026A838(cEm00 *self, int no);

/* Mesh names of enemy models, strings in the game's data (func_00268DC8). */
extern char D_00445208[];
extern char D_00445210[];
extern char D_00445218[];
extern char D_00445220[];
extern char D_00445228[];
extern char D_00445230[];
extern char D_00445238[];
extern char D_00445240[];
extern char D_00445248[];
extern char D_00445250[];
extern char D_00445258[];
extern char D_00445260[];
extern char D_00445268[];
extern char D_00445270[];
extern char D_00445278[];
extern char D_00445280[];
extern char D_00445288[];
extern char D_00445290[];
extern char D_00445298[];
extern char D_004452A0[];
extern char D_004452A8[];
extern char D_004452B0[];
extern char D_004452B8[];
extern char D_004452C0[];
extern char D_004452C8[];
extern char D_004452D0[];

/* Child part i, or 0. (cOmBase *): the fields read are cOmBase's. */
static __inline__ cParts *cEm00_getPart(cEm00 *self, int i)
{
    int frame[3];

    return cOmBase_childAt((cOmBase *)self, frame, i);
}

/* The given mode, phase and step argument, at step 0. */
static __inline__ void cEm00_setState(cEm00 *self, int mode, int phase, int stepArg)
{
    self->mode = mode;
    self->phase = phase;
    self->step = 0;
    self->stepArg = stepArg;
}

/* The hit points a counter attack restores: the counter vital, capped at hpMax. The helper is our
 * guess; func_0020CD00 and func_0020D398 have the same code twice and seven times (0x20D07C,
 * 0x20D610). */
static __inline__ void Em_restoreCounterVital(cEm00 *self)
{
    int cv = self->counterVital;

    if (cv >= self->hpMax) {
        self->hp = self->hpMax;
    } else {
        self->hp = cv;
    }
}

/* Ends the flinch of an enemy with no hit points left, in the death mode (2, table
 * D_003BF878): phase 2 fades the body out and releases the enemy (func_0025F1F0),
 * phase 3 keeps it down first, phase 1 falls first. Phase 2 also follows when
 * func_0025FE30 enters another enemy in its place.
 * func_00253DE8 and cEm00_stepKnockBack use it. */
static __inline__ void Em_endFlinchDown(cEm00 *self)
{
    if (self->emFlags2 & CEM00_FLAG2_DEATH_EFFECT) {
        cEm00_setState(self, 2, 2, 0);
    } else if (self->setData.flags & CEM00_SET_STAY_DOWN) {
        cEm00_setState(self, 2, 3, 0);
    } else if (func_0025FE30(self, 0x1000000, 0) != 0) {
        cEm00_setState(self, 2, 2, 0);
    } else {
        cEm00_setState(self, 2, 1, 0);
    }
}

typedef char cEm00_size_check[(sizeof(cEm00) == 0x1980) ? 1 : -1];
typedef char cEm00Atk_size_check[(sizeof(cEm00Atk) == 0x14) ? 1 : -1];
/* The offset of a cEm00 field, for the vu0.h macros that take a base and an offset. */
#define EM00_OFFSET(field) ((int)&((cEm00 *)0)->field)

typedef char cEm00_chk_unk5E0[((int)&((cEm00 *)0)->unk5E0 == 0x5E0) ? 1 : -1];
typedef char cEm00_chk_barPos[((int)&((cEm00 *)0)->barPos == 0x650) ? 1 : -1];
typedef char cEm00_chk_barAnim[((int)&((cEm00 *)0)->barAnim == 0x660) ? 1 : -1];
typedef char cEm00_chk_timerA[((int)&((cEm00 *)0)->timerA == 0x5F0) ? 1 : -1];
typedef char cEm00_chk_give[((int)&((cEm00 *)0)->give == 0x670) ? 1 : -1];
typedef char cEm00_chk_take[((int)&((cEm00 *)0)->take == 0x698) ? 1 : -1];
typedef char cEm00_chk_sphereId[((int)&((cEm00 *)0)->sphereId == 0x69C) ? 1 : -1];
typedef char cEm00_chk_foe[((int)&((cEm00 *)0)->foe == 0x6B4) ? 1 : -1];
typedef char cEm00_chk_held[((int)&((cEm00 *)0)->held == 0x6E4) ? 1 : -1];
typedef char cEm00_chk_unk73C[((int)&((cEm00 *)0)->unk73C == 0x73C) ? 1 : -1];
typedef char cEm00_chk_subA[((int)&((cEm00 *)0)->subA == 0x740) ? 1 : -1];
typedef char cEm00_chk_unk754[((int)&((cEm00 *)0)->unk754 == 0x754) ? 1 : -1];
typedef char cEm00_chk_unk75C[((int)&((cEm00 *)0)->unk75C == 0x75C) ? 1 : -1];
typedef char cEm00_chk_atk[((int)&((cEm00 *)0)->atk == 0x1870) ? 1 : -1];
typedef char cEm00_chk_swayPos[((int)&((cEm00 *)0)->swayPos == 0x18A0) ? 1 : -1];
typedef char cEm00_chk_sway[((int)&((cEm00 *)0)->sway == 0x1920) ? 1 : -1];
typedef char cEm00_chk_unk1940[((int)&((cEm00 *)0)->unk1940 == 0x1940) ? 1 : -1];
typedef char cEm00_chk_obj212[((int)&((cEm00 *)0)->obj212 == 0x1964) ? 1 : -1];
typedef char cEm00_chk_obj27F[((int)&((cEm00 *)0)->obj27F == 0x1974) ? 1 : -1];
typedef char cEm00_chk_clothPen[((int)&((cEm00 *)0)->clothPen == 0x1860) ? 1 : -1];
typedef char cEm00_chk_setData[((int)&((cEm00 *)0)->setData == 0x1620) ? 1 : -1];
typedef char cEm00_chk_shadowWork[((int)&((cEm00 *)0)->shadowWork == 0x780) ? 1 : -1];
typedef char cEm00_chk_unk1724[((int)&((cEm00 *)0)->unk1724 == 0x1724) ? 1 : -1];
typedef char cEm00_chk_unk1774[((int)&((cEm00 *)0)->unk1774 == 0x1774) ? 1 : -1];
typedef char cEm00_chk_unk17C3[((int)&((cEm00 *)0)->unk17C3 == 0x17C3) ? 1 : -1];
typedef char cEm00_chk_keepPos[((int)&((cEm00 *)0)->keepPos == 0x1660) ? 1 : -1];
typedef char cEm00_chk_keepLength[((int)&((cEm00 *)0)->keepLength == 0x16C8) ? 1 : -1];
typedef char cEm00_chk_unk1864[((int)&((cEm00 *)0)->unk1864 == 0x1864) ? 1 : -1];

/* Nonzero holds back the enemies' catch moves. */
extern unsigned char D_005CB010;

int Obj0000_IsSet_Field_16D4_Bit_4_26F308(void *a0);    /* definition in 000000.c */
int func_00273EB8(void *a0);                            /* definition in 00273eb8.c; 1 once unk1720 has run down to 0 */
int func_00273EE0(void *a0);                            /* definition in 00273ee0.c */

/* Put weapon in the enemy's hand and keep it in the slot for its kind. */
void func_0026AB20(cEm00 *self, struct cOmWeapon *weapon, int kind);
/* Throw weapon w from the enemy's part 8, forward along its facing. */
void func_0026BBD0(cEm00 *self, struct cOmWeapon *w);
/* Offer the player's action button on the enemy when it stands close behind the player. */
void func_00271148(cEm00 *self);

/* 1 after putting the enemy in phase 0x46, else 0; a1 == 1 skips the
 * game-level dice. */
long func_0020CAC8(void *a0, int a1);
/* 1 after restoring hp from counterVital and starting func_00274238's kind 1,
 * else 0. */
int func_0020D140(void *a0);
/* Enemy 0x278: sets unk1728 to 1800 and, if no enemy 0x20F is listed, spawns another of its actor. */
void func_00260438(cEm00 *self);
int func_00268068(cEm00 *self, int force);
/* 1 when the enemy can reach the player (alive, catchable, inside its box, line clear); it then flashes for 30 frames and stops being solid. */
int func_00270DB0(cEm00 *self);
/* Release the weapon in unk6EC: break it for enemy 0x279, drop it otherwise. */
void ReleaseField6ECByTag564_26B1E8(void *a0);
/* Nonzero for enemy 0x211 with emFlags2 bit 0x20 set. */
int func_002744B8(unsigned char *p);
/* 1 after putting enemy 0x21C in phase 0x7A, when D_00747A50 is 0x403, the
 * float at 0x1748 is not positive and the objects at 0x568 and 0x56C of
 * D_005864F0 have hp left; else 0. */
int func_00274F50(struct cGameObj *a0);
/* Return 2 when byte 0x17C3 is nonzero, else 0. */
int Obj0000_Get_Byte_17C3_NZ_2_276468(void *a0);
/* Raise the float at 0x15B4 to at least f12. */
void func_0027DD10(void *a0, float f12);
int func_0028C400(void *a0);

/* The frame of the two functions that circle an enemy round the anchor point: the rotation, the
 * orbit point, the offset from the anchor and its work copy. */
typedef struct OrbitFrame {
    float mtx[16];
    cVec at;
    cVec diff;
    cVec work;
} OrbitFrame;

/* The frame of the two functions that swing a child part of an enemy. */
typedef struct SwingFrame {
    int count;                          /* cOmBase_childAt's dead store */
    char unk04[0xC];
    float inv[16];
    cVec push;
    cVec ret;
    cVec tmp;
} SwingFrame;

/* Throw a cOmbe from this enemy: side 0 toward the player, side 1 near him (0x27D670). */
void cEm00_throwHeld(cEm00 *self, int side, int unused);
/* Normalize unk480 and ease unk1758, then lower child 0's anchor by that amount (0x209AA4). */
void cEm00_lowerOnSlope(cEm00 *self);
/* Swing child part 0x1D of the hanging-accessory enemies. */
void func_0028CB90(cEm00 *self);
void func_0028CDD0(char *arg);
void func_0028CED8(void *a0);
/* Create weapon object a1 at a0's position with its rotation cleared; 0 for a
 * type not listed or when it can't. */
char *func_0028D048(char *a0, int a1);
/* 1 after starting a jump (phase CEM00_PHASE_JUMP) from the jump point area the enemy stands in,
 * else 0. */
int func_0024BDA0(cEm00 *self);
/* Tested before func_0024BDA0 at the end of a move; the callers leave when it is not 0. */
int func_0024BB68(cEm00 *self);
/* Called for enemy 0x211 before func_0024BB68 (func_00211C08), and by func_00262AA8; the callers
 * leave when it is not 0. */
int func_0026E7D8(cEm00 *self);
/* 1 when the player is at most 0.1 away in height from self; 0 also for enemies 0x20B, 0x221
 * and 0x242. */
int func_00270D00(cEm00 *self);

/* The whole state, step included. A helper is our guess. */
static __inline__ void cEm00_setAction(cEm00 *self, int mode, int phase, int step, int stepArg)
{
    self->mode = mode;
    self->phase = phase;
    self->step = step;
    self->stepArg = stepArg;
}

/* recA and recB = the motion pair of an action: the records at a and b of self's resource blob. */
#define EM_MOTION_PAIR(self, recA, recB, a, b)                  \
    {                                                           \
        (recA) = EM_RES_REC(EM_RES(self), a);                   \
        (recB) = EM_RES_REC(EM_RES(self), b);                   \
    }

#endif
