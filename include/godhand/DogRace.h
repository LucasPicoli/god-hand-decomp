/* include/godhand/DogRace.h - the dog-race casino game.
 *
 * DogRace runs five racing dogs. Each dog is a 0x40-byte DogRaceDog that
 * holds the spawned object, its stat record (copied from a table row) and
 * the rolled race values. The scene state machine and its UI sit behind
 * the dogs: the result screen at 0x210 and two more displays after it.
 *
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. Fields nobody has named stay as unkNN padding.
 */
#ifndef GODHAND_DOGRACE_H
#define GODHAND_DOGRACE_H

#include "godhand/bitWord.h"
#include "godhand/cIDBase.h"
#include "godhand/CustomIDWork.h"
#include "godhand/cOm71.h"
#include "godhand/cVec.h"

#define DOGRACE_DOG_NUM     5
#define DOGRACE_ODDS_BASE   0x3E8   /* payout base, 0x7D0 after the game was cleared */
#define DOGRACE_ODDS_CLEAR  0x7D0

struct cCamera;

/* Bits of DogRaceDog.flags (0x30). */
#define DOGRACE_DOG_F_RUNNING 0x2   /* the dog has started running */
#define DOGRACE_DOG_F_CHANGED 0x4   /* its motion step is set to stats.changeStep (0x1EBB40) */
#define DOGRACE_DOG_F_TRIPPED 0x8   /* it has fallen (0x1EBDCC) */

/* A dog's stat record, one row of the 0x24-byte table entry it spawns from. */
typedef struct DogRaceStats {
    int unk00;
    int grade;                  /* 0x04 the start delay in frames, counted down when the race
                                 * starts (DogRace_startDogs); when the dog is rolled, 16 or more
                                 * becomes 30, and below 16 it becomes 30 with a chance of
                                 * 2 * grade in 100; each point takes 10 off the dog's power */
    float speed;                /* 0x08 scaled by speedRate at spawn */
    float changeZ;              /* 0x0C the dog's motion step changes once its z is at or below
                                 * this minus 30 (func_001EBA20) */
    float changeStep;           /* 0x10 the motion step set there; scaled by speedRate at
                                 * spawn */
    float unk14;                /* 0x14 may be rolled again at spawn; a dog trips once its z is
                                 * below this, never when 0 (0x1EBCDC, 0x1EBDB0) */
    unsigned int burstChance;   /* 0x18 percent */
    float rateMin;              /* 0x1C bounds of the speed roll */
    float rateMax;              /* 0x20 */
} DogRaceStats;                 /* 0x24 */

typedef struct DogRaceDog {
    struct cOm71 *obj;          /* 0x00 spawned object, 0 if the spawn failed */
    unsigned char no;           /* 0x04 index of the dog */
    char pad05[3];
    DogRaceStats stats;         /* 0x08 */
    int odds10;                 /* 0x2C payout odds times 10 (pays odds10 * bet / 10) */
    unsigned int flags;         /* 0x30 DOGRACE_DOG_F_* */
    int unk34;
    int power;                  /* 0x38 sort key, strongest first */
    float speedRate;            /* 0x3C */
} DogRaceDog;                   /* 0x40 */

typedef char DogRaceDog_size_check[sizeof(DogRaceDog) == 0x40 ? 1 : -1];

#define DOGRACE_UI_ELEM_NUM     6
#define DOGRACE_LIST_ELEM_NUM   0x1D
#define DOGRACE_RESULT_ELEM_NUM 0x2D

/* The three displays behind the dogs: a cIDBase at 0x10 and the CustomIDWork
 * elements it animates from 0x60. */

/* Bits of DogRaceUi.flags (0x000). */
#define DOGRACE_UI_F_INTRO  0x1     /* the intro runs: func_001ED848 tests it (0x1ED86C),
                                     * Panel_hideIcons clears it at the end (0x1ED834) */

/* The race's start panel at 0x1840. */
typedef struct DogRaceUi {
    int flags;                          /* 0x000 DOGRACE_UI_F_* */
    char unk004[0x10 - 0x4];
    cIDBaseObj id;                      /* 0x010 the elements' display */
    char unk058[0x60 - 0x10 - sizeof(cIDBaseObj)];
    CustomIDWork elem[DOGRACE_UI_ELEM_NUM]; /* 0x060 */
    int introStep;                      /* 0x348 func_001ED848's step, 0..5 */
    int introTimer;                     /* 0x34C frames left in the step */
} DogRaceUi;                            /* 0x350 */

