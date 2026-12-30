/* include/godhand/TrackSet.h - TrackSet, the five tracked objects of the cockpit (DispMgr).
 *
 * This is retail's class cCockMiddleBoss: its method table D_0041E548 is stored
 * in the record at 0x141A2C, and the class's type string (0x41E580) follows the
 * table. The DispMgr keeps one at 0x1E90. func_0013F558 adds an object to it
 * unless tracking is off or the object opts out. cCockMiddleBoss_roomInit (slot
 * 0x41E564) loads the data and sets up the display and the five slots, and
 * func_00140638 (slot 0x41E574) draws them.
 *
 * Field names are ours, taken from the functions that read and write them.
 * Offsets are exact. A field we can't name yet stays as unkNN padding.
 */
#ifndef GODHAND_TRACKSET_H
#define GODHAND_TRACKSET_H

#include "godhand/cIDBase.h"
#include "godhand/cVecType.h"

#define TRACK_SLOT_NUM     5
#define TRACKSET_READY     0x80000000   /* flags: set by cCockMiddleBoss_roomInit (0x13F4DC) */

struct cOmBase;

/* One slot's display (cIDBase_initialize at 0x13F458). */
typedef struct TrackSlot {
    cIDBaseObj base;
    char unk48[0x50 - sizeof(cIDBaseObj)];
} TrackSlot;

/* 16 bytes copied as one, unaligned (ldl/ldr at 0x140A84). */
typedef struct TrackSlotRec {
    char unk0[0x10];
} TrackSlotRec;

typedef struct TrackSet {
    cIDBaseObj base;                    /* 0x000 (cIDBase_initialize at 0x13F40C) */
    char unk048[0x90 - sizeof(cIDBaseObj)];
    unsigned int flags;                 /* 0x090 TRACKSET_READY */
    char unk094[0xA0 - 0x94];
    void *data;                         /* 0x0A0 id data, 0 until loaded (0x13F364, 0x13F3B4) */
    char unk0A4[4];
    int state[TRACK_SLOT_NUM];          /* 0x0A8 */
    char unkBC[4];
    TrackSlot slot[TRACK_SLOT_NUM];     /* 0x0C0 */
    struct cOmBase *obj[TRACK_SLOT_NUM]; /* 0x250 */
    char unk264[0x270 - 0x264];
    cVec unk270[TRACK_SLOT_NUM];        /* 0x270 one vector per slot */
    float unk2C0[TRACK_SLOT_NUM];       /* 0x2C0 */
    float unk2D4[TRACK_SLOT_NUM];       /* 0x2D4 */
    float unk2E8[TRACK_SLOT_NUM];       /* 0x2E8 */
    unsigned short unk2FC[TRACK_SLOT_NUM]; /* 0x2FC */
    char unk306[0x308 - 0x306];
    TrackSlotRec unk308[TRACK_SLOT_NUM]; /* 0x308 */
    unsigned char count;                /* 0x358 slots in use */
    char unk359[3];
    TrackSlot *slotPtr[TRACK_SLOT_NUM]; /* 0x35C */
    int unk370[TRACK_SLOT_NUM];         /* 0x370 cleared by roomInit (0x13F498) */
    signed char wait;                   /* 0x384 func_00140718 returns while it is nonzero */
    char unk385[0x390 - 0x385];
} TrackSet;                             /* 0x390: func_00141678 builds it at DispMgr+0x1E90 and
                                         * the next display at +0x2220 */

typedef char TrackSlot_size_check[sizeof(TrackSlot) == 0x50 ? 1 : -1];
typedef char TrackSet_flags_check[(int)&((TrackSet *)0)->flags == 0x90 ? 1 : -1];
typedef char TrackSet_data_check[(int)&((TrackSet *)0)->data == 0xA0 ? 1 : -1];
typedef char TrackSet_state_check[(int)&((TrackSet *)0)->state == 0xA8 ? 1 : -1];
typedef char TrackSet_slotPtr_check[(int)&((TrackSet *)0)->slotPtr == 0x35C ? 1 : -1];
typedef char TrackSet_unk270_check[(int)&((TrackSet *)0)->unk270 == 0x270 ? 1 : -1];
typedef char TrackSet_size_check[sizeof(TrackSet) == 0x390 ? 1 : -1];

/* Add obj to the first free slot unless tracking is off or obj opts out. */
void func_0013F558(TrackSet *self, struct cOmBase *obj);
/* Draw the first `count` slots, stopping at an empty one, then the display itself. */
void func_00140638(TrackSet *self);
/* Rebuild the draw order (slotPtr) with slot sel first (00140718.c). */
void func_00140718(TrackSet *self, int sel, int force);
/* Take the finished actors out of the slots (00140860.cc). */
void func_00140860(TrackSet *self);
/* (assembly; the parameter as its caller passes it) */
void func_0013F5D0(TrackSet *self);

#endif
