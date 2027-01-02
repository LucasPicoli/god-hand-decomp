/* include/godhand/cEmManage.h - cEmManage, the enemy manager.
 *
 * One cEmManage (D_005864F0) keeps every enemy in the room. EntryEm puts a
 * new enemy into one of 64 slots and links the slot into a doubly linked
 * list; ReleaseEm unlinks it. Main runs once a frame: it counts every wait
 * timer down by one, drops actor pointers whose actor is dead, and copies
 * the speed rate to each listed enemy. SetSpeedRate lasts one frame, Main
 * puts the rate back to 1.0 at its end.
 *
 * Method names are the game's own, from the symbol table and the script
 * function table in the retail ELF. Field names are ours, taken from the
 * methods that read and write them. Offsets are exact. A field we can't
 * name yet keeps its offset as its name (unkNNN); the record is at least
 * 0x5B6 bytes and its real size is not known.
 */
#ifndef GODHAND_CEMMANAGE_H
#define GODHAND_CEMMANAGE_H

#include "godhand/cOmBase.h"
#include "godhand/cOmbb.h"
#include "godhand/cEmWrap.h"

struct cObj;

#define EM_SLOT_NUM   64      /* slots in the manager */
#define EM_SLOT_USED  1       /* cEmSlot.used: the slot holds an enemy */
#define EM_KIND_NONE  (-1)    /* cEmSlot.kind of an empty slot */
#define EM_ENTRY_NONE 0xFF    /* GetEm: no entry number */

#define EM_SPEED_RATE_NORMAL  1.0f

/* Frame counts the Set* methods start their waits at. */
#define EM_PL_BOMB_HIT_TIME   0x3C
#define EM_PL_CATCHED_TIME    2
#define EM_PL_SORRY_TIME      2
#define EM_BIG_HIT_EFF_TIME   2

/* The five enemies with emNo 0x270..0x274 that the manager keeps by number. */
#define EM_SPECIAL_NO_FIRST   0x270
#define EM_SPECIAL_NUM        5

/* The phases the manager puts the special enemies in for a joint attack, and
 * the time (cEm00.unk1720) each one starts with. */
#define EM_PAIR_LEAD_PHASE    0x3D  /* func_002937C0: the enemy beside the player */
#define EM_PAIR_MATE_PHASE    0x3E  /* func_002937C0: its partner, 3 past it */
#define EM_SURROUND_PHASE     0x3F  /* func_00293C40, formation 0 */
#define EM_FORMATION_PHASE    0x40  /* func_00293C40, formation 1 */
#define EM_LINEUP_PHASE       0x41  /* func_00294488 */
#define EM_JOINT_TIME         300.0f

/* The item actors cEmManage_CreateItem draws, by what func_001C0678 does when the player takes one
 * (its table D_00429AC0), but for the last three. Gold is doubled once the game has been cleared
 * (0x1C2440). */
#define ITEM_HP_20       0x3C1  /* a fifth of the player's full hp (0x1C1124) */
#define ITEM_HP_30       0x3C8  /* three tenths (0x1C1034) */
#define ITEM_HP_50       0x3D1  /* half (0x1C0F48) */
#define ITEM_HP_FULL     0x3D0  /* all of it (0x1C0E90) */
#define ITEM_GOLD_500    0x3C3  /* 0x1C179C */
#define ITEM_GOLD_200    0x3C4  /* 0x1C17E0 */
#define ITEM_GOLD_200_B  0x3D6  /* 0x1C1590 */
#define ITEM_GOLD_1000   0x3D7  /* 0x1C15D4 */
#define ITEM_GOLD_2000   0x3D8  /* 0x1C1618 */
#define ITEM_GOD_1       0x3E0  /* one god item (0x1C121C) */
#define ITEM_GOD_2       0x3E1  /* two (0x1C1294, 0x1C12A0) */
#define ITEM_GOD_3       0x3DE  /* three (0x1C1318, 0x1C1324, 0x1C1330) */
#define ITEM_HEAT        0x3E2  /* 120 on the heat gauge (0x1C13A8) */
#define ITEM_PL_TIMER    0x3DF  /* the player's 600-frame timer at 0x5FC (0x12C71C) */
/* These three hold what dropItem says, by func_001C0678's tests of it (0x1C1C38). */
#define ITEM_GOD_REEL    0x3DA  /* god reel dropItem - 0x900 (0x1C1C60) */
#define ITEM_SKILL       0x3DB  /* skill dropItem - 0xA00 (0x1C1CC8) */
#define ITEM_GOLD_BOX    0x3DC  /* item 0x3D2, 3000 gold (0x1C1CA0, 0x1C1480) */

