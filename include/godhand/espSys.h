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

/* Register effect data under id. */
void espSys_effDataRegist(void *sys, int id, void *data);

/* Kill every emitter and effect; sys is not read. */
void func_00305B90(void *sys);

/* Write the name of effect kind type to dst. */
extern void getEffTypeString(char *dst, int type);

/* Print an effect error: the message msg with the effect's kind and number
 * (the extra arguments are not read). */
extern void func_002D9F68(void *self, const char *msg, ...);
extern void func_00306FC0(char *self, espMemNode *node);
/* Join each free node to the one after it when their blocks touch. */
extern void func_00307060(espMemPool *self);

/* A frame-driven effect steps its frame timer each tick, by one or through
 * the clock function func_002FA350, and runs its indexed update when the
 * frame index reaches the end. */
#define ESP_DATA_WRITE_ALPHA 0x1000     /* espSpawn.flags: the draw writes alpha too (0x2FF280) */
#define ESP_DATA_PAUSE   0x2000         /* espSpawn.flags: nodes ignore ESP_ANIM_CLOCK (0x2FD1C0) */
#define ESP_DATA_SWING   0x200000       /* espSpawn.flags: the node swings (EspSwingNode_move) */
#define ESP_DATA_SWING_KEEP 0x100000    /* offset and swing are not taken back first */
#define SYSFLAG_SLOWMO   0x20000        /* bit of GameWork.flags5E4 */

/* Bits of EspAnim.u.flags. */
#define ESP_ANIM_CLOCK    0x100         /* advance through the clock function */
#define ESP_ANIM_CLOCK_B1 0x1           /* ESP_ANIM_CLOCK in byte 1 of the word */
#define ESP_ANIM_KEYSCALE 0x400000      /* scale by the keyframes in any scaleMode (0x2FD0A8) */

/* EspAnim.scaleMode: how func_002FD078 steps the node's scale. */
#define ESP_SCALE_SPEED   0             /* add a speed, up to a limit (0x2FD1B0) */
#define ESP_SCALE_KEYS    1             /* the keyframes at the node's age (0x2FD09C) */
#define ESP_SCALE_WAVE    2             /* a damped speed plus a sine wave (0x2FD328) */

#define ESP_SPAWN_STRIDE  0x2F0

/* The part of a spawn record that sets up the emitter itself. func_00303A30 copies it whole
 * (0x303AC0 to 0x303B74). */
typedef struct espSpawnEmit {
    char unk00[4];
    int unk04;                          /* 0x04 the emitter's unk18A is twice this */
    char unk08[4];
    float rot[3];                       /* 0x0C the emitter's rotation */
    char unk18[4];
    float unk1C[3];                     /* 0x1C */
    char unk28[0x3C - 0x28];
    float unk3C[3];                     /* 0x3C */
    char unk48[4];
    float unk4C[3];                     /* 0x4C */
    char unk58[0x6C - 0x58];
    float trans[3];                     /* 0x6C the emitter's translation */
    char unk78[4];
    float unk7C[3];                     /* 0x7C */
    char unk88[0x98 - 0x88];
    float dir[3];                       /* 0x98 */
    float speed;                        /* 0xA4 along dir */
    float unkA8;                        /* 0xA8 */
    float unkAC;                        /* 0xAC */
    /* The next two are named for func_00304F80's emitters; those of table 0x44FC98 step the
     * pair as a value and its speed (0x304BC8, 0x30433C). */
    float radius;                       /* 0xB0 of the circle nodes start on (0x304FC0) */
    float speedScale;                   /* 0xB4 multiplies espSpawn.speed (0x3050E0) */
    char unkB8[0xC0 - 0xB8];
    float sizeTo;                       /* 0xC0 size rate at the end of the emit (0x304570) */
    char unkC4[0xF0 - 0xC4];
} espSpawnEmit;
typedef char espSpawnEmit_size_check[sizeof(espSpawnEmit) == 0xF0 ? 1 : -1];
typedef char espSpawnEmit_dir_check[(int)&((espSpawnEmit *)0)->dir == 0x98 ? 1 : -1];
typedef char espSpawnEmit_sizeTo_check[(int)&((espSpawnEmit *)0)->sizeTo == 0xC0 ? 1 : -1];

