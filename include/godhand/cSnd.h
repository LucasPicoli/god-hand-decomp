/* include/godhand/cSnd.h - the sound manager.
 *
 * cSnd owns three things: a table of sound-effect slots, a list of voices
 * that are playing right now, and a list of BGM sequence nodes. Method names
 * are the game's own, from the symbol table in the retail ELF. Field names
 * are ours, taken from the methods that read and write them. Offsets are
 * exact: every body that uses this header builds byte-identical to retail.
 * A field nobody has named yet stays as unkNNN padding. The total size of
 * cSnd is not known, so the struct has no size check.
 *
 * Two files write here. Add fields at the right offset, and never rename or
 * move one that is already named.
 */
#ifndef GODHAND_CSND_H
#define GODHAND_CSND_H

#include "godhand/cOmBase.h"
#include "godhand/vu0.h"
#include "godhand/cSeData.h"

/* A cVec on a quadword boundary: a struct assignment copies it with lq/sq. */
typedef struct cVec cVecQuad __attribute__((aligned(16)));

#define CSND_SE_ENTRY_SHIFT   6      /* slot stride is 1 << 6 = 0x40 */
#define CSND_SE_STOP_NUM      8      /* handles kept by SeStop */
#define CSND_SE_RECENT_NUM    16     /* recent-call ring */
#define CSND_VOICE_NUM        0x40   /* voices in the pool */
#define CSND_BGM_NODE_NUM     0x10   /* nodes in the BGM pool */
#define CSND_SE_ENTRY_NUM     0x34   /* sound-effect slots */
#define CSND_BGM_DATA_NUM     2      /* BGM data records */

/* Flags on a BGM node (cSndBgmNode.flags). */
#define CSND_BGM_FLAG_FREE    0x100  /* node is to be released */
#define CSND_BGM_FLAG_SUSPEND 0x800
#define CSND_BGM_FLAG_PAUSE   0x1000
/* As func_002D0EA0 uses them; the names are ours. */
#define CSND_BGM_FLAG_DUCKED            0x20000     /* level faded down to 0.2 */
#define CSND_BGM_FLAG_UNDUCKED          0x40000     /* level faded back to 1.0 */
#define CSND_BGM_FLAG_HELD              0x80000     /* faded out, may be brought back */
/* faded out by cSnd_BattleBgmAllPause or cSnd_quietAll, may be brought back */
#define CSND_BGM_FLAG_ALL_PAUSED        0x100000
#define CSND_BGM_FLAG_HELD_BACK         0x200000    /* set when a HELD node is brought back */
#define CSND_BGM_FLAG_ALL_PAUSED_BACK   0x400000    /* set when ALL_PAUSED is brought back */
/* As func_002D22F0 uses them; the names are ours. */
#define CSND_BGM_FLAG_AREA_FADED        0x4000      /* faded out by an area (0x2D2798) */
#define CSND_BGM_MASK_HELD              0x1FF00     /* any of these keeps an area from fading the
                                                     * node back in (0x2D2AD4) */
#define CSND_BGM_NODE_FINISHED          2           /* cSndBgmNode.state2 */
#define CSND_F_BGM_DUCK                 0x400000    /* cSnd.flagsAC: duck the current request */

/* Enemy ids that can have a sound group: EMSE_BASE up to, not including, EMSE_END. */
#define EMSE_BASE             0x200
#define EMSE_END              0x2FF  /* ends every group list of D_003C30C0 */

/* One playing voice. The list hangs off cSnd.voiceHead. */
typedef struct cSndSeVoice {
    struct cSndSeVoice *prev;   /* 0x00 */
    struct cSndSeVoice *next;   /* 0x04 */
    short key0;                 /* 0x08 */
    short key1;                 /* 0x0A */
    unsigned int flags;         /* 0x0C bit 0: handle is live */
    int kind;                   /* 0x10 0 = global (volume idA, pitch idB), 1 = listener distance only, 2 = distance and pan, 3 = pan with the fixed dist */
    int handle;                 /* 0x14 sound-driver handle */
    unsigned int stateFlags;    /* 0x18 bit 0x10000: quiet, bit 0x10: tracks a ratio */
    unsigned int optFlags;      /* 0x1C */
    int delay;                  /* 0x20 frames left before the sound starts */
    int pri;                    /* 0x24 */
    short idA;                  /* 0x28 -1 when unused */
    short idB;                  /* 0x2A -1 when unused */
    short curVolL;              /* 0x2C volume L last sent to the driver */
    short curVolR;              /* 0x2E volume R last sent to the driver */
    short curPitch;             /* 0x30 pitch last sent to the driver */
    short curPan;               /* 0x32 pan last sent to the driver */
    short dist;                 /* 0x34 fixed listener distance for kind 3 */
    char unk36[2];
    void *obj;                  /* 0x38 object the sound follows */
    void *part;                 /* 0x3C part of that object */
    float pos[3];               /* 0x40 */
    float scale;                /* 0x4C */
} cSndSeVoice;                  /* 0x50 */