/* Requests cEmManage_CreateItem takes besides an item actor. */
#define ITEM_STANDIN_EM  0x9C0  /* enter a stand-in enemy (func_00292C28) */
#define ITEM_DRAW        0x9C1  /* draw a kind, with no roll for whether it drops */
#define ITEM_RANDOM      0xFFFF /* roll for a drop, then draw a kind */

/* What a room's enemy table hands to EntryEm (the game's SET_EM_DATA). */
typedef struct SET_EM_DATA {
    int objId;                      /* 0x00 actor to create and whose data to load */
    char unk04[0xC];
    cVec pos;                       /* 0x10 where to put it (w is 0) */
    float rot;                      /* 0x20 heading in radians */
    unsigned int flags;             /* 0x24 copied from the room entry's flags */
    int seBank;                     /* 0x28 passed on to cDataManager_loadSeWait */
    int seNo;                       /* 0x2C */
    unsigned char appPattern;       /* 0x30 how it appears */
    unsigned char entryNo;          /* 0x31 copied to cEmActor.entryNo */
} SET_EM_DATA;

/* Copy a room record into an enemy's own copy, field by field (unk04 is not
 * copied, and pos only x, y and z). The enemy inits func_00284AF8,
 * func_002897F0 and func_0028B190 start with it. */
static __inline__ void SET_EM_DATA_copy(SET_EM_DATA *dst, const SET_EM_DATA *src)
{
    dst->objId = src->objId;
    cVec_copy3(&dst->pos, &src->pos);
    dst->rot = src->rot;
    dst->flags = src->flags;
    dst->seBank = src->seBank;
    dst->seNo = src->seNo;
    dst->appPattern = src->appPattern;
    dst->entryNo = src->entryNo;
}

/* One enemy slot. A used slot sits in the manager's list. */
typedef struct cEmSlot {
    struct cEmSlot *prev;           /* 0x00 */
    struct cEmSlot *next;           /* 0x04 */
    cEmActor *em;                   /* 0x08 */
    int kind;                       /* 0x0C EntryEm's kind, EM_KIND_NONE when empty */
    unsigned char used;             /* 0x10 EM_SLOT_USED */
    char unk11[3];
} cEmSlot;

/* The list of used slots, in entry order. */
typedef struct cEmList {
    cEmSlot *top;                   /* 0x0 */
    cEmSlot *last;                  /* 0x4 */
} cEmList;

