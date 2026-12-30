/* include/godhand/seqNode.h - sequence nodes, links and stop commands (sn code at 0x37C330..).
 *
 * Field names are ours, except SeqLink.prio and SeqCmd.tbl (Viewtiful Joe 2's debug info); offsets
 * are exact.
 */
#ifndef GODHAND_SEQNODE_H
#define GODHAND_SEQNODE_H

#include "godhand/SndSeParam.h"
#include "godhand/sndRamp.h"

struct SndSlot;                         /* SndSlot.h */

typedef struct SeqNode {
    unsigned short flags;       /* 0x00 */
    short id;                   /* 0x02 */
    unsigned char cmdFlags;     /* 0x04 the request's flags */
    unsigned char kind;         /* 0x05 the request's mask */
    unsigned short sub;         /* 0x06 */
    struct SeqNode *parent;     /* 0x08 */
    int busy;                   /* 0x0C */
    int owner;                  /* 0x10 */
    int slotId;                 /* 0x14 SeqCmd.slotId, or its track's id (0x377AC0) */
    unsigned short link;        /* 0x18 to 0x24: the request's fields of these names (0x3782E0) */
    short trkId;                /* 0x1A */
    unsigned short bank;        /* 0x1C */
    unsigned short reqNo;       /* 0x1E */
    unsigned short smpNo;       /* 0x20 */
    unsigned short efx;         /* 0x22 */
    unsigned short plBitFlag;   /* 0x24 */
    unsigned short plSteVol;    /* 0x26 */
    unsigned short plSrdVol;    /* 0x28 */
    short gain;                 /* 0x2A plSteVol or plSrdVol, by the output mode */
    unsigned short plStePan;    /* 0x2C */
    unsigned short plDopPch;    /* 0x2E part of the pitch at 0x4A (0x37CFF0) */
    SndRamp fade;               /* 0x30 */
    short steVol;               /* 0x38 */
    short srdVol;               /* 0x3A */
    short vol;                  /* 0x3C steVol or srdVol, by the output mode, times 0x100 */
    unsigned short weight;      /* 0x3E high byte is the update weight */
    short stePan;               /* 0x40 */
    short angle;                /* 0x42 degrees */
    short pan;                  /* 0x44 0..0x7F, 0x40 is centre */
    unsigned short rndPch;      /* 0x46 */
    unsigned short dopPch;      /* 0x48 */
    unsigned short unk4A;       /* 0x4A rndPch + dopPch, and plDopPch without kind bit 0 */
    unsigned short unk4C;       /* 0x4C */
    unsigned short unk4E;       /* 0x4E */
} SeqNode;
typedef char SeqNode_size_check[sizeof(SeqNode) == 0x50 ? 1 : -1];

typedef struct SeqLink {
    unsigned short flags;       /* 0x00 */
    short id;                   /* 0x02 */
    unsigned char cmdFlags;     /* 0x04 the request's flags */
    unsigned char kind;         /* 0x05 the request's mask */
    unsigned short bankEnt;     /* 0x06 the sound's entry in the bank's extra block (0x37C6C8) */
    SeqNode *node;              /* 0x08 */
    unsigned int age;           /* 0x0C frames alive, saturates at 0xFFFFFFFF */
    int owner;                  /* 0x10 */
    int slotId;                 /* 0x14 the id of the sound slot that plays it (0x37D0A8) */
    short link;                 /* 0x18 SeqCmd.link */
    short bank;                 /* 0x1A the sound's bank (0x37D100) */
    short reqNo;                /* 0x1C */
    signed char prio;           /* 0x1E a sound of lower priority can't take the channel */
    char unk1F;
} SeqLink;

typedef char SeqLink_size_check[sizeof(SeqLink) == 0x20 ? 1 : -1];
typedef char SeqLink_age_check[((int)&((SeqLink *)0)->age == 0x0C) ? 1 : -1];
typedef char SeqLink_prio_check[((int)&((SeqLink *)0)->prio == 0x1E) ? 1 : -1];

/* A queued sound request (0x50 bytes, 48 of them at D_0076B9C0). */
typedef struct SeqCmd {
    unsigned short used;        /* 0x00 nonzero while queued */
    short id;                   /* 0x02 pool index */
    int owner;                  /* 0x04 */
    int slotId;                 /* 0x08 the id of the sound slot that asked (0x376C18) */
    unsigned char flags;        /* 0x0C SEQCMD_F_* */
    unsigned char mask;         /* 0x0D */
    short all;                  /* 0x0E -1 when cleared */
    short arg;                  /* 0x10 */
    short link;                 /* 0x12 -1 when cleared */
    short trkId;                /* 0x14 SndCueSlot.workId */
    unsigned short plBitFlag;   /* 0x16 to 0x1E: the slot's play parameters, copied by */
    short plSteVol;             /* 0x18 SdeSsqVexeComParaSet (0x376CF8) */
    short plSrdVol;             /* 0x1A */
    short plStePan;             /* 0x1C */
    short plDopPch;             /* 0x1E */
    SndSeParam tbl;             /* 0x20 the sound's parameters; the channel allocators take them */
} SeqCmd;