/* One call remembered by the recent-call ring. */
typedef struct cSndSeRecent {
    short a;                    /* 0x0 */
    short b;                    /* 0x2 */
    int   key;                  /* 0x4 */
} cSndSeRecent;                 /* 8 */

/* A request to start a BGM sequence; copied into the node by the start code. */
typedef struct cSndBgmReq {
    int reqNo;                  /* 0x0 */
    int state;                  /* 0x4 */
    int param;                  /* 0x8 */
    unsigned short wordA;       /* 0xC */
    unsigned short wordB;       /* 0xE */
} cSndBgmReq;                   /* 0x10 */

/* One entry of the BGM entry table (cSnd_GetBgmEntryPtr). */
typedef struct cBgmEntry {
    int unk00;                  /* 0x00 times the node's weight, plus unk08: the row of weights */
    char unk04[4];
    int unk08;                  /* 0x08 */
    float unk0C;                /* 0x0C fade time, in frames */
} cBgmEntry;                    /* 0x10 */

/* One BGM sequence node. The sequence state sits first, then our fields. */
typedef struct cSndBgmNode {
    char unk00[0x18];
    float unk18;                /* 0x18 the three fields func_00373A78 reads */
    float unk1C[6];             /* 0x1C one per track, unk58 of them in use */
    float unk34;                /* 0x34 func_002CCD80 fades to its weights over this many frames
                                 * when flags bit 1 is set (0x2CCEC8) */
    char unk38[0x20];
    int unk58;                  /* 0x58 */
    char unk5C[2];
    unsigned char started;      /* 0x5E */
    unsigned char unk5F;        /* 0x5F */
    unsigned char started60;    /* 0x60 */
    unsigned char unk61;        /* 0x61 */
    char unk62[0x22];
    struct cSndBgmNode *prev;   /* 0x84 */
    struct cSndBgmNode *next;   /* 0x88 */
    int bank;                   /* 0x8C bgm bank, biased by 0x80 */
    int reqNo;                  /* 0x90 request number */
    int state;                  /* 0x94 */
    unsigned int flags;         /* 0x98 */
    int param;                  /* 0x9C */
    short wordA;                /* 0xA0 */
    short wordB;                /* 0xA2 */
    int *link;                  /* 0xA4 */
    struct cBgmEntry *entry;    /* 0xA8 */
    int matchWt;                /* 0xAC saveWt must equal this before the node may start */
    int state2;                 /* 0xB0 2 = finished */
    int wait;                   /* 0xB4 countdown, frames */
    int data;                   /* 0xB8 bgm data record */
    int saveWt;                 /* 0xBC */
    int prevWt;                 /* 0xC0 */
    float volume;               /* 0xC4 */
    float fadeTime;             /* 0xC8 */
    float target[2];            /* 0xCC one per track: the weight to reach */
    float step[2];              /* 0xD4 and what is added to it each frame */
} cSndBgmNode;                  /* 0xDC */

/* The sound memory heap hands out chunks tracked by a doubly linked list of blocks.
   Three heaps sit in a row (D_00602F80, D_00603310, D_006036A0), 0x390 bytes apart. */
#define CSND_HEAP_BLK_NUM 0x20
typedef struct cSndMemHeap cSndMemHeap;
typedef struct cSndMemBlk {
    cSndMemHeap *owner;         /* 0x00 */
    struct cSndMemBlk *next;    /* 0x04 */
    struct cSndMemBlk *prev;    /* 0x08 */
    int freeSize;               /* 0x0C bytes still free behind this block */
    int top;                    /* 0x10 first free address */
    int base;                   /* 0x14 address of the chunk, 0 = block unused */
    int size;                   /* 0x18 chunk size */
} cSndMemBlk;                   /* 0x1C */