/* A spawn record: what an emitter spawns, and the settings its nodes keep a pointer to. */
typedef struct espSpawn {
    unsigned char flags0;               /* 0x000 bit 7: the emitter follows nothing */
    unsigned char flags1;               /* 0x001 bit 7: a node's y scale follows x (0x2FD13C) */
    char unk002[2];
    unsigned int flags;                 /* 0x004 ESP_DATA_PAUSE */
    char unk008[0x7C - 0x8];
    float unk07C[3];                    /* 0x07C a light's place (0x2E79CC) */
    char unk088[0x94 - 0x88];
    float dir[3];                       /* 0x094 func_00304F80 reads y (0x305044) */
    float speed;                        /* 0x0A0 (0x3050B8) */
    char unk0A4[0xBE - 0xA4];
    signed char lock;                   /* 0x0BE */
    char unk0BF;
    unsigned short delay;               /* 0x0C0 the emitter's delay (0x30298C) */
    unsigned short unk0C2;              /* 0x0C2 the emitter's emitEnd */
    char unk0C4[0x128 - 0xC4];
    unsigned char kind;                 /* 0x128 emitter kind to pull from the pool */
    char unk129[0x12E - 0x129];
    unsigned char modelNo;              /* 0x12E (0x2E64D0, 0x2F4408, 0x2F1D98) */
    char unk12F[0x133 - 0x12F];
    unsigned char espNo;                /* 0x133 the particle kind an emitter emits */
    char unk134[2];
    unsigned char group;                /* 0x136 matches cEffectParam.unk74 */
    char unk137[0x13C - 0x137];
    float ofsX;                         /* 0x13C (0x2E6514) */
    float ofsY;                         /* 0x140 (0x2E651C) */
    float unk144[4];                    /* 0x144 cFxModel_setup reads ofsX to unk144[3] as rates of
                                         * its texture motion (0x2F472C to 0x2F4770) */
    float unk154;                       /* 0x154 (0x2E77C0) */
    float unk158;                       /* 0x158 (0x2E77C8) */
    char unk15C[0x16C - 0x15C];
    /* What follows differs by node class. ground is what "esp02" and "esp04" (cObjGround) keep
     * there (func_002E25B0, 0x2E64D8 to 0x2E6598); their messages name the GND and WALL effects,
     * C5 and C6. trail is cFxTrail's, model FxModelNode's (0x2F4410, 0x2F4418). */
    union {
        struct {
            unsigned int groundMode;        /* 0x16C */
            unsigned int wallMode;          /* 0x170 */
            unsigned char disabled;         /* 0x174 */
            char unk175[0x18C - 0x175];
            signed char gndKind;            /* 0x18C -1 for none */
            unsigned char gndNo;            /* 0x18D */
            signed char wallKind;           /* 0x18E -1 for none */
            unsigned char wallNo;           /* 0x18F */
            unsigned char fadeInit;         /* 0x190 */
            unsigned char c5;               /* 0x191 */
            unsigned char c6;               /* 0x192 */
            char unk193;
        } ground;
        struct {
            char unk16C[0x18C - 0x16C];
            unsigned char life;             /* 0x18C */
            unsigned char segNum;           /* 0x18D */
            signed char fixedLife;          /* 0x18E */
        } trail;
        struct {
            char unk16C[0x18C - 0x16C];
            unsigned char atTarget;         /* 0x18C EspJitterNode: at the camera's target,
                                             * else at its eye */
        } jitter;
        struct {
            char unk16C[0x18E - 0x16C];
            signed char motionNo;           /* 0x18E from 1, 0 for none */
            unsigned char effect;           /* 0x18F FxModelNode.effect */
        } model;
        struct {
            int shape;                      /* 0x16C EspSweepNode's settings (0x2F28B8) */
            int axis;                       /* 0x170 (0x2F28C4) */
            char unk174[0x18C - 0x174];
            unsigned char num;              /* 0x18C (0x2F28EC) */
            signed char random;             /* 0x18D nonzero sets it (0x2F290C) */
        } sweep;
        struct {                            /* EspLight's settings (func_002E7750) */
            unsigned short state;           /* 0x16C */
            char unk16E[2];
            unsigned short id;              /* 0x170 */
            char unk172[2];
            int owner[2];                   /* 0x174 */
            char unk17C[0x18C - 0x17C];
            unsigned char unk18C;           /* 0x18C to EspLight.unk2C4, and so on */
            unsigned char unk18D;
            unsigned char unk18E;
            unsigned char unk18F;
            unsigned char unk190;
            unsigned char unk191;
            unsigned char follow;           /* 0x192 */
            unsigned char renew;            /* 0x193 */
            unsigned char level;            /* 0x194 from 1 */
            signed char newId;              /* 0x195 nonzero: take a free light id */
            unsigned char turnY;            /* 0x196 */
            unsigned char unk197;           /* 0x197 */
        } light;
    } u;
    espSpawnEmit emit;                  /* 0x198 */
    char unk288[0x28C - 0x288];
    short t32Kind;                      /* 0x28C resource kind of the T32 table (0x2F1B60) */
    unsigned char unk28E;               /* 0x28E nonzero: the seed comes from func_0031D098 */
    char unk28F[0x293 - 0x28F];
    unsigned char unk293;               /* 0x293 nonzero: a node without a life keeps it
                                         * (0x2E66C8) */
    char unk294[0x2A0 - 0x294];
    unsigned int eventId;               /* 0x2A0 packed id of the event object */
    /* The swing of a node of a record with ESP_DATA_SWING (EspSwingNode_move). */
    float swingSize[3];                 /* 0x2A4 reach on x, y and z */
    signed char swingSpin[3];           /* 0x2B0 times the angle speed: each angle's step */
    char unk2B3;
    signed char swingSpeedRate;         /* 0x2B4 thousandths the angle speed grows by a step */
    signed char swingAmpRate;           /* 0x2B5 thousandths the amplitude grows by a step */
    short swingAmpAdd;                  /* 0x2B6 thousandths added to the amplitude a step */
    char unk2B8[ESP_SPAWN_STRIDE - 0x2B8];
} espSpawn;
typedef char espSpawn_size_check[sizeof(espSpawn) == ESP_SPAWN_STRIDE ? 1 : -1];
typedef char espSpawn_dir_check[(int)&((espSpawn *)0)->dir == 0x94 ? 1 : -1];
typedef char espSpawn_speed_check[(int)&((espSpawn *)0)->speed == 0xA0 ? 1 : -1];
typedef char espSpawn_espNo_check[(int)&((espSpawn *)0)->espNo == 0x133 ? 1 : -1];
typedef char espSpawn_emit_check[(int)&((espSpawn *)0)->emit == 0x198 ? 1 : -1];
typedef char espSpawn_unk28E_check[(int)&((espSpawn *)0)->unk28E == 0x28E ? 1 : -1];
typedef char espSpawn_eventId_check[(int)&((espSpawn *)0)->eventId == 0x2A0 ? 1 : -1];
typedef char espSpawn_sweep_check[(int)&((espSpawn *)0)->u.sweep.num == 0x18C ? 1 : -1];
typedef char espSpawn_swingSize_check[(int)&((espSpawn *)0)->swingSize == 0x2A4 ? 1 : -1];
typedef char espSpawn_swingAmpAdd_check[(int)&((espSpawn *)0)->swingAmpAdd == 0x2B6 ? 1 : -1];

