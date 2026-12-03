/* include/godhand/SndEntry.h - the sound voice table.
 *
 * The table holds SND_VOICE_NUM 0x40-byte entries. An entry is live while
 * `active` is nonzero. Names are ours; unnamed fields stay as padding.
 */
#ifndef GODHAND_SNDENTRY_H
#define GODHAND_SNDENTRY_H

#define SND_VOICE_NUM         0x60
#define SND_VOICE_FLAG_SKIP   0x10   /* SndVoice.flags: ignored by the id search */

typedef struct SndVoice {
    unsigned short active;              /* 0x00 */
    short unk02;
    int id;                             /* 0x04 0 matches any voice */
    unsigned char flags;                /* 0x08 */
    char unk09[0x37];
} SndVoice;                             /* 0x40 */

/* The driver parameters of a voice that plays, as cSndSeVoice_Play and
 * func_002CEA00 fill them. 0x30 bytes: InitSoundEntry_375B90 and
 * InitSoundBlock_374D98 clear 0x30, BuildSoundNode_374DF8 and
 * AddSoundEntry_374F30 copy 0x30, and cSndSeVoice_Update keeps one at sp+0
 * with $ra saved at sp+0x30 (0x2CDA90). Named as far as the voice functions
 * and the driver read it. */
typedef struct SndEntryParam {
    char unk00[0xA];
    unsigned short dirty;               /* 0x0A which values changed this frame */
    unsigned short unk0C;               /* 0x0C */
    unsigned short unk0E;               /* 0x0E flags: 1 keeps the volume, 2 the pitch, 4 the pan; 0x8000 (set by the clear) builds no node */
    short volL;                         /* 0x10 */
    short volR;                         /* 0x12 */
    short pitch;                        /* 0x14 */
    short pan;                          /* 0x16 */
    char unk18[4];
    unsigned short unk1C;               /* 0x1C */
    char unk1E[0xA];
    unsigned short unk28;               /* 0x28 */
    char unk2A[6];
} SndEntryParam;                        /* 0x30 */

typedef char SndEntryParam_size_check[sizeof(SndEntryParam) == 0x30 ? 1 : -1];

/* Scale the volume and set unk1C for the listener distance dist, unless flag 1
 * is set or the sound's word at 0x10 of its D_0076DF10 entry is 0; -1 when the
 * driver refuses a value, else 0. */
int UpdateEntryVolume_3751B8(SndEntryParam *e, short dist);
/* Set the pitch from the driver's answer for pan (unless flag 2 is set) and
 * the pan itself (unless flag 4 is set); returns that answer (the callers treat
 * -1 as refused), 0 when flag 2 is set. */
int UpdateEntryParams_3752A0(SndEntryParam *e, int pan);
/* Queue a new driver node for e under sound id (a new id when 0); returns the
 * id, or 0 for an empty entry or no free node. */
int BuildSoundNode_374DF8(SndEntryParam *e, int id);
/* Queue an update of sound id with e; -1 when no node is free, else 0. */
int AddSoundEntry_374F30(int id, SndEntryParam *e);

#endif