typedef char DogRaceUi_size_check[sizeof(DogRaceUi) == 0x350 ? 1 : -1];
typedef char DogRaceUi_chk_introStep[(int)&((DogRaceUi *)0)->introStep == 0x348 ? 1 : -1];
typedef char DogRaceUi_chk_introTimer[(int)&((DogRaceUi *)0)->introTimer == 0x34C ? 1 : -1];

/* The race's list screen at 0x1B90. */
typedef struct DogRaceList {
    char unk000[0x10];
    cIDBaseObj id;                      /* 0x010 the elements' display */
    char unk058[0x60 - 0x10 - sizeof(cIDBaseObj)];
    CustomIDWork elem[DOGRACE_LIST_ELEM_NUM]; /* 0x060 */
    char unkE6C[0xE70 - 0xE6C];
} DogRaceList;                          /* 0xE70 */

typedef char DogRaceList_size_check[sizeof(DogRaceList) == 0xE70 ? 1 : -1];

/* The race's result screen at 0x210. */
typedef struct DogRaceResult {
    char unk000[0x10];
    cIDBaseObj id;                      /* 0x010 the elements' display */
    char unk058[0x60 - 0x10 - sizeof(cIDBaseObj)];
    CustomIDWork elem[DOGRACE_RESULT_ELEM_NUM]; /* 0x060 */
    int count;                          /* 0x162C the number CustomID_setArrowDisp shows, capped at its limit */
} DogRaceResult;                        /* 0x1630 */

typedef char DogRaceResult_size_check[sizeof(DogRaceResult) == 0x1630 ? 1 : -1];

typedef struct DogRace {
    char unk00[4];
    int step;                   /* 0x004 index into the race's step table */
    int phase;                  /* 0x008 position inside the current step */
    int unk0C;                  /* 0x00C */
    int timer;                  /* 0x010 frames left to wait, counted down by DogRace_wait */
    char unk14[0x54 - 0x14];
    int unk54;                  /* 0x054 */
    int payoutSteps;            /* 0x058 10-gold steps of the payout still to add */
    DogRaceDog dog[DOGRACE_DOG_NUM];    /* 0x05C */
    DogRaceDog *rank[DOGRACE_DOG_NUM];  /* 0x19C finishing order, winner first */
    char unk1B0[4];
    int sel;                    /* 0x1B4 the dog the cursor is on, 0..4 */
    int bet;                    /* 0x1B8 gold staked */
    int odds;                   /* 0x1BC */
    int payout;                 /* 0x1C0 gold won, counted down as it is paid */
    struct cModel *scroll[15];  /* 0x1C4 the scroll objects DogRace_Initialize looks up */
    struct cCamera *cam;        /* 0x200 the sub-screen camera func_001EB718 sets up */
    char unk204[0xC];
    DogRaceResult result;       /* 0x210 */
    DogRaceUi ui1;              /* 0x1840 */
    DogRaceList ui2;            /* 0x1B90 */
    int se[3];                  /* 0x2A00 the run step's three sounds: the handles cSnd_SeCall
                                 * returns (0x1EAA38, 0x1EAB34, 0x1EC88C), stopped at its end
                                 * (0x1EAD38..0x1EAD5C) */
    void *fileData;             /* 0x2A0C loaded data file, a heap block */
} DogRace;

typedef char DogRace_chk_se[(int)&((DogRace *)0)->se == 0x2A00 ? 1 : -1];
typedef char DogRace_chk_fileData[(int)&((DogRace *)0)->fileData == 0x2A0C ? 1 : -1];