typedef char SeqCmd_size_check[sizeof(SeqCmd) == 0x50 ? 1 : -1];
typedef char SeqCmd_tbl_check[((int)&((SeqCmd *)0)->tbl == 0x20) ? 1 : -1];

#define SEQCMD_M_ALT      0x01  /* mask: take the channel from SdeVmngOpenForIss */
#define SEQCMD_M_SEQUENCE 0x08  /* mask: the request plays a sequence */

#define SEQCMD_F_STOP   0x10    /* a stop request rather than a start */
#define SEQCMD_NUM      48

extern SeqCmd D_0076B9C0[SEQCMD_NUM];
extern int vexeCmdExec(SeqCmd *c);
/* Return a free request, or 0. */
SeqCmd *func_0037D170(void);
/* Copy slot's play parameters to c's plBitFlag to plDopPch. */
void SdeSsqVexeComParaSet(struct SndSlot *slot, SeqCmd *c);
/* 1 when a start of sound id is queued, 2 when a channel plays it, else 0. */
int SdeIssStatusGetBySndId(int id);
/* A new sound id. */
int SdeSndIdNew(void);
extern void SdeVoiceExecute(void);
extern int func_0037BF10(SeqCmd *h);

/* A sequence that plays: one stream, or two blended tracks when count is 2. cSndBgmNode starts with
 * the same fields. */
typedef struct SndVoiceNode {
    int stream;                 /* 0x00 */
    char pad04[0xC];
    int unk10;                  /* 0x10 what GetSequenceHandle_373B68 returns */
    union {
        struct {
            float cur;          /* 0x14 current volume */
            float vol;          /* 0x18 */
            float steps;        /* 0x1C frames left in the fade */
            float target;       /* 0x20 */
            char pad24[8];
            float level;        /* 0x2C */
            float levelTarget;  /* 0x30 */
        } one;
        struct {
            float cur[2];       /* 0x14 */
            float vol[2];       /* 0x1C */
            float steps[2];     /* 0x24 */
            float target[2];    /* 0x2C */
            char pad34[8];
            float level;        /* 0x3C */
            float levelTarget;  /* 0x40 */
        } two;
    } u;
    char pad44[4];
    int handle;                 /* 0x48 */
    int flags;                  /* 0x4C */
    int wait;                   /* 0x50 frames before the fade runs */
    int mode;                   /* 0x54 */
    int count;                  /* 0x58 tracks */
    char unk5C[15];             /* 0x5C ent's unk11 */
    char unk6B;
    SndSeBankEnt *entTbl;       /* 0x6C the bank's entries */
    SndSeBankEnt *ent;          /* 0x70 the one that plays */
    int unk74;                  /* 0x74 */
    int entry;                  /* 0x78 its index */
    int unk7C;                  /* 0x7C */
    struct cVtEnt *vt;          /* 0x80 */
} SndVoiceNode;
typedef char SndVoiceNode_size_check[sizeof(SndVoiceNode) == 0x84 ? 1 : -1];

/* SndVoiceNode.flags, from the functions of 00373158.c; the names are ours. */
#define SNDSEQ_F_SET      0x02          /* an entry is set, or the sequence was paused */
#define SNDSEQ_F_KEEP     0x10u         /* pass reset 1 to func_00373D90; unsigned: retail
                                         * builds the inverted mask with lui and ori (0x373238) */

extern SndVoiceNode D_0076A600[3];

/* One voice pair of a channel. */
typedef struct SndChTrk {
    short vol;                  /* 0x0 */
    short unk2;
    short unk4;
    short unk6;
} SndChTrk;

/* A sound channel (0xA0 bytes); flags is nonzero while it is in use. */
typedef struct SndCh {
    unsigned short flags;       /* 0x00 */
    unsigned short id;          /* 0x02 */
    int handle;                 /* 0x04 */
    unsigned short unk08;       /* 0x08 */
    unsigned short unk0A;       /* 0x0A */
    unsigned short unk0C;       /* 0x0C */
    unsigned char prio;         /* 0x0E */
    unsigned char unk0F;        /* 0x0F */
    short unk10;                /* 0x10 */
    unsigned short unk12;       /* 0x12 */
    unsigned short kind;        /* 0x14 indexes the channel handler table */
    short unk16;                /* 0x16 */
    int slot[8];                /* 0x18 node handle per voice */
    SndChTrk trk[4];            /* 0x38 */
    int unk58;                  /* 0x58 */
    short steVol;               /* 0x5C */
    short srdVol;               /* 0x5E */
    unsigned short tblA[4];     /* 0x60 per voice pair */
    unsigned short tblB[4];     /* 0x68 per voice pair */
    unsigned short tblC[4];     /* 0x70 [0] and [1]: the pair's two voices */
    unsigned int voiceNum;      /* 0x78 */
    int unk7C[5];               /* 0x7C */
    char unk90[0x10];
} SndCh;
typedef char SndCh_size_check[sizeof(SndCh) == 0xA0 ? 1 : -1];