struct cSndMemHeap {
    cSndMemBlk blk[CSND_HEAP_BLK_NUM];  /* 0x000 block 0 is the whole heap */
    cSndMemHeap *self;          /* 0x380 non-zero while the heap is set up */
    int size;                   /* 0x384 */
    int base;                   /* 0x388 chunk taken from the parent, 0 = none */
    cSndMemHeap *parent;        /* 0x38C */
};                              /* 0x390 */

/* The first block with room for size bytes behind it, and an unused block entry; 0 when there is
 * none. */
cSndMemBlk *cSndMemHeap_FindFitBlk(cSndMemHeap *heap, unsigned int size);
cSndMemBlk *cSndMemHeap_FindUnusedBlk(cSndMemHeap *heap);
/* Take size bytes from the heap; the chunk's address, or 0 (002cd7c8.c). */
int cSndMemHeap_Alloc(cSndMemHeap *heap, int size);

typedef struct cSnd {
    float unk00[3];             /* 0x00 master volumes, set by func_002C9E78 */
    float unk0C[3];             /* 0x0C sub volumes, set by func_002C9E78 */
    cSndBgmNode *bgmHead;       /* 0x18 first BGM node */
    cSndSeVoice *voiceHead;     /* 0x1C first playing voice */
    struct HitSet *hitSet;      /* 0x20 shapes cSndSeVoice_ckHitSet tests a point against (HitNode.h) */
    struct cBgmHit *hit;        /* 0x24 BGM hit table */
    int unk28;                  /* 0x28 cleared by func_002CB070 */
    char unk2C[4];
    int *unk30;                 /* 0x30 a block of table addresses; word 7 is the BGM weight
                                 * table (func_002D05B8) */
    cSndSeVoice *voicePool;     /* 0x34 CSND_VOICE_NUM voices */
    cSndBgmNode *bgmPool;       /* 0x38 CSND_BGM_NODE_NUM nodes */
    cSeData *seEntry;           /* 0x3C sound-effect slot table */
    char unk40[4];
    int f44;                    /* 0x44 */
    int f48;                    /* 0x48 */
    char unk4C[4];
    int bgmAttr;                /* 0x50 the BGM attribute word (cSnd_SetBgmAttr) */
    int bgmAttrPrev;            /* 0x54 bgmAttr as func_002D22F0 found it (0x2D2338) */
    int bgmDefAttr;             /* 0x58 its default (cSnd_SetBgmDefAttr) */
    char unk5C[4];
    /* Volume scales, each stepped toward its target by func_002CAF28. */
    float scale[5];             /* 0x60 [0] a voice with stateFlags bit 0x2, [1] one with bit 0x4
                                 * (and not 0x80000), [2] an object's voice while flags5E4 bit
                                 * 0x8000000 is set, [3] the weight BGM nodes are blended with,
                                 * [4] a voice with stateFlags bit 0x20 */
    float scaleTarget[5];       /* 0x74 */
    float scaleStep[5];         /* 0x88 */
    float f9C;                  /* 0x9C fade ratio, 0..1 */
    float unkA0;                /* 0xA0 what scaleStep[0] is set to each frame (0x2D2330) */
    int fA4;                    /* 0xA4 cleared on resume */
    char unkA8[4];
    unsigned int flagsAC;       /* 0xAC */
    unsigned int flagsB0;       /* 0xB0 */
    char unkB4[0xC];
    cVecQuad listenPos;         /* 0xC0 listener position */
    float listenMtx[16];        /* 0xD0 world to listener matrix */
    int listenMode;             /* 0x110 LISTEN_* */
    char unk114[4];
    int curBank;                /* 0x118 bank of the BGM now playing, unbiased */
    int curReq;                 /* 0x11C its request number */
    int curWt;                  /* 0x120 its stored weight */
    float unk124;               /* 0x124 fade time when func_002CCB58 gives 1 (0x2CCF10) */
    int f128;                   /* 0x128 */
    char unk12C[8];
    int f134;                   /* 0x134 countdown frames */
    int f138;                   /* 0x138 */
    int bgmState;               /* 0x13C eBgmState */
    int seStop[CSND_SE_STOP_NUM];       /* 0x140 */
    cSndSeRecent recent[CSND_SE_RECENT_NUM]; /* 0x160 */
    int recentPos;              /* 0x1E0 */
    char unk1E4[0xC];
    cSeData seTable[CSND_SE_ENTRY_NUM];     /* 0x1F0 sound-effect slots */
    char bgmData[0x88];         /* 0xEF0 two cBgmData records, 0x44 bytes each */
    char unkF78[8];
    cSndSeVoice voice[CSND_VOICE_NUM];      /* 0xF80 voice pool, voicePool points here */
    cSndBgmNode node[CSND_BGM_NODE_NUM];    /* 0x2380 BGM node pool, bgmPool points here */
} cSnd;