/* One keyframe of a node's scale. */
typedef struct espScaleKey {
    float t;                            /* share of the node's life, 0 to 1 */
    float v;                            /* scale factor at t */
} espScaleKey;

/* The scale state of an effect node, by EspAnim.scaleMode. */
typedef union espScale {
    struct {
        float vx, maxX;                 /* 0x00 added per tick, and the limit (0: none) */
        float vy, maxY;                 /* 0x08 */
    } speed;
    struct {
        float x, y;                     /* 0x00 the scale a key's factor multiplies */
        espScaleKey key[4];             /* 0x08 */
    } keys;
    struct {
        float x, y;                     /* 0x00 the scale without the wave */
        float vx, vy;                   /* 0x08 added per tick */
        float dampX, dampY;             /* 0x10 multiply vx and vy each tick */
        short ampX, ampY;               /* 0x18 in hundredths */
        short speedX, speedY;           /* 0x1C added to the phase per tick, 0: no wave */
        short phaseX, phaseY;           /* 0x20 0x800 is a full turn */
    } wave;
} espScale;
typedef char espScale_size_check[sizeof(espScale) == 0x28 ? 1 : -1];

/* An effect node's colour; 1.0 is full. */
typedef struct FxTrailColor {
    float r, g, b, a;
} FxTrailColor;