typedef struct cEmManage {
    cEmSlot slot[EM_SLOT_NUM];      /* 0x000 */
    cEmList list;                   /* 0x500 */
    int emNum;                      /* 0x508 listed enemies */
    int kindNum;                    /* 0x50C kinds with at least one listed enemy */
    int unk510;                     /* 0x510 wait, raised by func_00292018 */
    int slotWait;                   /* 0x514 SetSlotWait */
    unsigned char darkWorld;        /* 0x518 DarkWorldCk */
    char unk519[7];
    cVec unk520;                    /* 0x520 position stored with unk530 */
    int unk530;                     /* 0x530 wait that goes with unk520 */
    int dropMiss;                   /* 0x534 random drops missed in a row (0x2925F0) */
    signed char bigHitEffWait;      /* 0x538 SetBigHitEffWait */
    signed char unk539;             /* 0x539 wait, func_00292F18 */
    signed char unk53A;             /* 0x53A wait */
    signed char plBombHit;          /* 0x53B SetPlBombHit */
    signed char plCatched;          /* 0x53C SetPlCatched */
    signed char plSorry;            /* 0x53D SetPlSorry */
    signed char unk53E;
    signed char tick;               /* 0x53F count, signed (0x294A28); reset: random 0..4 */
    signed char unk540;             /* 0x540 wait */
    signed char unk541;             /* 0x541 wait */
    short unk542;                   /* 0x542 wait, func_00294A88 */
    float unk544;                   /* 0x544 wait, counted down by speedRate */
    float speedRate;                /* 0x548 SetSpeedRate, back to 1.0 every frame */
    int unk54C;
    int turnBehind;                 /* 0x550 set to 2 by func_00292F70: the target is behind the player */
    int turnPlus;                   /* 0x554 set to 2: it is to the player's positive-turn side */
    int turnMinus;                  /* 0x558 set to 2: it is to the other side */
    int nextNo;                     /* 0x55C getNextNo */
    cEmActor *unk560[5];            /* 0x560 */
    cEmActor *specialEm[EM_SPECIAL_NUM];  /* 0x574 emNo 0x274, then 0x270..0x273 */
    cEmActor *unk588[4];            /* 0x588 */
    char unk598[4];
    float unk59C;                   /* 0x59C yaw of the pair's attack (0x22CA5C, 0x22D4B8) */
    unsigned char unk5A0;           /* 0x5A0 Main: unk5A3 == 3 */
    unsigned char unk5A1;           /* 0x5A1 Main: unk5A4 == 3 */
    unsigned char unk5A2;           /* 0x5A2 Main: unk5A5 != 0 */
    unsigned char unk5A3;           /* 0x5A3 bits */
    unsigned char unk5A4;           /* 0x5A4 bits */
    unsigned char unk5A5;           /* 0x5A5 bits */
    char unk5A6[2];
    int lastItem;                   /* 0x5A8 the last kind CreateItem drew (0x2929A0) */
    cOmbb *unk5AC[COMBB_ROOM_NUM];  /* 0x5AC the room's bombs, filled by func_00294898 */
    char unk5B4;
    unsigned char unk5B5;           /* 0x5B5 */
} cEmManage;

/* The nearest cEma2 within radius of pos, or 0 (0014a038.c). */
struct cEma2 *cEmManage_findEma2Near(cEmManage *self, cVec *pos, float radius);

#define EMMANAGE_OFFSET(field) ((int)&((cEmManage *)0)->field)
typedef char SET_EM_DATA_chk_size[sizeof(SET_EM_DATA) == 0x34 ? 1 : -1];
typedef char SET_EM_DATA_chk_pos[(int)&((SET_EM_DATA *)0)->pos == 0x10 ? 1 : -1];
typedef char SET_EM_DATA_chk_flags[(int)&((SET_EM_DATA *)0)->flags == 0x24 ? 1 : -1];
typedef char cEmSlot_chk_size[sizeof(cEmSlot) == 0x14 ? 1 : -1];
typedef char cEmManage_chk_top[EMMANAGE_OFFSET(list.top) == 0x500 ? 1 : -1];
typedef char cEmManage_chk_vec[EMMANAGE_OFFSET(unk520) == 0x520 ? 1 : -1];
typedef char cEmManage_chk_miss[EMMANAGE_OFFSET(dropMiss) == 0x534 ? 1 : -1];
typedef char cEmManage_chk_wait[EMMANAGE_OFFSET(bigHitEffWait) == 0x538 ? 1 : -1];
typedef char cEmManage_chk_rate[EMMANAGE_OFFSET(speedRate) == 0x548 ? 1 : -1];
typedef char cEmManage_chk_turn[EMMANAGE_OFFSET(turnBehind) == 0x550 ? 1 : -1];
typedef char cEmManage_chk_no[EMMANAGE_OFFSET(nextNo) == 0x55C ? 1 : -1];
typedef char cEmManage_chk_special[EMMANAGE_OFFSET(specialEm) == 0x574 ? 1 : -1];
typedef char cEmManage_chk_flags[EMMANAGE_OFFSET(unk5A0) == 0x5A0 ? 1 : -1];
typedef char cEmManage_chk_last[EMMANAGE_OFFSET(lastItem) == 0x5A8 ? 1 : -1];
typedef char cEmManage_chk_5ac[EMMANAGE_OFFSET(unk5AC) == 0x5AC ? 1 : -1];
typedef char cEmManage_chk_5b5[EMMANAGE_OFFSET(unk5B5) == 0x5B5 ? 1 : -1];

