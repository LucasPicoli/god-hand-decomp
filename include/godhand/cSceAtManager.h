/* include/godhand/cSceAtManager.h - the attack/hit-box manager and its units.
 *
 * cSceAtManager keeps a list of cSceAtUnit records (one per attack hit box).
 * Its methods look a unit up by a 16-bit id, then act on the unit. The
 * dispatch table D_003C2650 holds one handler per unit type, 8 bytes per
 * entry, the function pointer first.
 *
 * Method names come from the retail symbol table. Field names are ours, taken
 * from the methods that read and write them. Offsets are exact. A field we
 * can't name yet stays as unkNN padding.
 */
#ifndef GODHAND_CSCEATMANAGER_H
#define GODHAND_CSCEATMANAGER_H

#include "godhand/cArea.h"
#include "godhand/cVecType.h"

#define SCEAT_ID_NONE      0xFFFFF   /* "no unit" id in getUnit */
#define SCEAT_ON_RESET     0xFF      /* argument the type handler gets */
#define SCEAT_UNIT_NO_ID      0xFFFF
#define SCEAT_UNIT_TYPE_NOTIFY 9         /* type of the units func_002C0E20 and func_002C0E60 are
                                          * told about when they turn on or off */
#define SCEAT_UNIT_TYPE_MARK  1          /* type of the placed units that carry a spawn record */

/* What a type 3 unit (func_002C21A0) keeps at 0x5C, where most types keep a position. */
typedef struct cSceAtFlagCmd {
    unsigned char kind;                 /* 0x00 0 = D_00747A8C, 2 = the save record */
    unsigned char on;                   /* 0x01 1 = set, else clear */
    unsigned short bit;                 /* 0x02 0..63 */
} cSceAtFlagCmd;

/* What a type 6 unit keeps there: the action button's handler and its argument (0x2C1910,
 * 0x2C1918). */
typedef struct cSceAtButtonCmd {
    void (*handler)();                  /* 0x00 */
    char unk04[4];
    int arg;                            /* 0x08 */
} cSceAtButtonCmd;

typedef struct cSceAtUnit {
    unsigned int link;                  /* 0x00 tagged link to the next unit, see SCEAT_LINK_* */
    cArea area;                         /* 0x04 shape and centre */
    unsigned char flags;                /* 0x34 bit 0: enabled */
    unsigned char type;                 /* 0x35 index into the handler table */
    unsigned short id;                  /* 0x36 SCEAT_UNIT_NO_ID until registered */
    unsigned char param38;              /* 0x38 from cSceAtUnit_AtInit; func_002C1AE0 tests the
                                         * first area when it is nonzero, and checks the player's
                                         * yaw when bit 0x2 is set */
    unsigned char listNo;               /* 0x39 the manager's list it is linked in (0x2C0F90);
                                         * 8 at init */
    unsigned char actType;              /* 0x3A cSceAtUnit_ActTypeSet */
    unsigned char hitKind;              /* 0x3B current hit kind; from cSceAtUnit_AtInit */
    int dataC;                          /* 0x3C */
    int data40;                         /* 0x40 */
    char data44;                        /* 0x44 */
    /* For func_002C1AE0; the angles are in 2-degree steps. */
    signed char ang;                    /* 0x45 heading (0x2C1B24) */
    signed char arc;                    /* 0x46 how far the player's yaw may be from it */
    signed char angOfs;                 /* 0x47 added to it when flags has 0x20 */
    struct cGameObj *obj;               /* 0x48 its yaw turns the heading (0x2C1B4C) */
    short part;                         /* 0x4C the part of obj to take the yaw from, < 0 for
                                         * obj itself (0x2C1B58) */
    unsigned char prevHitKind;          /* 0x4E hit kind before the last change */
    char unk4F;
    unsigned int frameFlags;            /* 0x50 see SCEAT_FRAME_* */
    unsigned char actArg;               /* 0x54 cSceAtUnit_ActTypeSet, 0x31 at init */
    char unk55[7];
    union {
        float pos[3];                   /* 0x5C world position */
        cSceAtFlagCmd flagCmd;          /* 0x5C type 3 (addiu at 0x2C21BC) */
        cSceAtButtonCmd buttonCmd;      /* 0x5C type 6 */
    };
    char unk68[0x11];
    unsigned char spawnIdx;             /* 0x79 index into the spawn table */
    unsigned char spawnOn;              /* 0x7A 1 = unit is placed from the table */
    char unk7B;
    unsigned char typeData[2];          /* 0x7C type 8: hit kinds for event bits 0x10 (the
                                         * player came in) and 0x20 (the player left) */
    char unk7E[0x9C - 0x7E];
} cSceAtUnit;                           /* 0x9C (0x2C0D50) */