struct FxTrailOwner;                    /* cFxTrail.h */
struct cObjLink;                        /* cObjGround.h */

/* An effect node. */
typedef struct EspAnim {
    cNode base;                         /* 0x000 */
    char unk0F4[0x101 - 0xF4];
    signed char lod;                    /* 0x101 3 and up: func_00151398 is asked with
                                         * type 2, else 1 (0x2F386C) */
    char unk102;
    signed char unk103;                 /* 0x103 -1: func_002F2898 takes the node's position from
                                         * func_002B6310 (0x2F2934) */
    int effFlags;                       /* 0x104 given to the nodes it spawns (0x2F15C4) */
    cGameObj *killOwner;                /* 0x108 KillEffect's owner: func_002FEB80 releases the
                                         * node when it and killId match (0x2FEB88) */
    int killId;                         /* 0x10C and its id (0x2FEB94) */
    espSpawn *data;                     /* 0x110 the record it was spawned from */
    struct FxTrailOwner *owner;         /* 0x114 the node a draw follows, 0 for none */
    int texArg;                         /* 0x118 the texture's name for func_00151398 */
    union {
        unsigned int flags;             /* ESP_ANIM_* (0x2FD0A4) */
        unsigned char byte[4];          /* EspAnim_step and func_002FBFB0 load byte 1 */
    } u;                                /* 0x11C */
    struct cObjLink *link;              /* 0x120 0 when none */
    float vel[3];                       /* 0x124 */
    float unk130;                       /* ScaleObj_applyScale multiplies vel by it */
    float accel[3];                     /* 0x134 added to vel (0x2FC13C) */
    unsigned char scaleMode;            /* 0x140 ESP_SCALE_* */
    char unk141[3];
    espScale scale;                     /* 0x144 */
    char unk16C[0x178 - 0x16C];
    float rotSpeed[3];                  /* 0x178 func_002FD530 adds it to the node's rotation */
    char unk184[4];
    FxTrailColor color;                 /* 0x188 */
    char unk198[0x210 - 0x198];
    float width;                        /* 0x210 a quad's width over its height (0x2EADAC) */
    float pivotX;                       /* 0x214 the quad point that is at the node, as a */
    float pivotY;                       /* 0x218 part of its size (0x2EAD80, 0x2EAD8C) */
    char unk21C[4];
    unsigned int seed;                  /* 0x220 */
    unsigned short frameIdx;            /* 0x224 */
    char unk226[2];
    float frameT;                       /* 0x228 */
    unsigned short frameEnd;            /* 0x22C 0: no end */
    short key;                          /* 0x22E */
    short keyPrev;                      /* 0x230 */
    char unk232[2];
    float time;                         /* 0x234 age in frames, stepped at 0x2FCA9C */
    short life;                         /* 0x238 in frames (0x2FD0BC) */
    short effKind;                      /* 0x23A the kind of its effect (0x2F15CC) */
    unsigned short effNo;               /* 0x23C and its number (0x2F15E4) */
    char unk23E[0x244 - 0x23E];
    signed char cell;                   /* 0x244 current cell of the texture sheet (0x2F38F4) */
    unsigned char cols;                 /* 0x245 cells per row */
    unsigned char rows;                 /* 0x246 */
    char unk247[3];
    unsigned char nearStart;            /* 0x24A depth fade, in units of 2 (0x2F3654) */
    unsigned char depthRange;           /* 0x24B its length at both ends (0x2F36CC) */
    unsigned char frameNum;             /* 0x24C */
    unsigned char frameNo;              /* 0x24D */
    char unk24E[2];
    float frame;                        /* 0x250 */
} EspAnim;
typedef char EspAnim_data_check[(int)&((EspAnim *)0)->data == 0x110 ? 1 : -1];
typedef char EspAnim_unk103_check[(int)&((EspAnim *)0)->unk103 == 0x103 ? 1 : -1];
typedef char EspAnim_flags_check[(int)&((EspAnim *)0)->u.flags == 0x11C ? 1 : -1];
typedef char EspAnim_scaleMode_check[(int)&((EspAnim *)0)->scaleMode == 0x140 ? 1 : -1];
typedef char EspAnim_accel_check[(int)&((EspAnim *)0)->accel == 0x134 ? 1 : -1];
typedef char EspAnim_scale_check[(int)&((EspAnim *)0)->scale == 0x144 ? 1 : -1];
typedef char EspAnim_time_check[(int)&((EspAnim *)0)->time == 0x234 ? 1 : -1];
typedef char EspAnim_color_check[(int)&((EspAnim *)0)->color == 0x188 ? 1 : -1];
typedef char EspAnim_nearStart_check[(int)&((EspAnim *)0)->nearStart == 0x24A ? 1 : -1];
typedef char EspAnim_life_check[(int)&((EspAnim *)0)->life == 0x238 ? 1 : -1];
typedef char EspAnim_frame_check[(int)&((EspAnim *)0)->frame == 0x250 ? 1 : -1];