/* One entry of the sound-kind table (D_003C3138, 44 entries; D_003C3120 is
   the fallback entry filled in for ids the table does not list). */
typedef struct cSndKindEnt {
    unsigned short id;          /* 0x00 */
    char unk02[2];
    int param[5];               /* 0x04 */
} cSndKindEnt;                  /* 0x18 */

/* Size checks: a negative array size stops the build if a layout drifts. */
typedef char cSndSeVoice_size_check[sizeof(cSndSeVoice) == 0x50 ? 1 : -1];
typedef char cSndBgmNode_size_check[sizeof(cSndBgmNode) == 0xDC ? 1 : -1];
typedef char cSndKindEnt_size_check[sizeof(cSndKindEnt) == 0x18 ? 1 : -1];
typedef char cSndMemHeap_size_check[sizeof(cSndMemHeap) == 0x390 ? 1 : -1];
typedef char cSnd_size_check[sizeof(cSnd) == 0x3140 ? 1 : -1];

cSndKindEnt *func_002D0B88(unsigned short id);
/* Set the BGM attribute word; every node gets `time` (cSnd_SetBgmFadeOutTimeAll; 002cf258.c). */
void cSnd_SetBgmAttr(cSnd *self, int attr, float time);
/* Set or clear bits of the attribute word; the new word. */
int cSnd_AddBgmAttr(cSnd *self, int bits);
int cSnd_ClearBgmAttr(cSnd *self, int bits);
/* The same for the default word, then for the current one. */
void cSnd_SetBgmDefAttr(cSnd *self, int attr, float time);
int cSnd_AddBgmDefAttr(cSnd *self, int bits);
int cSnd_ClearBgmDefAttr(cSnd *self, int bits);
void cSnd_SetBgmFadeOutTimeAll(cSnd *owner, float value);
/* Store the BGM bank, request, weight and fade time (00150738.c). The time comes last: retail
 * loads the three ints before f12 (0x2D2624 to 0x2D263C). */
void cSnd_SetBgmLevel(cSnd *self, int bank, int reqNo, int weight, float time);
/* Set or clear the hit flag of the hit table entries with this id (cSnd.c). */
void cSnd_BgmHitBeSet(cSnd *self, int on, unsigned short id);
/* Set the sequence's level target to level; with now 1, the level too (00373158.c). */
void SetSequenceBlendWeight_3739A0(void *node, int now, float level);
/* Step the BGM areas of the hit table (002d22f0.c). */
void func_002D22F0(cSnd *self);
/* The BGM attribute word (bgmAttr). */
int cSnd_GetBgmAttr(cSnd *self);
/* Row idx of the BGM weight table (shorts), or 0 when no table is loaded. */
short *func_002D05B8(cSnd *self, int idx);
/* One BGM node's state machine, with weights that follow its entry's row (002ccd80.c). */
void func_002CCD80(cSndBgmNode *node);
int cSnd_BgmReqFromEnemies(void *self);
/* Start the death demo's sound. */
void cSnd_DieDemoStart(cSnd *self);
/* Set the default system volumes and copy master and sub channels into the two triples. */
void func_002C9E78(cSnd *self);
/* Play sound-effect slot on a free voice, at pos or, when pos is 0, at the origin; 0 when the slot
   isn't alive or no voice is free (cSnd.c). Retail's SeCall__4cSnd6eSeBlksPfUii. */