/* Takes slot out of the list. Does nothing for a null slot. */
static __inline__ void cEmList_unlink(cEmList *list, cEmSlot *slot)
{
    cEmSlot *prev;
    cEmSlot *next;

    if (slot != 0) {
        prev = slot->prev;
        next = slot->next;
        if (prev == 0)
            list->top = next;
        else
            prev->next = next;
        if (next == 0)
            list->last = prev;
        else
            next->prev = prev;
    }
}

/* The game's one enemy manager. */
extern cEmManage D_005864F0;

/* Methods, in address order. */
cEmSlot *cEmManage_constructSlot(cEmSlot *slot);
void cEmManage_clearSlot(cEmSlot *slot);
void cEmManage_setSlot(cEmSlot *slot, cEmActor *em, int kind);
cEmManage *cEmManage_construct(cEmManage *self);
void cEmManage_reset(cEmManage *self);
void cEmManage_Main(cEmManage *self);
cEmActor *cEmManage_EntryEm(cEmManage *self, SET_EM_DATA *data, int kind, void *parent);
int cEmManage_ReleaseEm(cEmManage *self, cEmActor *em);
cEmActor *cEmManage_GetEm(cEmManage *self, unsigned char entryNo);
void cEmManage_ReleaseEmAll(cEmManage *self);
int cEmManage_findFreeSlot(cEmManage *self);
int cEmManage_countKind(cEmManage *self, int kind);
int cEmManage_countEmNearerPlayer(cEmManage *self, cEmActor *skip);
int cEmManage_ChkActiveEm(cEmManage *self, cEmActor *em);
int func_002919C0(cEmManage *self, int unused, int emNo);
/* Search for a target in front of pos within range and angle, skipping skip
 * (0, the calling enemy, or the player's enemy at pl00 0x690): the object found (callers use it as
 * a cGameObj or a cEm00), or 0 (assembly). skip is a cObj as in cEmManage_GetTargetNear; only bit 0
 * of flag is kept (andi at 0x2910D4). */
void *func_00291010(cEmManage *self, cVec *pos, float dir, float range, float angle,
                    struct cObj *skip, int mode, int flag);
/* The nearest target to pos within range and angle of dir, skipping skip (0, or
 * the previous result), or 0 (assembly). Retail:
 * GetTargetNear__9cEmManageG4cVecfffP4cObjUi. */
struct cGameObj *cEmManage_GetTargetNear(cEmManage *self, cVec *pos, float dir, float range,
                                         float angle, struct cObj *skip, unsigned int flag);
/* The nearest enemy that can be angered within 2 of pos in height, range on the ground plane and
 * angle of heading dir, or 0. Retail: SetEmAnger__9cEmManageG4cVecfff. */
struct cGameObj *cEmManage_SetEmAnger(cEmManage *self, cVec *pos, float dir, float range,
                                      float angle);
