/* include/godhand/SndCue.h - the timed cue slots of a sound slot (SndSlot.h).
 *
 * A SndSlot holds eight 0x14-byte cue slots from 0x40. A slot is live while
 * its flags are nonzero. A live slot that has not fired counts delay down once
 * per update and fires (SNDCUE_F_FIRED set, then handled) when it reaches 0.
 * flags is our name; the other fields of SndCueSlot are SND_SSQ_TRK's in the
 * debug info of Viewtiful Joe 2 (PS2, 6 Aug 2004). Offsets are exact.
 */
#ifndef GODHAND_SNDCUE_H
#define GODHAND_SNDCUE_H

#define SNDCUE_NUM      8       /* cue slots per sound slot */
#define SNDCUE_F_FIRED  0x02    /* flags: the cue already fired */

typedef struct SndCueSlot {
    unsigned short flags;       /* 0x00 nonzero while the slot is in use */
    unsigned short workId;      /* 0x02 */
    int sndId;                  /* 0x04 */
    short blkNo;                /* 0x08 bank */
    short reqNo;                /* 0x0A row of the bank's sound table */
    short podVol;               /* 0x0C */
    short podPan;               /* 0x0E */
    short podPch;               /* 0x10 */
    short delay;                /* 0x12 updates left before the cue fires */
} SndCueSlot;                   /* 0x14 */

/* One script command: a wait in updates, then the cue slot and handler to run. */
typedef struct SndCueCmd {
    int wait;                   /* 0x00 updates to wait before the command runs */
    unsigned char kind;         /* 0x04 cue slot the command acts on */
    unsigned char sub;          /* 0x05 handler index */
    short reqNo;                /* 0x06 row of the bank's sound table */
    short podVol;               /* 0x08 to 0x0C: the cue's fields of the same names (0x3768D0) */
    short podPan;               /* 0x0A */
    short podPch;               /* 0x0C */
    short delayMax;             /* 0x0E the cue's delay is random, 0 to this */
} SndCueCmd;                    /* 0x10 */

typedef char SndCueSlot_chk_size[sizeof(SndCueSlot) == 0x14 ? 1 : -1];
typedef char SndCueSlot_blkNo_check[((int)&((SndCueSlot *)0)->blkNo == 0x08) ? 1 : -1];
typedef char SndCueSlot_delay_check[((int)&((SndCueSlot *)0)->delay == 0x12) ? 1 : -1];

#endif