int cSnd_SeCall(cSnd *self, int slot, short key1, float *pos, unsigned int idA, int idB);
/* Stop the voice with this handle and keep the handle in the first free seStop entry; nothing for
   handle 0 (002cbba0.c). */
void cSnd_SeStop(cSnd *self, int handle);
/* Play sound-effect slot on a voice bound to obj and its part. Slot 1 stands for
   the enemy group's own slot, found from owner if set, else from obj. */
int cSnd_SeCall_2CBA48(cSnd *self, int slot, short key, struct cObj *obj, struct cObj *owner, struct cParts *part, unsigned int a6, int a7);
/* Play sound-effect slot on a free voice at the origin, with an id pair. */
int cSnd_SeCall_2CB8A0(cSnd *self, int slot, short key1, short idA, short idB, unsigned int a5, int a6);
/* Play sound-effect slot with key unless bit 1 of D_00747A30 is set: through
   cSnd_SeCall_2CBA48 on voice if it is set, else through cSnd_SeCall_2CB8A0. */
void cSnd_SeCallGlobal(void *unused, int slot, short key, void *voice);
/* Fade the sound with this driver handle out (0: every sound); -1 when no request is free
   (0x375050). */
int func_00375050(int handle, short fade);
/* Fade out every voice with this key, or release it if it has no live handle. */
void cSnd_SeFadeVoicesByKey(cSnd *self, short key, short fade);
/* Detach every voice from an object. */
void cSnd_SeDetachObj(cSnd *self, void *obj);
/* Calls Forward325C98_325DC0(0); self is unused. */
void func_002CA690(cSnd *self);
/* Set the BGM state word (bgmState, an eBgmState). */
void cSnd_SetBgmState(cSnd *self, int state);
/* Start BGM request reqNo: reuse its live node or claim a free one, then fade the rest. */
void cSnd_BgmEventStart(cSnd *self, int reqNo, int a2, int a3);
/* Fade request reqNo's node to level over time; a weight of 0 or more also rescales its
 * blend. */
void cSnd_BgmEventFade(cSnd *self, int reqNo, float time, float level, float weight);
/* Fade out every unfinished BGM node and flag it 0x100000; bring the flagged ones back. */
void cSnd_BattleBgmAllPause(cSnd *self, float time);
void cSnd_BgmFlaggedNodeKick(cSnd *self, float arg);
/* Quiet the sound effects and BGM (001ddf08.c), and shut the sound data down (0013ed28.c). */
void cSnd_quietAll(cSnd *self);
void cSnd_shutdown(cSnd *self);
/* 1 when nothing is stopped and no live looping sequence is unheld. */
int cSnd_isNoLoopVoice(cSnd *self);
/* Hit test of pos against the shapes of hitSet: 0 when there is no set (or it
 * has the wrong version, which drops it). Otherwise it walks the shapes from
 * node[num - 1] down to node[0], and the first live one that contains the
 * point decides (1 when its result word is set); with none, the set's default
 * answer. */
int cSndSeVoice_ckHitSet(cSnd *self, float *pos);
/* Clear hit (0x24), hitSet (0x20) and the word at 0x28. Retail stores 0x28,
 * 0x24, 0x20; SN rotates the source order into that. */
void func_002CB070(cSnd *self);

struct SndSeParam;                      /* SndSeParam.h */

/* 1 when the node is silent: func_00373A50 gives 0, or its volumes are all 0 or less. */
int func_00373A78(cSndBgmNode *node);
/* Per-frame step of one BGM node. */
void cSndBgmNode_StepState(cSndBgmNode *node);
void cSndBgmNode_FadeOut(cSndBgmNode *node, float time);
void cSndBgmNode_FadeIn(cSndBgmNode *node, float time);
void cSndBgmNode_FadeTo(cSndBgmNode *node, float to, float time);
void cSndBgmNode_SetFlagsFade(cSndBgmNode *node, unsigned int setBits, unsigned int clearBits,
                              float time);
void cSndBgmNode_SetFlagsFadeOut(cSndBgmNode *node, int setBits, float time);
void cSndBgmNode_Resume(cSndBgmNode *node);
void cSndBgmNode_Release(cSndBgmNode *node);
int cSnd_BgmNodeStart(cSndBgmNode *node, int bank, int reqNo, int state, unsigned int param,
                      int wordA, int wordB);