int cEmManage_DarkWorldCk(cEmManage *self);
/* The dark world check (00291d48.c). */
void func_00291D48(cEmManage *self);
int func_00291FD8(cEmManage *self);
void func_00291FE8(cEmManage *self, cVec *pos, int wait);
void func_00292018(cEmManage *self, int wait);
void cEmManage_SetSlotWait(cEmManage *self, int wait);
/* What request stands for: below 0x900 itself, 0x900 to 0x93F ITEM_GOD_REEL, 0x9C2 ITEM_GOLD_BOX,
 * the others from 0x940 to 0x9FF themselves, 0xA00 to 0xAFF ITEM_SKILL, and from 0xB00 up
 * ITEM_RANDOM. self isn't read. */
int func_00292048(cEmManage *self, int request);
/* CreateItem__9cEmManageRC4cVec6eObjIdUi. Creates the item actor kind, or what an ITEM_* request
 * asks for, at pos and returns it, or 0 when it creates none. mode only matters to ITEM_RANDOM's
 * roll and to items drawn at random. 2 skips the roll. The gold a missed roll can give is
 * ITEM_GOLD_200_B for 0, else ITEM_GOLD_200. A draw can turn into 1000 or 2000 gold for 0, else
 * into 200 (500 for ITEM_DRAW), but after four continues it can't, except on hard (0x292804 to
 * 0x2928BC).
 * The callers pass 0, but for the 1 at 0x273EA4. */
struct cGameObj *cEmManage_CreateItem(cEmManage *self, const cVec *pos, int kind,
                                      unsigned int mode);
cEmActor *func_00292C28(cEmManage *self, const cVec *pos);
void cEmManage_setBigHitEff(cEmManage *self);
void cEmManage_SetBigHitEffWait(cEmManage *self, int wait);
int cEmManage_CkBigHitEffWait(cEmManage *self);
int func_00292F18(cEmManage *self);
/* When pos is 1.8 to 5 units from the player in the ground plane, sets
 * turnBehind (more than 135 degrees off the player's heading) or turnPlus or
 * turnMinus (more than 45 degrees to that side); otherwise it sets nothing. */
void func_00292F70(cEmManage *self, cVec *pos);
void cEmManage_SetSpeedRate(cEmManage *self, float rate);
float cEmManage_GetSpeedRate(cEmManage *self);
int cEmManage_getNextNo(cEmManage *self);
/* Draw a limit in 0..maxVal-1; one call in four first zeroes tick. 1 once tick has reached the
 * limit (tick is zeroed), else count up and 0 (001365b8.c). */
int TickObj_stepToLimit(cEmManage *self, unsigned int maxVal);
void Obj293_SetByte_53A_2(cEmManage *self);
void cEmManage_SetPlBombHit(cEmManage *self);
int cEmManage_CkPlBombHit(cEmManage *self);
void cEmManage_SetPlCatched(cEmManage *self);
int cEmManage_CkPlCatched(cEmManage *self);
void cEmManage_SetPlSorry(cEmManage *self);
int cEmManage_CkPlSorry(cEmManage *self);
cEmSlot *cEmManage_getTop(cEmManage *self);
void Obj293_OrByte_5A3(cEmManage *self, unsigned int bits);
void Obj293_ClearBytes_5A0_5A3(cEmManage *self);
void Obj293_OrByte_5A4(cEmManage *self, unsigned int bits);
void Obj293_OrByte_5A5_1(cEmManage *self);
void func_00293760(cEmManage *self, cEmActor *em);
void func_00294898(cEmManage *self, cOmbb *bomb);
cOmbb *func_002948C8(cEmManage *self, unsigned int no);
void func_00294968(cEmManage *self, float wait);
int func_00294970(cEmManage *self);
void func_002949C8(cEmManage *self);
int func_00294A68(cEmManage *self);
int func_00294A78(cEmManage *self);
void func_00294A88(cEmManage *self);

/* The sound bank for a stand-in enemy whose data is loaded, 0xFFFF when there is none. out, unless
 * it is 0, receives its actor id and the bank (0014a910.c). */
int cEmManage_pickStandInEm(cEmManage *self, SET_EM_DATA *out);

/* cEmManage_reset (001b5160.c). */
void func_00290230(cEmManage *self);

#endif /* GODHAND_CEMMANAGE_H */