/* A node placed at the camera plus a random offset of up to data->ofsX on each axis (002f6cf8.c).
 * The name is our guess. */
typedef struct EspJitterNode {
    EspAnim anim;                       /* 0x000 */
    char unk254[0x2B0 - 0x254];
    unsigned int atTarget;              /* 0x2B0 data->u.jitter.atTarget; compared unsigned (sltu
                                         * at 0x2F3450) */
    unsigned int seed;                  /* 0x2B4 */
    float range;                        /* 0x2B8 |data->ofsX| */
    float rangeY;                       /* 0x2BC |data->ofsY|; EspJitterNode_placeGrid reads it
                                         * (lwc1 at 0x2F3208) */
} EspJitterNode;
typedef char EspJitterNode_atTarget_check[(int)&((EspJitterNode *)0)->atTarget == 0x2B0 ? 1 : -1];
typedef char EspJitterNode_rangeY_check[(int)&((EspJitterNode *)0)->rangeY == 0x2BC ? 1 : -1];

int func_002F6CF8(EspJitterNode *self);
/* Place the jitter node on a grid along the view line, then put it back
 * (method-table word at 0x44EFCC). */
void EspJitterNode_placeGrid(EspJitterNode *self);

/* A node that swings: the sine of angle[0] and the cosines of angle[1] and angle[2], times
 * amp and data->swingSize, are its offset from its path (EspSwingNode_move). The name is our
 * guess. */
