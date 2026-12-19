/* include/godhand/espSys.h - effect system resource tables and memory pool (0x305858..0x307140).
 *
 * func_003058D8 finds the resource entry for an effect kind. entry[1] points
 * at a 1-based offset table, entry[2] at the 0-based T32 table; both start
 * with a count and hold offsets from the table start (0 = no resource).
 * The pool keeps a free list of MemNode blocks with its head node at
 * self + 0x4200; adjacent blocks are merged on free.
 */
#ifndef GODHAND_ESPSYS_H
#define GODHAND_ESPSYS_H

#include "godhand/cModel.h"           /* cVtEnt */
#include "godhand/cNode.h"
#include "godhand/cGameObj.h"

typedef struct espMemNode {
    struct espMemNode *prev;    /* 0x00 */
    struct espMemNode *next;    /* 0x04 */
    unsigned char used;         /* 0x08 set when func_00306F88 hands the node out */
    unsigned char unk09;        /* 0x09 */
    short refs;                 /* 0x0A references: func_00306ED8 adds one, func_00306F10
                                 * frees the node at 0 */
    char *base;                 /* 0x0C */
    unsigned short size;        /* 0x10 in 16-byte units */
    unsigned short age;         /* 0x12 frames; at 900 func_00306E38 frees the entry if
                                 * refs is 0 */
    char pad14[4];              /* 0x14 never read or written */
} espMemNode;

typedef char espMemNode_chk_base[(int)&((espMemNode *)0)->base == 0x0C ? 1 : -1];
typedef char espMemNode_size_check[sizeof(espMemNode) == 0x18 ? 1 : -1];

#define ESP_MEM_HEAD_OFS 0x4200
#define ESP_MEM_NODE_NUM 32
#define ESP_MEM_BLOCK_NUM 1000

/* The effect memory pool (D_00743250): its nodes, a slot table, the 16-byte
 * blocks the nodes hand out, and the free-list head. */
typedef struct espMemPool {
    espMemNode nodes[ESP_MEM_NODE_NUM];         /* 0x0000 */
    espMemNode *slots[ESP_MEM_NODE_NUM];        /* 0x0300 */
    cVec blocks[ESP_MEM_BLOCK_NUM];             /* 0x0380 */
    espMemNode head;                            /* 0x4200 */
} espMemPool;

typedef char espMemPool_head_check[(int)&((espMemPool *)0)->head == ESP_MEM_HEAD_OFS ? 1 : -1];
/* 0x4218, then 8 bytes of padding up to the next bss object, D_00747470. */
typedef char espMemPool_size_check[sizeof(espMemPool) == 0x4218 ? 1 : -1];

/* Reset the pool: each block's x, y and z set to 0 (w is left as it is), words
 * 0x00-0x13 of every node and of the head, and the slots, cleared, and one node
 * holding all the blocks linked after the head. */
extern void espMemPool_reset(espMemPool *self);
/* The first node whose used byte is 0, now marked used; 0 when all are. */
extern espMemNode *func_00306F88(espMemPool *self);

extern int func_00305858(int *entry, int force);
extern int *func_003058D8(void *sys, int kind);
extern int FindAndForwardEntry_3059A8(void *sys, int kind, void *arg);
extern void *func_00305FB0(void *sys, int idx);

/* Effect kinds, as getEffTypeString names them (0x3053C0). */
#define EFFKIND_SST   3                 /* "EFF_SST" (0x44FED8) */
#define EFFKIND_EVENT 6                 /* "EFF_EVENT" (0x44FF00) */

#define EST_MAGIC 0x545345              /* "EST", the first word of an effect's data */

/* The EST data of effect idx of the kind, 0 when there is none. idx counts from 1,
 * except for EFFKIND_SST, where it is an id to look up (func_00305FB0). */
extern void *func_00306030(void *sys, int kind, int idx);
/* 1 when the event cut effects (EFFKIND_EVENT) have data for id, which counts from 0. */
extern int EffEventIsCutDataExist(unsigned int id);
extern void *espSys_getEffT32Addr(void *sys, int kind, int idx);
extern char D_007419A0[];               /* the effect system */

/* Write the name of effect kind type to dst. */
extern void getEffTypeString(char *dst, int type);

/* Print an effect error: the message at msg with the effect's kind and number
 * (the extra arguments are not read). */
extern void func_002D9F68(void *self, int msg, ...);
extern void func_00306FC0(char *self, espMemNode *node);

/* A frame-driven effect steps its frame timer each tick, by one or through
 * the clock function func_002FA350, and runs its indexed update when the
 * frame index reaches the end. */
#define ESP_DATA_PAUSE   0x2000         /* EspData.flags: advance through the clock function */
#define SYSFLAG_SLOWMO   0x20000        /* bit of GameWork.flags5E4 */