extern SndCh D_0076E910[];

/* Per-SPU2-core state (two cores, 0x20 bytes each). */
typedef struct SndCore {
    unsigned short used;        /* 0x00 */
    unsigned short unk02;       /* 0x02 */
    unsigned short volL;        /* 0x04 */
    unsigned short volR;        /* 0x06 */
    unsigned short unk08;       /* 0x08 */
    unsigned short unk0A;       /* 0x0A */
    int effEnd;                 /* 0x0C end of the core's effect area in SPU2 RAM */
    int handle;                 /* 0x10 */
    short core;                 /* 0x14 */
    char unk16[0x20 - 0x16];
} SndCore;

extern SndCore D_0076A7D4[2];
/* Copy src's fields up to effEnd to a core and get its handle; -1 when one is out of range,
 * else 0. */
int StoreSoundEntry_3749D8(short core, SndCore *src);
extern int func_00374AE0(int id);
extern void sdeEfxWorkClear(void);

/* One voice in the output block posted to the sound driver (0x20 bytes, 64 of them). */
typedef struct SndVoiceOut {
    unsigned short flags;       /* 0x00 */
    unsigned char b2;
    unsigned char b3;
    int w4;
    int w8;
    unsigned short hC, hE, h10, h12, h14, h16, h18, h1A, h1C;
    char pad1E[2];
} SndVoiceOut;

extern SndVoiceOut D_0076A9C0[64];
#define SEQ_NUM 51

extern SeqLink D_0076C8C0[SEQ_NUM];
extern SeqNode D_0076CF20[SEQ_NUM];

/* Take a free voice node with the selected allocator: any, one in chNo's bank, or node chNo itself
 * (D_003F2810). 0 when none is free. */
extern SeqNode *SdeVregOpen(int chNo);
/* Take a channel for the sound e, stopping another sound if it may; 0 when it can't. */
extern SeqLink *SdeVmngOpenForIss(SndSeParam *e);
/* Channel p->chNo itself, or 0 when it is in use. */
SeqLink *SdeVmngOpenNml(SndSeParam *p);
/* The channel that plays sound id owner; one that plays bank; or 0. */
SeqLink *func_0037D060(int owner);
SeqLink *func_0037D100(unsigned short bank);
/* Set the node's output pitch, unk4A. */
void SdeVregOutPchCalc(SeqNode *n);
/* May the request's sound play in the current output mode? */
int func_0037C630(SeqCmd *c);
/* A channel whose kind has no bit 0 and that plays for the sound slot slotId, or 0. */
SeqLink *func_0037D0A8(int slotId);
/* A queued start of a sound of this bank whose mask has a bit of mask, or 0. */
SeqCmd *func_0037D220(unsigned char mask, short bank);
/* The same for sound id owner (0: any). */
SeqCmd *SeqCmd_findStartByMask(unsigned char mask, int owner);
extern void SdeVmngClose(SeqNode *n);
extern void SdeVregClose(SeqNode *n);
/* Apply bit m of the request's paraChg to a node that plays: 1 or 2, a volume; 4, the pan and
 * direction; 8, the pitch. The last two don't read m. */
void func_0037C5C8(SeqNode *n, SeqCmd *c, unsigned short m);
void func_0037C5F8(SeqNode *n, SeqCmd *c, unsigned short m);
void cmdParaPch(SeqNode *n, SeqCmd *c, unsigned short m);
/* Scale the node's two volumes by its bank entry. */
void func_0037C6A0(SeqNode *n);
/* Fill a channel, or a node's volumes and pitch, from the request. */
void func_0037C160(SeqLink *link, SeqCmd *c);
void func_0037C228(SeqNode *n, SeqCmd *c);
void func_0037C2A8(SeqNode *n, SeqCmd *c);
void vregPchSet(SeqNode *n, SeqCmd *c);
/* Clear a node and copy the request's ids and flags to it. */
void vregInit(SeqNode *n, SeqCmd *c);
/* A random pitch between the record's rndPchL and rndPchH. */
short SdeVregRndPchGet(SndSeParam *e);
/* Set the node's gain, vol and weight from the system levels. */
void SndMix_calcVoiceLevel(SeqNode *n);
extern void func_0037D820(SeqNode *n);
extern void func_0037D8B8(SeqNode *n, short arg);
extern void func_0037D558(SeqNode *self);
extern void func_0037C720(SeqNode *self);
extern void func_003780F8(unsigned short angle, float *l, float *r);
extern int SdeSystemOutModeGet(void);   /* sound output mode: 0 mono, 1 stereo, 2 surround */

/* The node's word at 0x48 (definition in 002b5e50.c). */
int func_00373A50(void *node);

extern SeqLink D_0076CEC0[3];

#endif /* GODHAND_SEQNODE_H */