/* Spawn dog n from a copy of stats: create its object, colour it and roll its speed and power; 0 if the object could not be made. */
int func_001EE780(DogRaceDog *dog, unsigned char n, DogRaceStats *stats);
/* Roll the five dogs, rank them, load the race data and set up the screens and camera. */
void DogRace_Load(DogRace *self);
/* The bet step: pick a dog and stake gold on it, or go back (001ea1f8.c). */
void func_001EA1F8(DogRace *self);
/* On a pad press while the pay prompt is on, pay 1000 gold (00159fc8.c). */
void cCoreSave_payGoldOnPress(DogRace *self);
/* The run step: from the fade-in to the last dog's finish (001ea830.cc). */
void func_001EA830(DogRace *self);
/* The result step: the picked dog wins or loses, the payout is counted into the gold total, then the race fades back to the menu. */
void func_001EB030(DogRace *self);
/* Start the dogs: each not yet running counts its start delay down, then runs. */
void DogRace_startDogs(DogRace *self);
/* Switch to the sub-screen camera, keep it in self->cam and aim it from eye at target. */
void func_001EB718(DogRace *self, cVec *eye, cVec *target);
/* Not decompiled; func_001EA830 passes the race to each (0x1EAB44, 0x1EAB3C, 0x1EAFE0). */
void func_001EBA20(DogRace *self);
void func_001EBC58(DogRace *self);
void func_001EC540(DogRace *self);
/* Start the run step's third sound (key 3) once the first dog by z has flag 0x4 (0x1EC854) and
 * keep its handle in se[2]; once per race (bit 0x800 of word 0x54, 0x1EC834). */
void func_001EC820(DogRace *self);
/* Move the race camera after the leading dog. */
void func_001EB7B8(DogRace *self);
/* The n-th of the five dogs sorted by the z of their position, smallest first (0x1EC4EC; a dog
 * with no object counts as the origin, 0x1EC460); 0 when n is 5 or more (0x1EC38C). */
DogRaceDog *func_001EC388(DogRace *self, unsigned char n);

/* DogRaceUi, DogRaceList and DogRaceResult set-up: set up the ID base (set 0x14, entry 2, 1 or 0) and the elements. */
void InitDogRaceUiIdWorks(DogRaceUi *self);
void InitDogRaceListIdWorks(DogRaceList *self);
void InitDogRaceResultIdWorks(DogRaceResult *self);

/* DogRaceUi methods. */
/* Hide elements 0..3, set introStep to 0 and clear DOGRACE_UI_F_INTRO. */
void Panel_hideIcons(DogRaceUi *self);
/* Start the intro: set DOGRACE_UI_F_INTRO and introStep to 0 (0x1ED7CC..0x1ED7D8). */
void Obj0000_Or_Field_0_Bit_1_Clear_Field_348_1ED7C8(DogRaceUi *self);
/* One frame of the intro; nothing while DOGRACE_UI_F_INTRO is clear. */
void func_001ED848(DogRaceUi *self);
/* Run the intro and the elements, then move the ID base. */
void func_001ED680(DogRaceUi *self);
/* Draw the ID base. */
void func_001ED6E0(DogRaceUi *self);
/* Show (show set) or hide element n, or all of them when n is DOGRACE_UI_ELEM_NUM. */
void func_001ED700(DogRaceUi *self, int n, int show);
/* Slide element 4 in or out for the given step, 0..3 (001edc28.c). */
void func_001EDC28(DogRaceUi *self, unsigned char step);
/* Move element 5 to the screen position of world, then show or hide it; nothing without a camera
 * (D_005CAFF0, 0x1EDDB4). */
void ScreenMarker_moveToWorldPos(DogRaceUi *self, cVec *world, int show);

/* DogRaceList methods; the char * and void * ones are not typed yet. */
/* Run the elements, then move the ID base. */
void func_001EDF80(DogRaceList *self);
/* Draw the background quad, then the ID base. */
void func_001EDFD8(DogRaceList *self);
/* Set element 0x12's (func_001EE2A8) or element 0x14's (func_001EE2C8) number. */
void func_001EE2A8(DogRaceList *self, int number);
void func_001EE2C8(DogRaceList *self, int number);
/* Show (a1 set) or hide elements 1..0x14 and 0x17..0x1C, then start the colour pulse of element 0x15 (a2 set) or 0x16 and show or hide it. */
void func_001EE2E8(void *a0, int a1, int a2);
/* Set element 28's local Y to row a1's (a1 below 5). */
void func_001EE6C8(char *a0, unsigned short a1);
/* Start (enabled set) or stop the sideways bob of element 28. */
void func_001EE730(DogRaceList *self, int enabled);
/* Set message messNo on elements 12+msgSlot and 23+msgSlot and move element 6+ySlot to row msgSlot's Y (both below 5). */
void CustomIDWork_setSlotMessAndPosY(char *self, unsigned char msgSlot, unsigned char ySlot, int messNo);