int cSnd_BgmNodeSet(cSndBgmNode *node, int bank, int reqNo, int state, unsigned int param,
                    int wordA, int wordB);
void cSndBgmNode_Init(cSndBgmNode *node);
/* Take an unused BGM node and initialise it, or 0 when all are in use. */
cSndBgmNode *cSnd_AllocBgmNode(cSnd *self);
/* Weigh track of the node's sequence by weight; track -1 is every track. */
void UpdateSequenceNodeWeighted_373560(void *node, int track, float weight);
/* The weight of track, and the node's word at 0x50. */
float GetSequenceBlendWeight_373938(void *node, int track);
/* Set bits of the sequence's flags, or clear them. */
void SetSequenceFlags_373810(void *node, int bits);
void ClearFlagBits_373858(void *node, unsigned int bits);
/* The sequence's track count; 1 when bit 0x2 of its flags is set. */
int func_00373B30(void *node);
int func_00373A58(void *node);
/* Set the weight of track idx, of every track when idx is below 0. */
void func_003738A0(void *node, int idx, float weight);
/* Update the node's saved weight; 1 when it plays the current request. */
int func_002CCB58(cSndBgmNode *node);
/* Start the node's sequence; 0 when it can't. */
int cSndBgmNode_Start(cSndBgmNode *node);
void SetSequenceParam_373A18(void *node, int param);
/* The node playing request reqNo of bank (without the 0x80 its bank field adds), or 0. */
cSndBgmNode *cSnd_FindBgmNode(cSnd *self, int bank, int reqNo);
/* The BGM request the stage wants now; -2 for none. */
int cSnd_GetStageBgmReq(cSnd *self, unsigned short stage);
/* Stops the BGM event's nodes and releases the paused ones; with keep 1 nothing is faded out. */
void cSnd_BgmEventStop(cSnd *self, int keep);
/* Per-frame BGM update. */
void cSnd_BgmControl(cSnd *self);
/* Per-frame sound update: run every sub-update, then fade out and clear each SeStop handle
 * that is set. */
void cSnd_update(cSnd *self);
/* The stage's BGM control, called by cSnd_BgmControl. */
void func_002D0EA0(cSnd *self);

/* Reads the sound table row (bank, no) into out; 0, or -1 when it can't. */
int cSnd_SeCheckParam(void *self, short bank, short no, struct SndSeParam *out);
/* 1 when (id, code) is in the recent-call ring under key (any key when key is 0), or when more
 * than n of its entries for id have a code from lo to hi. */
int func_002CBD10(cSnd *self, short id, short code, int key, short lo, short hi, int n);
/* Looks for a voice with keys a and b other than skip. Mode 2 gives the one with the lowest pri
 * among those with pri <= maxPri; 0 and 1 give the first whose flags bit 0 is clear or set. */
cSndSeVoice *func_002CBF78(cSnd *self, cSndSeVoice *skip, short a, short b, int mode, int maxPri);
/* Pushes a call onto the recent-call ring. */
void cSnd_SeRecentPush(cSnd *self, int a, int b, int key);
/* Clear a voice. */
void cSndSeVoice_Init(cSndSeVoice *v);
/* The playing voice that holds this driver handle, or 0. */
cSndSeVoice *cSnd_FindVoiceByHandle(cSnd *self, int handle);
/* Bind a free voice to obj, or to its part, or to nothing when obj is 0, and start it. */
int cSndSeVoice_Bind(cSndSeVoice *v, short key0, short key1, struct cObj *obj, struct cParts *part,
                     int flags, int delay);
/* The same at the fixed position pos; 0 is the origin (0x2CDE28). */
int cSndSeVoice_BindMtx(cSndSeVoice *v, short key0, short key1, float *pos, int flags, int delay);
/* An unused voice, or 0. */
cSndSeVoice *cSnd_AllocVoice(cSnd *self);
int cSndSeVoice_StartAtOrigin(cSndSeVoice *v, short key0, short key1, short idA, short idB, int a5,
                              int a6);
void cSndSeVoice_Release(cSndSeVoice *v, short key, int mode);
/* Start voice v on sound (key0, key1) after delay frames; the driver's handle, or 0. */
int cSndSeVoice_Setup(cSndSeVoice *v, short key0, short key1, int flags, int delay);
int cSndSeVoice_CheckEnd(cSnd *self, int idx);
void cSndSeVoice_Link(cSndSeVoice *voice);
void cSndSeVoice_Unlink(cSndSeVoice *voice);

