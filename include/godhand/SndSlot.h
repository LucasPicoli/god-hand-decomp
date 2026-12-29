/* include/godhand/SndSlot.h - the sound slot table.
 *
 * D_00770850 holds SND_SLOT_NUM slots of 0xE0 bytes. A slot is live while
 * `state` is nonzero. Each frame the update pass walks the table: a slot
 * with SND_SLOT_CHECK set is validated first, then its state is advanced.
 * workId, blkNo, useType, chNo, funcBit, bitFlag, plSteVol, plSrdVol, stePan,
 * dopPch and trk are SDE_SSQ_CTL's names in the debug info of Viewtiful Joe 2
 * (PS2, 6 Aug 2004); the others are ours.
 * Offsets are exact. A field we can't name stays as unkNNN.
 */
#ifndef GODHAND_SNDSLOT_H
#define GODHAND_SNDSLOT_H

#include "godhand/SndCue.h"

#define SND_SLOT_NUM     0x30
#define SND_SLOT_SIZE    0xE0
/* SndSlot.state: set by ssqPodEnd, the script is over. The update pass then stops running the
 * script (0x376398) and frees the slot once func_0037D0A8 returns 0 for its id (0x376410 to
 * 0x376424); until then the cues still run (0x3763C4). */
#define SND_SLOT_CHECK   0x1000

typedef struct SndSlot {
    unsigned short state;       /* 0x00 0 means free */
    unsigned short workId;      /* 0x02 */
    int id;                     /* 0x04 0 means no voice yet */
    short blkNo;                /* 0x08 index into D_0076EA50 */
    char unk0A[4];
    unsigned char useType;      /* 0x0E */
    unsigned char chNo;         /* 0x0F first voice channel */
    char unk10[4];
    unsigned short funcBit;     /* 0x14 */
    unsigned short bitFlag;     /* 0x16 */
    char unk18[0x24 - 0x18];
    short plSteVol;             /* 0x24 to 0x2A: the play parameters a voice request copies */
    short plSrdVol;             /* 0x26 */
    short stePan;               /* 0x28 */
    short dopPch;               /* 0x2A */
    char unk2C[4];
    SndCueCmd *pc;              /* 0x30 the next script command */
    char unk34[4];
    int wait;                   /* 0x38 updates left before the next command */
    signed char kind;           /* 0x3C cue slot of the command in flight */
    signed char sub;            /* 0x3D handler index of the command in flight */
    char unk3E[2];
    SndCueSlot trk[SNDCUE_NUM]; /* 0x40 */
} SndSlot;                      /* 0xE0 */

typedef char SndSlot_size_check[sizeof(SndSlot) == SND_SLOT_SIZE ? 1 : -1];
typedef char SndSlot_blkNo_check[((int)&((SndSlot *)0)->blkNo == 0x08) ? 1 : -1];
typedef char SndSlot_useType_check[((int)&((SndSlot *)0)->useType == 0x0E) ? 1 : -1];
typedef char SndSlot_funcBit_check[((int)&((SndSlot *)0)->funcBit == 0x14) ? 1 : -1];
typedef char SndSlot_plSteVol_check[((int)&((SndSlot *)0)->plSteVol == 0x24) ? 1 : -1];
typedef char SndSlot_pc_check[((int)&((SndSlot *)0)->pc == 0x30) ? 1 : -1];
typedef char SndSlot_trk_check[((int)&((SndSlot *)0)->trk == 0x40) ? 1 : -1];

extern SndSlot D_00770850[SND_SLOT_NUM];

/* the script's command handlers, by SndSlot.sub; a nonzero result keeps pc where it is */
extern int (*D_003F2188[])(SndSlot *slot, SndCueSlot *cue);

/* Step the slot's script one update: count down the current wait, then run commands. */
void ssqCtlPodMain(SndSlot *slot);
/* Count down each waiting cue of slot, and play the ones whose delay is 0. */
void ssqCtlTrkControl(SndSlot *slot);
/* Queue a voice request for cue. */
void func_00376B80(SndSlot *slot, SndCueSlot *cue);

#endif
