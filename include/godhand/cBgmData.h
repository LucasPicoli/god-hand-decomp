/* include/godhand/cBgmData.h - the sound manager's data records.
 *
 * cSnd keeps two kinds of loaded sound data. cSeData (0x40 bytes, cSeData.h) is
 * one sound-effect bank: a state word, the bank id, and the image read from disc.
 * cBgmData (0x44 bytes) is the BGM table: a header with a table of 0x20-byte
 * entries, one per sequence. cSnd_GetBgmData(cSnd, n) returns record n.
 *
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field nobody has named yet stays as unkNNN padding or fNN.
 * The BGM nodes themselves live in cSnd.h.
 */
#ifndef GODHAND_CBGMDATA_H
#define GODHAND_CBGMDATA_H

#include "godhand/HitNode.h"
#include "godhand/heapArena.h"
#include "godhand/cSeData.h"

#define CBGMDATA_STATE_READY  0xF       /* cBgmData.state when fully loaded */
#define CBGM_TBL_UNUSED       0x80      /* cBgmTbl.type of an empty entry */
#define CBGM_HIT_ENT_MAX      0x100     /* hit table entry count is a ushort */

/* Header of a loaded BGM table. */
typedef struct cBgmHead {
    unsigned int tblNum;        /* 0x00 entries in the table */
    int tblOfs;                 /* 0x04 */
    int f08;                    /* 0x08 */
    unsigned char relocated;    /* 0x0C pointers already rebased */
} cBgmHead;

/* One entry of the BGM table. */
typedef struct cBgmTbl {
    char unk00[0xB];
    unsigned char type;         /* 0x0B CBGM_TBL_UNUSED = empty */
    char unk0C[5];
    unsigned char reqNo;        /* 0x11 */
    char unk12[0xE];
} cBgmTbl;                      /* 0x20 */

/* One BGM data record. */
typedef struct cBgmData {
    signed char loadMode;       /* 0x00 */
    signed char f01;            /* 0x01 */
    char unk02[2];
    int state;                  /* 0x04 bit flags, CBGMDATA_STATE_READY when loaded */
    cHeap *pool;                /* 0x08 allocator the data is read into */
    cBgmHead *head;             /* 0x0C */
    void *tbl;                  /* 0x10 */
    void *f14;                  /* 0x14 */
    int f18;                    /* 0x18 -1 = none */
    int f1C;                    /* 0x1C */
    int f20;                    /* 0x20 -1 = none */
    char name[0x20];            /* 0x24 */
} cBgmData;                     /* 0x44 */

/* One entry of the per-stage bgm table at D_003C3138, 0x18 bytes. */
typedef struct cBgmStageEnt {
    unsigned short id;          /* 0x00 stage id */
    unsigned short pad;
    int bgm[5];                 /* 0x04 bgm request per eBgmState */
} cBgmStageEnt;                 /* 0x18 */

/* One entry of the hit table: an area, and what the BGM does when the player goes in or out of
 * it (func_002D22F0). The first 0x2C bytes are laid out as a HitNode's (HitNode.h), and the same
 * point test reads them (0x2D23F4). */
#define CBGM_HIT_STATE_IN     0x1       /* cBgmHitEnt.state: inside this frame */
#define CBGM_HIT_STATE_ENTER  0x2       /* came in this frame */
#define CBGM_HIT_STATE_LEAVE  0x4       /* went out this frame */

/* One parameter word; each action reads it as its own type. */
typedef union cBgmHitPrm {
    int i;                      /* lw (0x2D24B8) */
    float f;                    /* lwc1 (0x2D2600) */
    unsigned short s;           /* lhu (0x2D26D8) */
    unsigned char b;            /* lbu (0x2D26E4) */
} cBgmHitPrm;

typedef struct cBgmHitEnt {
    HitNodeCorner corner[4];    /* 0x00 XZ corners; kinds 2 and 4 keep their centre in corner[0]
                                 * and their radius in corner[1].x */
    float yLo;                  /* 0x20 */
    float yHi;                  /* 0x24 */
    signed char id;             /* 0x28 */
    unsigned char flags;        /* 0x29 HITNODE_*; bit 0 is the hit flag (cSnd_BgmHitBeSet) */
    char unk2A[2];
    cBgmHitPrm prm[4];          /* 0x2C */
    unsigned char unk3C;        /* 0x3C action 6: also fade the other nodes */
    unsigned char unk3D;        /* 0x3D action 6: group bit */
    unsigned char unk3E;        /* 0x3E action 6: 0 measures from the camera's position, 1 from the
                                 * player */
    unsigned char unk3F;        /* 0x3F action 6: 0 measures from the area's own shape, 1 from
                                 * the point segA, 2 from the segment segA to segB */
    float segA[3];              /* 0x40 */
    float segB[3];              /* 0x4C */
    char unk58[4];
    union {
        int all;                /* CBGM_HIT_STATE_* */
        unsigned char low;      /* the IN test reads a byte (lbu at 0x2D24A0) */
    } state;                    /* 0x5C */
    char unk60[8];
    int action;                 /* 0x68 0..7 */
} cBgmHitEnt;                   /* 0x6C */

typedef char cBgmHitEnt_size_check[sizeof(cBgmHitEnt) == 0x6C ? 1 : -1];

/* The hit table cSnd.hit points at. */
typedef struct cBgmHit {
    char magic[4];              /* 0x00 compared with D_0044D100 (0x2D2358) */
    float version;              /* 0x04 1.3 */
    unsigned short entNum;      /* 0x08 */
    char unk0A[2];
    float scale;                /* 0x0C */
    cBgmHitEnt ent[1];          /* 0x10 */
} cBgmHit;

#endif /* GODHAND_CBGMDATA_H */
