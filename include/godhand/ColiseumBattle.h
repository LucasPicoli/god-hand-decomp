/* include/godhand/ColiseumBattle.h - the coliseum (fighting ring) result screen.
 *
 * ColiseumBattle runs the scene that follows a fighting-ring match: it counts
 * the prize money up, sets the cleared-ring flags in the save record and fades
 * to the next room. The object is a state machine (state/timer) wrapped
 * around one embedded UI object at 0x60 that the func_001F28C0 family drives.
 *
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. Fields nobody has named stay as unkNNN padding. The object size
 * is not known, so there is no size check, only the offsets below.
 */
#ifndef GODHAND_COLISEUMBATTLE_H
#define GODHAND_COLISEUMBATTLE_H

#include "godhand/bitWord.h"

/* flags bits */
#define COLISEUM_FLAG_ENTERED   0x01    /* result screen started */
#define COLISEUM_FLAG_FADE      0x02    /* a screen fade is running */
#define COLISEUM_FLAG_CTRL_OFF  0x04    /* player control is switched off */
#define COLISEUM_FLAG_BONUS     0x10    /* final ring cleared this visit */

#define COLISEUM_UI_SIZE        0xB00

/* The enemy list the arena keeps: a node per enemy object. */
/* One g++ 2.x vtable slot: this-adjust, index, function. */
typedef struct ColiseumVtEnt {
    short delta;
    short index;
    void (*pfn)(void *self);
} ColiseumVtEnt;

#define COLISEUM_EM_KIND_FIRST   0x200  /* object kinds 0x200..0x2FF are enemies */
#define COLISEUM_EM_KIND_END     0x300
#define COLISEUM_EM_KIND_BOSS    0x2A0  /* 0x2A0..0x2FF are bosses */
#define COLISEUM_EM_VSLOT_DEFEAT 27     /* vtable slot at +0xD8 */

typedef struct ColiseumEm {
    char unk00[0xF0];
    struct cVec *pos;           /* 0x0F0 */
    char unkF4[0x214 - 0xF4];
    ColiseumVtEnt *vt;          /* 0x214 */
    char unk218[0xE6];
    unsigned short kind;        /* 0x2FE */
    char unk300[0x24A];
    short hp;                   /* 0x54A */
} ColiseumEm;

typedef struct ColiseumEmNode {
    int unk00;
    struct ColiseumEmNode *next;    /* 0x04 */
    ColiseumEm *em;                 /* 0x08 */
} ColiseumEmNode;

/* The fighting-ring rules record, copied from a 0x28-byte table row when the
 * scene starts. -1 in a *Lv field means "leave the player's value alone". */
typedef struct ColiseumRing {
    short ringNo;               /* 0x00 */
    unsigned short room;        /* 0x02 the room the ring is in (0x1F3E98) */
    unsigned short stage;       /* 0x04 passed to cCoreSave_ckClearStage (0x1F45B0) */
    unsigned char unk06;        /* 0x06 func_001F3930 puts it in D_00586AA4 */
    char unk07;
    short gameLevel;            /* 0x08 */
    short unk0A;                /* 0x0A */
    int timeLimit;              /* 0x0C seconds, 0 = untimed */
    int prize;                  /* 0x10 gold */
    short vitalLv;              /* 0x14 life upgrade level */
    short vitalPct;             /* 0x16 starting life, percent */
    short heatLv;               /* 0x18 heat gauge level */
    char unk1A[2];
    float heatPct;              /* 0x1C starting heat, percent */
    short statLv;               /* 0x20 byte 156 of the save record */
    unsigned char godItemNum;   /* 0x22 god items handed out */
    char unk23;
    int bgm;                    /* 0x24 */
} ColiseumRing;

/* The block at D_00568240. */
typedef struct ArenaResult {
    unsigned int flags;                 /* 0x00 0x8 while a Kurohuku battle runs (0x2C4A94) */
    char unk04[0x10 - 0x04];
    short rankA;                        /* 0x10 */
    short rankB;                        /* 0x12 */
    char unk14[4];
    ColiseumRing pick;                  /* 0x18 the ring picked */
} ArenaResult;

/* Bit number bit of flags. A helper is our guess; with TestBit in place in func_002C02E8, 8 words
 * differ (of 177). */
static __inline__ unsigned char ArenaResult_testFlag(const ArenaResult *self, int bit)
{
    return TestBit((const int *)&self->flags, bit); /* (const int *): TestBit takes the word so */
}

typedef struct ColiseumBattle {
    char unk00[4];
    int mode;                   /* 0x004 handed back to the caller when done */
    int state;                  /* 0x008 */
    int unk0C;                  /* 0x00C */
    int timer;                  /* 0x010 frames left in this state */
    char unk14[0x40];
    unsigned int flags;         /* 0x054 COLISEUM_FLAG_* */
    char unk58[8];
    char ui[COLISEUM_UI_SIZE];  /* 0x060 embedded result UI object */
    ColiseumRing ring;          /* 0xB60 */
    int downNum;                /* 0xB88 enemies knocked down: enemyNum less the live ones */
    int enemyNum;               /* 0xB8C enemies spawned so far */
    int unkB90;                 /* 0xB90 */
    int phase;                  /* 0xB94 */
    float countdown;            /* 0xB98 frames left on the clock */
    int unkB9C;                 /* 0xB9C */
    int phaseTimer;             /* 0xBA0 */
    int prizeLeft;              /* 0xBA4 bonus gold still to pay out */
    int prizeSteps;             /* 0xBA8 thousands of gold left to count up */
    unsigned int deadMask;      /* 0xBAC bit N: wave enemy N already counted as defeated */
    struct cDamageGive *give[6]; /* 0xBB0 func_001EFED0's damage gives */
    unsigned int giveNext;      /* 0xBC8 the next give to use, up to 6 */
    char unkBCC[4];
    unsigned char vec[9][16];   /* 0xBD0 cleared by the constructor */
    int unkC60;
    union {                     /* 0xC64 cleared by Initialize */
        int unkC64[30];         /* wave enemy entries */
        char *piece[30];        /* objects the ring hooks create */
    };
} ColiseumBattle;

extern ColiseumEmNode *D_005869F0;      /* live enemy list head */
struct cEm00;
extern int cEmBase_checkDeadFlag(struct cEm00 *em);
extern int IsEntryActive_1C2490(int entry);

extern ColiseumVtEnt D_003BE570[];
extern ColiseumVtEnt D_003BE710[];

struct cGameObj;
/* While giveNext is below 6, takes give[giveNext]: when it is set, plays an effect and two sounds
 * at pos and arms it there with dir as its hit vector; either way giveNext goes up (0x1EFED0). */
void func_001EFED0(ColiseumBattle *self, struct cVec *pos, struct cVec *dir);
/* Line test from (0, 1, 0) towards obj; a hit within radius of it goes to func_001EFED0
 * (001f00e8.c). */
void func_001F00E8(ColiseumBattle *self, struct cGameObj *obj, float radius);
/* func_001F00E8 on obj when it is alive (001365b8.c). */
void NamedHit_applyLevel(ColiseumBattle *self, struct cGameObj *obj);

#endif