/* DogRaceResult methods; the char * ones are not typed yet. */
/* Run the elements, then move the ID base (001ecbf0.c). */
void func_001ECBF0(DogRaceResult *self);
/* Draw the screen (0012cf70.c). */
void func_001ECC48(DogRaceResult *self);
/* Put elements 0 and 36 at row idx's local Y (below 5; 00139910.c). */
void CustomID_placeByIndexB(DogRaceResult *self, unsigned short idx);
/* Set slot 0..4's two number elements to n / 10 and n % 10 (n capped at 999). */
void func_001ED050(char *self, unsigned short slot, int n);
/* Hide every element, then show those of result layout mode (0 or 1). */
void func_001ED178(DogRaceResult *self, unsigned char mode);
/* Set element 37's number. */
void func_001ED490(DogRaceResult *self, int number);
/* Set message messNo on elements 9+slot and 38+slot (slot below 5). */
void CustomIDWork_setSlotMessNo(char *self, unsigned short slot, int messNo);
/* Show min(count, limit) in element 32 and switch the arrows 0x22 and 0x23 by where it stands. */
void CustomID_setArrowDisp(DogRaceResult *self, int limit);
/* Store a1 in the result screen's count (0x162C). */
void SetField_162C_1ED488(char *a0, int a1);

/* With flag set, clear bit idx+1 and set bit idx+6 of word 0x54; otherwise, when both of entry
 * idx's objects in the table at 0x1C4 exist, turn them to pi/2 and -pi/2 (their word 0x104),
 * recalculate their parts, set bit idx+1 and clear bit idx+6 (idx below 5). */
void func_001EBE00(DogRace *self, unsigned short idx, int flag);

/* With flag set, set bits idx+1 and idx+6 of word 0x54; otherwise, when both of entry idx's
 * objects in the table at 0x1C4 exist, clear their word 0x104, recalculate their parts and clear
 * the two bits (idx below 5). */
void func_001EBF50(DogRace *self, unsigned short idx, int flag);

/* Copy the x, y and z of dog's object into pos, or the origin's when the dog has no
 * object. func_001EC388 inlines the same copy (0x1EC428-0x1EC480). */
static __inline__ void DogRaceDog_getPos(DogRaceDog *dog, cVec *pos)
{
    cVec origin;

    if (dog->obj != 0) {
        cVec_copy3(pos, dog->obj->base.pos);
    } else {
        cVec_set4(&origin, 0.0f, 0.0f, 0.0f, 1.0f);
        cVec_copy3(pos, &origin);
    }
}

/* Setters for the dog's object, if it has one. The helpers are our guess: each tests the object
 * itself (0x1EA27C, 0x1EA2B0, 0x1EA2D8, 0x1EA2F4 and 0x1EA320). */
static __inline__ void DogRaceDog_setPos(DogRaceDog *dog, const cVec *pos)
{
    if (dog->obj != 0) {
        cVec_copy3(dog->obj->base.pos, pos);
    }
}

static __inline__ void DogRaceDog_setRot(DogRaceDog *dog, const cVec *rot)
{
    if (dog->obj != 0) {
        cVec_copy3(&dog->obj->base.rot, rot);
    }
}

static __inline__ void DogRaceDog_setFlag4(DogRaceDog *dog)
{
    if (dog->obj != 0) {
        dog->obj->flags |= COM71_F_BIT2;
    }
}

/* Flag bit b of the dog; unsigned char, as DogRaceDog_startWait returns (001ebb78.c). The
 * helper is our guess; retail loads the word with lwu and shifts it with dsra (0x1EBA58,
 * 0x1EBA5C). */
static __inline__ unsigned char DogRaceDog_ckFlag(DogRaceDog *dog, int b)
{
    return ((long)dog->flags >> b) & 1;
}

/* Count the timer down; 1 once it has run out. */
static __inline__ unsigned char DogRace_wait(DogRace *self)
{
    if (self->timer != 0) {
        self->timer--;
        return 0;
    }
    return 1;
}

/* Swing the doors of every starting box whose request bit is set (001ec088.c). */
void func_001EC088(DogRace *self);
/* The n-th dog by the z of its position, smallest first; 0 when n is 5 or more (001ec388.cc). */
DogRaceDog *func_001EC388(DogRace *self, unsigned char n);

#endif