typedef char cSceAtUnit_chk_size[(sizeof(cSceAtUnit) == 0x9C) ? 1 : -1];
typedef char cSceAtUnit_chk_typeData[((int)&((cSceAtUnit *)0)->typeData == 0x7C) ? 1 : -1];

typedef struct cSceAtTypeEnt {
    int (*handler)(cSceAtUnit *unit, int arg);    /* 0x0 result unused by callers */
    unsigned char repeat;               /* 0x4 1: runs even when a unit's handler has already
                                         * returned 1 (0x2C1980) */
    char unk5[3];
} cSceAtTypeEnt;

typedef struct cSceAtManager {
    int enabled;                        /* 0x00 0 = manager not running */
    char unk04[0x58];
    unsigned int unitList;              /* 0x5C head of the tagged unit list */
    /* What the type 5, 7 and 8 handlers leave here; cSceAtManager_clearCursor and
     * func_002C0F90 (0x2C1230) clear it. */
    cSceAtUnit *type5Unit;              /* 0x60 (0x2C23EC) */
    unsigned char hitKind;              /* 0x64 one of a type 8 unit's typeData bytes */
    char unk65[3];
    float *type7Pos;                    /* 0x68 a type 7 unit's pos (0x2C240C) */
    unsigned char *type7Data;           /* 0x6C and its typeData (0x2C2408) */
    float *type8Pos;                    /* 0x70 a type 8 unit's pos (0x2C2434) */
} cSceAtManager;                        /* 0x74 to 0xA0: D_005FEB00 is another object */

typedef char cSceAtManager_chk_type5Unit[((int)&((cSceAtManager *)0)->type5Unit == 0x60) ? 1 : -1];
typedef char cSceAtManager_chk_hitKind[((int)&((cSceAtManager *)0)->hitKind == 0x64) ? 1 : -1];
typedef char cSceAtManager_chk_type7Pos[((int)&((cSceAtManager *)0)->type7Pos == 0x68) ? 1 : -1];
typedef char cSceAtManager_chk_type7Data[((int)&((cSceAtManager *)0)->type7Data == 0x6C) ? 1 : -1];
typedef char cSceAtManager_chk_type8Pos[((int)&((cSceAtManager *)0)->type8Pos == 0x70) ? 1 : -1];

/* cSceAtUnit.flags */
#define SCEAT_FLAG_ENABLED  0x1
#define SCEAT_FLAGS_INIT    0x3         /* enabled plus one more bit */
#define SCEAT_FLAG_NO_TURN  0x10        /* the area doesn't turn with obj (0x2C1E7C) */
#define SCEAT_FLAG_ANG_OFS  0x20        /* it turns to obj's yaw plus angOfs (0x2C1E94) */

/* cSceAtUnit.frameFlags, set by func_002C1618 as it checks the
 * player against each unit's area. Once a frame func_002C1540 copies
 * SCEAT_FRAME_NOW into SCEAT_FRAME_PREV and clears it, SCEAT_FRAME_TRG,
 * SCEAT_FRAME_HANDLED and SCEAT_FRAME_UNK26. */
#define SCEAT_FRAME_NOW       0x80000000  /* the player is inside the unit's area */
#define SCEAT_FRAME_PREV      0x40000000  /* the player was inside it the frame before */
#define SCEAT_FRAME_ENTER     0x20000000  /* inside it now and not the frame before */
#define SCEAT_FRAME_LEAVE     0x10000000  /* inside it the frame before and not now */
#define SCEAT_FRAME_TRG       0x08000000  /* inside it when pad trigger bit 0 (trg) fired */
#define SCEAT_FRAME_HANDLED   0x02000000  /* the unit's type handler ran */
/* func_002C1618 adds 0x40 to the handler's event bits when this is set; nothing
 * found sets it, so what it means isn't known yet. */
#define SCEAT_FRAME_UNK26     0x04000000

/* Event bits func_002C1618 hands a unit's handler; cSceAtUnit.hitKind says which of them the unit
 * answers to. */
#define SCEAT_EV_ALWAYS   0x01
#define SCEAT_EV_TRG      0x02          /* pad trigger bit 0 (GameWork.trg) */
#define SCEAT_EV_UNK04    0x04          /* bit 0 of GameWork.unk178 */
#define SCEAT_EV_ENTER    0x10          /* SCEAT_FRAME_ENTER */
#define SCEAT_EV_LEAVE    0x20          /* SCEAT_FRAME_LEAVE */
#define SCEAT_EV_UNK40    0x40          /* SCEAT_FRAME_UNK26 */
/* The other two bits of hitKind: the unit sets the action button (0x2C18DC), and it is turned off
 * once its handler has run (0x2C19B8). */