typedef struct EspSwingNode {
    EspAnim anim;                       /* 0x000 */
    char unk254[0x260 - 0x254];
    float angle[3];                     /* 0x260 */
    float amp;                          /* 0x26C */
    float angleSpeed;                   /* 0x270 */
    char unk274[0x280 - 0x274];
    cVec step;                          /* 0x280 the next step's offset less this one's */
    cVec offset;                        /* 0x290 what the clock added since the last step */
} EspSwingNode;
typedef char EspSwingNode_angle_check[(int)&((EspSwingNode *)0)->angle == 0x260 ? 1 : -1];
typedef char EspSwingNode_amp_check[(int)&((EspSwingNode *)0)->amp == 0x26C ? 1 : -1];
typedef char EspSwingNode_angleSpeed_check[(int)&((EspSwingNode *)0)->angleSpeed == 0x270 ? 1 : -1];
typedef char EspSwingNode_step_check[(int)&((EspSwingNode *)0)->step == 0x280 ? 1 : -1];
typedef char EspSwingNode_offset_check[(int)&((EspSwingNode *)0)->offset == 0x290 ? 1 : -1];

/* Add the node's velocity to its position and, for a record with ESP_DATA_SWING, swing it. */
void EspSwingNode_move(EspSwingNode *self);

/* A node that spawns the records of another effect (002f12b8.cc). "esp19" is the name its
 * messages print. */
typedef struct Esp19Node {
    EspAnim anim;                       /* 0x000 */
    char unk254[0x2B0 - 0x254];
    int dataKind;                       /* 0x2B0 kind of the effect whose records are spawned */
    int dataNo;                         /* 0x2B4 and its number, from 0 */
} Esp19Node;

void func_002F12B8(Esp19Node *self);

/* The effect "5esp06" of the type info func_002E9AF0 registers. Panel_setupOnce is in its method
 * table D_0044E6D8 (0x44E704). */
typedef struct esp06 {
    EspAnim anim;                       /* 0x000 */
    char unk254[0x2B0 - 0x254];
    int split;                          /* 0x2B0 nonzero: func_002E8EE8 draws two half strips */
} esp06;
typedef char esp06_split_check[(int)&((esp06 *)0)->split == 0x2B0 ? 1 : -1];

/* Queue the packet that adds a screen buffer back onto the frame (002e8ee8.c). */
void func_002E8EE8(esp06 *self, int kind, int prio, int useSecond);

/* Set the node's life in frames. The helper is our guess: with the assignment in place
 * func_002F12B8 is 3 words off (of 294). */
static __inline__ void EspAnim_setLife(EspAnim *self, int life)
{
    self->life = life;
}

struct espEmitter;
/* Set a new node up from a spawn record. owner goes to its 0x114, t2 to killOwner and t3 to killId
 * (0x300F54 to 0x300F5C). Assembly. */
void func_00300EF8(EspAnim *node, struct espEmitter *emitter, espSpawn *rec,
                   cEffectParam *param, int no, cGameObj *owner, int t2, int t3, int s0,
                   int s1, int s2, int s3, int s4);

