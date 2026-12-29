/* include/godhand/SndEntry.h - the sound voice table.
 *
 * The table holds SND_VOICE_NUM 0x40-byte entries. An entry is live while
 * `active` is nonzero. Names are ours; unnamed fields stay as padding.
 */
#ifndef GODHAND_SNDENTRY_H
#define GODHAND_SNDENTRY_H

#include "godhand/SndSeParam.h"
#include "godhand/sndRamp.h"

#define SND_VOICE_NUM         0x60
#define SND_VOICE_FLAG_SKIP   0x10   /* SndVoice.flags: ignored by the id search */

/* A row of a sequence bank (SdeSsqTblGet, 0x30 bytes apart), and the values to set in one that
 * plays. The names are SndSlot's, which SndSlot_startFromDesc fills from it (0x3760B4 to
 * 0x376170). */
typedef struct SndSsqParam {
    short blkNo;                        /* 0x00 */
    short reqNo;                        /* 0x02 */
    short smpNo;                        /* 0x04 */
    unsigned char useType;              /* 0x06 */
    unsigned char chNo;                 /* 0x07 */
    signed char prioNo;                 /* 0x08 */
    signed char slotNo;                 /* 0x09 the sound slot it plays in (0x376A10) */
    unsigned short paraChg;             /* 0x0A which values cmdParaChg copies */
    unsigned short efx;                 /* 0x0C */
    unsigned short flags;               /* 0x0E SNDSE_FLAG_DUMMY, SNDSE_FLAG_TAKE_SAME */
    SndRamp fade;                       /* 0x10 */
    short steVol;                       /* 0x18 */
    short srdVol;                       /* 0x1A */
    short stePan;                       /* 0x1C */
    char unk1E[6];
    short dopPch;                       /* 0x24 */
    signed char unk26;                  /* 0x26 */
    char unk27[9];
} SndSsqParam;
typedef char SndSsqParam_size_check[sizeof(SndSsqParam) == 0x30 ? 1 : -1];

typedef struct SndVoice {
    unsigned short active;              /* 0x00 */
    short workId;                       /* 0x02 its index (0x377E28) */
    int id;                             /* 0x04 0 matches any voice */
    unsigned char flags;                /* 0x08 */
    unsigned char unk09;                /* 0x09 */
    short cmd;                          /* 0x0A for a live slot: 0 fades it, else changes it */
    char unk0C[4];
    SndSsqParam tbl;                    /* 0x10 */
} SndVoice;                             /* 0x40 */
typedef char SndVoice_size_check[sizeof(SndVoice) == 0x40 ? 1 : -1];

extern SndVoice D_0076F050[SND_VOICE_NUM];
/* The first active voice with this id (0: any), skipping SND_VOICE_FLAG_SKIP ones, or 0. */
SndVoice *SndVoice_find(int id);
/* A free voice, or 0. */
SndVoice *func_00376978(void);

/* Scale steVol, copy it to srdVol and set dopPch for the listener distance dist, unless flag 1 is
 * set or the bank has no tbl; -1 when the driver refuses a value, else 0. */
int UpdateEntryVolume_3751B8(SndSeParam *e, short dist);
/* Set stePan from the direction dir (unless flag 2 is set) and srdDir to dir (unless flag 4 is
 * set); returns func_00378180's answer (the callers treat -1 as refused), 0 when flag 2 is set. */
int UpdateEntryParams_3752A0(SndSeParam *e, int dir);
/* Queue a request that starts the sound e under sound id (a new id when 0); returns the id, or 0
 * for an empty record or no free request. */
int BuildSoundNode_374DF8(SndSeParam *e, int id);
/* Queue an update of sound id with e; -1 when no request is free, else 0. */
int AddSoundEntry_374F30(int id, SndSeParam *e);
/* Clear the record and mark it empty (SNDSE_FLAG_DUMMY). */
void InitSoundBlock_374D98(short bank, short reqNo, SndSeParam *e);
void InitSoundEntry_375B90(short blkNo, short reqNo, SndSsqParam *e);
/* Queue a request that starts the sequence e; its new id, or 0. */
int BuildSoundEvent_375BF0(SndSsqParam *e);
/* Queue a change of sequence id to e's values; -1 when no voice is free, else 0. */
int BuildSoundEventCd0_375CD0(int id, SndSsqParam *e);
/* Queue a fade of sequence id, or of each live one, to volume vol in count steps; -1 when no voice
 * is free, else 0. */
int BuildSoundEventEntry_375E78(int id, short vol, short count);
int ForwardSoundEventAll_375DE0(short vol, short count);

#endif