#define SCEAT_HIT_BUTTON  0x08
#define SCEAT_HIT_ONCE    0x80

/* A unit-list word is a tagged link: SCEAT_LIST_END ends the list, the low
 * 31 bits give the address of the next unit, and SCEAT_LINK_UNIT is set on a
 * link that points at a unit. */
#define SCEAT_LIST_END   0xFFFFFFFF
#define SCEAT_LINK_UNIT  0x80000000
#define SCEAT_LINK_ADDR  0x7FFFFFFF

/* getUnitList returns the list head as a unit: the head word sits where a
 * unit keeps its link, so getNextUnit can start from it. getNextUnit's
 * self is unused. */
cSceAtUnit *cSceAtManager_getUnitList(cSceAtManager *self);
cSceAtUnit *cSceAtManager_getNextUnit(cSceAtManager *self, cSceAtUnit *e);

/* The unit with id id, or 0. */
cSceAtUnit *cSceAtManager_getUnit(cSceAtManager *self, int id);

/* Turn off the unit whose id is the low 16 bits of id. 0 when the manager isn't running or there
 * is no such unit. */
int cSceAtManager_SetDisableById(cSceAtManager *self, int id);

/* Put unit's hit kind back to the one before its last change and clear its
 * data (dataC, data44). self is unused. */
void cSceAtManager_AtDataReset(cSceAtManager *self, cSceAtUnit *unit);

/* Runs the type handler of each unit the player is in or has just left; a unit with hitKind bit 0x8
 * sets the action button instead. 1 when a handler returned 1, else 0 (002c1618.c). */
int func_002C1618(cSceAtManager *self);

/* 1 when the unit is on. */
int func_002C0E68(cSceAtUnit *unit);
/* Turn the unit off; func_002C1618 and cSceAtManager_SetDisable pass 0 as arg, which isn't read
 * (csceatunit_setdisable.c). */
void cSceAtUnit_SetDisable(cSceAtUnit *unit, int arg);
/* 0 while key input is stopped, else 1. Neither parameter is read; func_002C1618 passes them
 * (0x2C18E4, 0x2C18EC). */
int func_002C1CC8(cSceAtManager *self, cSceAtUnit *unit);

/* Clear type5Unit to type8Pos, then run func_002C1618; nothing
 * while bit 0x100000 of D_00747A78 is set. */
void cSceAtManager_clearCursor(cSceAtManager *self);

/* The centre and extent of the first enabled type 0xC unit whose area shape hits; either out may be
 * 0. 1 if found. */
int FindEntityAtPosition_2C2638(cSceAtManager *self, void *shape, void *centerOut,
                                float *extentOut);

/* Age every unit's frame flags (SCEAT_FRAME_*). */
void func_002C1540(cSceAtManager *self);

/* ang brought back into -pi..pi by whole turns. self isn't read. Assembly. */
float func_002C31D0(cSceAtManager *self, float ang);

/* Whether the unit's area is hit at areaA (when param38 is nonzero) or else areaB, turned away
 * again when param38 has bit 0x2 and the player's yaw is more than arc from the heading
 * (002c1ae0.c). */
int func_002C1AE0(cSceAtManager *self, cSceAtUnit *unit, float *areaA, float *areaB);

/* out = the area of unit e, moved with its object or part (002c1d68.cc). */
void func_002C1D68(cSceAtManager *self, cArea *out, cSceAtUnit *e);

/* The landing point and heading of the jump point unit whose area holds pos; 1 if found. */
int cSceAtManager_findJumpPoint(cSceAtManager *self, cVec *pos, cVec *point, float *heading);

extern cSceAtManager D_005FEA60;

/* 0 when bit is set in the bit array at p + 0x68, else 1 (002919c0.c). */
int func_002C3190(char *p, unsigned char bit);

extern char D_0044C230[];               /* name of the room data's jump point table */

extern cSceAtTypeEnt D_003C2650[];

/* Type 3's handler: set or clear one flag bit. */
int func_002C21A0(cSceAtUnit *unit, int arg);

/* Turn the unit with id on; 0 when the manager is disabled or has no such unit. */
int cSceAtManager_SetEnable_2C2950(cSceAtManager *self, unsigned short id);
/* Delete the eight objects at +0x74. Its unit views the manager as a SlotOwner. */
struct SlotOwner;
void SlotOwner_freeSlots(struct SlotOwner *self);

/* The first enabled unit of type 0xB whose area pos is in: 1, with its position in out unless out
 * is 0; else 0 (002c2138.c). */
int FindNodeByHit_2C2490(cSceAtManager *self, const cVec *pos, cVec *out);

struct AtMgr;
/* Rebuild the room's trigger lists (002c0f90.c). */
void func_002C0F90(struct AtMgr *self);

#endif