/* An emitter: one of the 0x100 slots MoveEmitter moves, spawning particles of kind rec->espNo. */
typedef struct espEmitter {
    cNode base;                         /* 0x000 */
    char unk0F4[0x100 - 0xF4];
    espSpawn *rec;                      /* 0x100 */
    cParts *parent;                     /* 0x104 the part or model it rides on */
    cGameObj *owner;                    /* 0x108 */
    int unk10C;                         /* 0x10C */
    int unk110;                         /* 0x110 */
    unsigned int flags;                 /* 0x114 */
    unsigned int flags2;                /* 0x118 */
    float vel[3];                       /* 0x11C emit.dir at length emit.speed */
    float unk128[3];                    /* 0x128 emit.unk1C */
    char unk134[0x14C - 0x134];
    float unk14C[3];                    /* 0x14C emit.unk3C */
    float unk158[3];                    /* 0x158 emit.unk4C */
    float unk164[3];                    /* 0x164 emit.unk7C */
    char unk170[0x174 - 0x170];
    float unk174;                       /* 0x174 emit.unkA8 */
    float unk178;                       /* 0x178 -emit.unkAC */
    char unk17C[0x180 - 0x17C];
    float time;                         /* 0x180 */
    char unk184[2];
    short delay;                        /* 0x186 frames before it starts */
    short emitEnd;                      /* 0x188 last emit frame (0x304590) */
    short unk18A;
    short unk18C;                       /* 0x18C */
    unsigned short unk18E;              /* 0x18E */
    char unk190[0x1A0 - 0x190];
    /* 0x1A0 passed to func_00300EF8 (0x300EAC); unk10 is a rotation and unk20 a translation in
     * 003029c0.c */
    cEffectParam param;
    int seed;                           /* 0x220 func_00300E30 draws a new one for each node */
    unsigned short life;                /* 0x224 0: no limit */
    unsigned char unk226;               /* 0x226 the owner's mode (0x30417C) */
    unsigned char unk227;               /* 0x227 and its phase */
    float age;                          /* 0x228 */
    char unk22C[0x240 - 0x22C];
    float ringR;                        /* 0x240 ring radius (0x3045FC) */
    float ringVel;                      /* 0x244 (0x30433C) */
    float ringAcc;                      /* 0x248 (0x304340) */
    float ringDamp;                     /* 0x24C (0x304344) */
    float sizeRate;                     /* 0x250 (0x3045D0) */
    unsigned char ringAxis;             /* 0x254 0 z, 1 x, 2 y (0x3045F0) */
    char unk255[0x260 - 0x255];
} espEmitter;                           /* 0x260, the slots at D_0071B940 */
typedef char espEmitter_size_check[sizeof(espEmitter) == 0x260 ? 1 : -1];
typedef char espEmitter_ringR_check[(int)&((espEmitter *)0)->ringR == 0x240 ? 1 : -1];
typedef char espEmitter_ringAxis_check[(int)&((espEmitter *)0)->ringAxis == 0x254 ? 1 : -1];
typedef char espEmitter_emitEnd_check[(int)&((espEmitter *)0)->emitEnd == 0x188 ? 1 : -1];

/* The emitter method table: delta and function pairs, as cGameObjVt. */
typedef struct espEmitVt {
    char unk00[0x18];
    short emitDelta;                    /* 0x18 */
    short pad1A;
    int (*emit)(void *self, cVec *pos); /* 0x1C */
    char unk20[0x30 - 0x20];
    short addDelta;                     /* 0x30 */
    short pad32;
    void (*add)(void *self, void *child);
    short upd0Delta;                    /* 0x38 */
    short pad3A;
    void (*upd0)(void *self);
    short upd1Delta;                    /* 0x40 */
    short pad42;
    void (*upd1)(void *self);
    short upd2Delta;                    /* 0x48 */
    short pad4A;
    void (*upd2)(void *self);
    short upd3Delta;                    /* 0x50 */
    short pad52;
    void (*upd3)(void *self);
} espEmitVt;
typedef char espEmitVt_emitDelta_check[(int)&((espEmitVt *)0)->emitDelta == 0x18 ? 1 : -1];
typedef char espEmitVt_addDelta_check[(int)&((espEmitVt *)0)->addDelta == 0x30 ? 1 : -1];
typedef char espEmitVt_upd3_check[(int)&((espEmitVt *)0)->upd3 == 0x54 ? 1 : -1];

/* Mark the emitter finished (0x40000000 at 0x114). */
void func_00302918(espEmitter *self);
/* How many particles the emitter should spawn this frame. */
int func_003035D0(espEmitter *self);
/* A ring emitter's frame (0x3041B8). */
void espEmitter_updateRing(espEmitter *self);
/* Finish one particle after its emit hook. */
void func_002FCD60(EspAnim *self);

/* Step *frame, an effect's frame time, forward or back by the global step, in hundredths. */
void func_002FA350(float *frame);
void func_002FA3E0(float *frame);
int EspAnim_step(EspAnim *self);
/* Step the node's scale by scaleMode, or by the keyframes with ESP_ANIM_KEYSCALE. A node method:
 * its address is in 31 table words, the first at 0x44E0F4. */
void func_002FD078(EspAnim *self);
/* Add rotSpeed to the node's rotation and wrap the angles. It is scaled by D_00741DC0 *
 * D_00747A14 first for a node on the clock (unless the record has ESP_DATA_PAUSE) and while
 * bit 0x20000 of the system flags is set. */