typedef struct EspData {
    int unk00;
    unsigned int flags;                 /* 0x04 ESP_DATA_PAUSE */
} EspData;

typedef struct EspAnim {
    char unk000[0xF0];
    cVtEnt *vtable;                     /* 0x0F0 */
    char unk0F4[0x110 - 0xF4];
    EspData *data;                      /* 0x110 */
    char unk114[0x11D - 0x114];
    unsigned char lockFlags;            /* 0x11D bit 0: advance by the clock function */
    char unk11E[0x124 - 0x11E];
    float pos[3];                       /* 0x124 */
    float unk130;
    float vel[3];                       /* 0x134 */
    char unk140[0x224 - 0x140];
    unsigned short frameIdx;            /* 0x224 */
    char unk226[2];
    float frameT;                       /* 0x228 */
    unsigned short frameEnd;            /* 0x22C 0: no end */
    short key;                          /* 0x22E */
    short keyPrev;                      /* 0x230 */
    char unk232[0x24C - 0x232];
    unsigned char frameNum;             /* 0x24C */
    unsigned char frameNo;              /* 0x24D */
    char unk24E[2];
    float frame;                        /* 0x250 */
} EspAnim;

/* An emitter: one of the 0x100 slots MoveEmitter moves, spawning particles of kind rec->espNo. */
typedef struct espEmitRec {
    unsigned char flags0;               /* 0x00 bit 7: the emitter follows nothing */
    char unk01[3];
    unsigned int flags;                 /* 0x04 */
    char unk08[0x133 - 0x8];
    unsigned char espNo;                /* 0x133 the particle kind it emits */
} espEmitRec;

/* The node an emitter rides on. */
typedef struct espAnchor {
    char unk00[0x80];
    float mtx[4][4];                    /* 0x80 world matrix, translation in row 3 */
} espAnchor;

typedef struct espEmitter {
    cNode base;                         /* 0x000 */
    char unk0F4[0x100 - 0xF4];
    espEmitRec *rec;                    /* 0x100 */
    espAnchor *parent;                  /* 0x104 */
    cGameObj *owner;                    /* 0x108 */
    char unk10C[0x114 - 0x10C];
    unsigned int flags;                 /* 0x114 */
    unsigned int flags2;                /* 0x118 */
    char unk11C[0x180 - 0x11C];
    float time;                         /* 0x180 */
    char unk184[2];
    short delay;                        /* 0x186 frames before it starts */
    char unk188[2];
    short unk18A;
    char unk18C[0x1A0 - 0x18C];
    cVec emitPos;                       /* 0x1A0 */
    cVec rot;                           /* 0x1B0 */
    cVec trans;                         /* 0x1C0 */
    char unk1D0[0x224 - 0x1D0];
    unsigned short life;                /* 0x224 0: no limit */
    char unk226[2];
    float age;                          /* 0x228 */
    char unk22C[0x260 - 0x22C];
} espEmitter;                           /* 0x260, the slots at D_0071B940 */
typedef char espEmitter_size_check[sizeof(espEmitter) == 0x260 ? 1 : -1];

void func_002FA350(float *frame);
int EspAnim_step(EspAnim *self);
/* Set the end frame to len frames after the current one: always for mode 1,
 * for mode 0 only when that lengthens the run. */
void EspAnim_setFramesLeft(EspAnim *self, unsigned short len, int mode);

struct cOmBase;

/* The record a link object follows: the partner part it starts from. */
typedef struct LinkRec {
    char unk00[0xBE];
    signed char part;                   /* 0xBE partner child index */
} LinkRec;

/* A link object: an effect node tied to a partner object. LinkObj_callLockOn
 * (001810a0.c) calls its lock-on hook; LinkObj_halfSpan takes half the vector
 * between two of the partner's parts. */
typedef struct LinkObj {
    char unk00[0xF0];
    cVtEnt *vt;                         /* 0x0F0 */
    char unkF4[0x110 - 0xF4];
    LinkRec *rec;                       /* 0x110 */
    struct cOmBase *partner;            /* 0x114 */
    char unk118[4];
    int flags;                          /* 0x11C LINKOBJ_F_* */
    char unk120[0x2B0 - 0x120];
    int part;                           /* 0x2B0 partner child index of the far end */
} LinkObj;

#define LINKOBJ_F_SKIP        0x800000  /* flags bit 23: no hook call */
/* flags bit 7: call the hook even when the partner is hidden */
#define LINKOBJ_F_VISIBLE_BIT 7
#define LINKPARTNER_F_HIDE    0x2       /* partner objFlags bit 1 */
#define LINKVT_HOOK           16        /* vtable entry 16, byte offset 0x80 */

/* *dst = half the vector from the partner part rec->part names to the partner part
 * self->part names (world positions); returns dst. */
cVec *LinkObj_halfSpan(cVec *dst, LinkObj *self);

#endif
