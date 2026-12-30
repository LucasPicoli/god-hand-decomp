/* include/godhand/SndReq.h - the queue of sound-channel requests at D_0076E590.
 *
 * Eight 0x70-byte records. A record is free while used is 0. The flags byte
 * says whether the record is a channel command (applied with rexeCmdExec)
 * or a channel start request (applied with rexeCtlOpen). Field names are
 * ours; offsets are exact.
 */
#ifndef GODHAND_SNDREQ_H
#define GODHAND_SNDREQ_H

#define SNDREQ_NUM          8       /* records in the queue */
#define SNDREQ_F_COMMAND    0x10    /* flags: a channel command, not a start */

/* What starts a channel: rexeCtlOpen copies it into a SndCh. */
typedef struct SndStartReq {
    unsigned short unk00;       /* 0x00 */
    unsigned short unk02;       /* 0x02 */
    unsigned short unk04;       /* 0x04 */
    unsigned char prio;         /* 0x06 */
    unsigned char chNo;         /* 0x07 the first voice's channel number (SndMsg_buildVoiceNode) */
    char unk08[4];
    unsigned short unk0C;       /* 0x0C */
    unsigned short flags;       /* 0x0E bit 15: SdeStrOpen refuses it */
    unsigned short vol[4][4];   /* 0x10 per voice pair */
    int unk30;                  /* 0x30 */
    unsigned short steVol;      /* 0x34 */
    unsigned short srdVol;      /* 0x36 */
    unsigned short tblC[2];     /* 0x38 */
    char unk3C[4];
    unsigned int voiceNum;      /* 0x40 */
    int unk44[5];               /* 0x44 */
    char unk58[8];
} SndStartReq;                  /* 0x60 */

/* What changes a running channel: one entry per voice pair, taken when its mask bit is set. */
typedef struct SndCmdCh {
    short unk0;
    short prm;                  /* 0x2 */
    short unk4;
    short val;                  /* 0x6 */
} SndCmdCh;
typedef struct SndChCmd {
    char unk00[0x10];
    SndCmdCh ch[4];             /* 0x10 */
    int mask;                   /* 0x30 */
} SndChCmd;

typedef struct SndReq {
    unsigned short used;        /* 0x00 nonzero while queued */
    char unk02[2];
    int handle;                 /* 0x04 */
    unsigned char flags;        /* 0x08 SNDREQ_F_*; a start request's prio */
    unsigned char state;        /* 0x09 */
    short cmd;                  /* 0x0A the command (rexeCmdExec), -1 in a start request */
    short workId;               /* 0x0C the channel it is for (SdeStrExeSearchByWorkId) */
    char unk0E[2];
    union {
        SndStartReq start;
        SndChCmd cmd;
    } u;                        /* 0x10 */
} SndReq;                       /* 0x70 */

typedef char SndReq_chk_size[sizeof(SndReq) == 0x70 ? 1 : -1];

extern SndReq D_0076E590[SNDREQ_NUM];

/* A free record of the queue, 0 when there is none (00376978.c). */
SndReq *SdeStrExeOpen(void);

#endif