void func_002FD530(EspAnim *self);
/* 1 when the record has the flag. The helper is our guess. */
static __inline__ int espEmitter_recFlag(espEmitter *self, unsigned int bit)
{
    return (self->rec->flags & bit) != 0;
}
/* Keep rec, and set the start delay and the word after it from the record and param.unk4D. */
void func_00302988(espEmitter *self, espSpawn *rec);
/* Set node up from self's record and a new seed (func_00300EF8). */
void func_00300E30(espEmitter *self, EspAnim *node);
/* Set node up, move it to a random point of a circle of radius rec->emit.radius around its
 * translation and set its velocity along that direction and rec->dir[1], at rec->speed *
 * rec->emit.speedScale.
 * Class espEmitter01's version of func_00300E30 (0x44FD2C, in its vtable D_0044FCF8). */
void func_00304F80(espEmitter *self, EspAnim *node);
/* Set the end frame to len frames after the current one: always for mode 1,
 * for mode 0 only when that lengthens the run. */
void EspAnim_setFramesLeft(EspAnim *self, unsigned short len, int mode);

struct cOmBase;

/* A link object: an effect node tied to a partner object. LinkObj_callLockOn
 * (001810a0.c) calls its lock-on hook; LinkObj_halfSpan takes half the vector
 * between two of the partner's parts. */
typedef struct LinkObj {
    char unk00[0xF0];
    cVtEnt *vt;                         /* 0x0F0 */
    char unkF4[0x110 - 0xF4];
    espSpawn *rec;                      /* 0x110 lock is the partner child it starts from */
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

/* *dst = half the vector from the partner part rec->lock names to the partner part
 * self->part names (world positions); returns dst. */
cVec *LinkObj_halfSpan(cVec *dst, LinkObj *self);

/* Call the lock-on hook unless LINKOBJ_F_SKIP is set, or the partner is hidden and
 * LINKOBJ_F_VISIBLE_BIT is clear. */
void LinkObj_callLockOn(LinkObj *self);

/* The node: EspAnim and its own fields. "esp02" is the name its messages print. */
typedef struct Esp02Node {
    EspAnim anim;                       /* 0x000 */
    char unk254[0x2B0 - 0x254];
    cVec unk2B0;                        /* 0x2B0 */
    signed char unk2C0;                 /* 0x2C0 ground effect: kind, -1 for none */
    unsigned char unk2C1;               /* 0x2C1 its number */
    signed char unk2C2;                 /* 0x2C2 wall effect: kind, -1 for none */
    unsigned char unk2C3;               /* 0x2C3 its number */
    unsigned int unk2C4;                /* 0x2C4 */
    unsigned int unk2C8;                /* 0x2C8 */
    unsigned int unk2CC;                /* 0x2CC flag bits */
    char unk2D0[4];
    unsigned char unk2D4;               /* 0x2D4 */
    unsigned char unk2D5;               /* 0x2D5 */
    unsigned char unk2D6;               /* 0x2D6 */
    unsigned char unk2D7;               /* 0x2D7 */
} Esp02Node;

/* Its start method (002e25b0.c), and the messages it prints. */
int func_002E25B0(Esp02Node *self);
/* unk2C4 2: bounce off what the node moves into (002e2e00.cc). */
void func_002E2E00(Esp02Node *self);
extern char D_0044E138[];               /* "esp02:GND EFF_NO[%d:%d] invalid " */
extern char D_0044E160[];
extern char D_0044E198[];
extern char D_0044E1B8[];
extern char D_0044E1E0[];
extern char D_0044E218[];               /* "esp02:[C6] is invalid( C6:%d )" */

struct EspSys;
/* The effect system's and the effect works' resets (00305a68.c, 001aad88.c, 0015fba8.c). */
void func_00305A68(struct EspSys *self);
void InitEspWork(void);
void InitEmitterWork(void);

#endif