/* Set the scale targets for the game's state, then step each of the five scales one step
 * (002caf28.c). */
void func_002CAF28(cSnd *self);

/* Set a scale's target and the step func_002CAF28 moves it by, 0.1 a call. Our guess: with the
 * members written directly, func_002CAF28 loads D_003BD930 before its stores; retail loads it
 * after them (0x2CAF5C..0x2CAF6C). */
static __inline__ void cSnd_setFade(float *target, float *step, float value)
{
    *target = value;
    *step = 0.1f;
}

/* The game's one sound manager. */
extern cSnd D_005FEE00;
extern cSndKindEnt D_003C3120; /* fallback entry, just before the table */

/* The sound system object. A helper, not &D_005FEE00 at each use: the plain
 * spelling is 11 words off in cSndSeVoice_Play, 3 in func_002CEA00 and 6 in
 * cSnd_CalcListenerPanDist. */
static __inline__ cSnd *sndSys(void)
{
    return &D_005FEE00;
}

/* *dst = the quadword at src; returns dst: the copy SN makes of a cVec passed
 * by value. Copied with CVEC_COPY before the call instead:
 * 12 words off in cSndSeVoice_Play and
 * 8 in func_002CEA00. */
static __inline__ cVec *copyVecArg(cVec *dst, const void *src)
{
    VU0_LQC2_SQC2_MEM(4, dst, src);
    return dst;
}

/* Pan angle and distance of a sound at pos as the listener hears it. *pan
 * gets the angle in degrees (0..359); *dist the distance, made up to 2.04
 * times longer for sounds behind the listener, clamped to 0..32000. Either
 * output may be 0. self, the sound's owner, is not read. */
void cSnd_CalcListenerPanDist(void *self, cVec *pos, short *dist, short *pan);
/* Load sound banks 0 and 3 and the first BGM from disc, a frame at a time
 * until each is ready; returns early when the BGM bank has nothing to load. */
void cSnd_LoadStartupBanks(cSnd *self);
/* Slot idx of the sound-effect table (seEntry). */
cSeData *cSnd_GetSeData(cSnd *self, int idx);
/* Load bank no into sound-effect slot `slot`, as cSeData_LoadNumbered does (0x2CB6A0). */
int cSnd_SeLoadNo(cSnd *self, int slot, int no);
/* First id of the enemy sound group that lists id, or id itself when none does. */
int cSnd_getEmSeGroupOwner(cSnd *self, int id);
/* Which of the 12 enemy slots listed at D_0044CE48 holds the bank of enemy objId's group
 * and has not failed to load, or -1. */
int cSnd_EmSeFind(cSnd *self, int objId);
/* As cSnd_EmSeFind, for a bank that is alive: the slot to start the enemy's own sound from. */
int cSnd_EmSeCheck(cSnd *self, int objId);
/* First of the 12 enemy slots listed at D_0044CE48 with no owner, or -1. */
int cSnd_FindFreeSe(cSnd *self);
/* Load the bank of enemy id's group into a free enemy slot. Returns the slot, or
 * -1 when nothing was loaded: a cutscene is running, id is outside EMSE_BASE
 * to EMSE_END - 1, the group already has a slot, no slot is free, or the load failed. */
int func_002CB278(cSnd *self, int id);
/* Load the bank image buf into a slot from 0x14 to 0x33; the slot, or -1. */
int cSnd_ReserveSeSlot(cSnd *self, cSeBuf *buf);
/* The slot from 0x14 to 0x33 that is alive and holds the bank image buf, or -1. */
int cSnd_FindSeSlotById(cSnd *self, cSeBuf *buf);

/* Change the music to the current stage's (002cf310.c). */
void cSnd_BgmStageChange(cSnd *self);

/* Stop every voice and the music, then close the sound's heaps. */
void func_002CA040(void *self);
/* Set the sound's work up again. */
void func_002C9F58(void *arg);

/* 00145410.c; func_002CABE8 is assembly. A room start passes D_005FEE00 to both. */
void func_002CA8C8(void *a0);
void func_002CABE8(cSnd *self);

#endif /* GODHAND_CSND_H */
