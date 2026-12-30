/* include/godhand/criAix.h - CRI AIX demultiplexer (cygnus code at 0x32F580..).
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_CRIAIX_H
#define GODHAND_CRIAIX_H

#include "godhand/criSj.h"
#include "godhand/adxPly.h"

/* The big-endian fields of an AIX stream. */
#define RD_U16_BE(p) (((unsigned int)(p)[0] << 8) | (unsigned int)(p)[1])
/* (unsigned int): a first byte of 0x80 or more shifted by 24 does not fit an int */
#define RD_U32_BE(p) (((unsigned int)(p)[0] << 24) | ((p)[1] << 16) | ((p)[2] << 8) | (p)[3])

/* The header of one packet, as func_0032FC38 uses it. */
typedef struct AixHdr {
    int id;                     /* 0x00 'AIXP' data or 'AIXE' end of phrase (0x41495845) */
    int size;                   /* 0x04 the packet's bytes after this field */
    unsigned char trno;         /* 0x08 output track */
    unsigned char unk09;        /* 0x09 */
    short len;                  /* 0x0A data bytes */
    int unk0C;                  /* 0x0C func_0032FC38 returns it */
} AixHdr;

/* One output track of an AIX file. */
typedef struct AixTrack {
    unsigned char f00;          /* 0x00 */
    char pad01[3];
    int f04;                    /* 0x04 */
    char pad08[8];
} AixTrack;

/* One phrase entry of an AIX file. */
typedef struct AixPhrase {
    int f00;
    int f04;
    int f08;
    int f0C;
} AixPhrase;

/* One loop entry of an AIX file. */
typedef struct AixLoop {
    short f00;
    short f02;
    short f04;
    short f06;
} AixLoop;

/* The parsed 'AIXF' header (aixsjd_parse_file_header; aixsjd_create_dummy_header clears all 0x18B8
 * bytes). */
typedef struct AixInfo {
    unsigned char f00;          /* 0x0000 */
    unsigned char f01;          /* 0x0001 */
    char pad02[2];
    int f04;                    /* 0x0004 */
    float f08;                  /* 0x0008 */
    signed char nOut;           /* 0x000C output tracks */
    char pad0D[3];
    AixTrack tracks[32];        /* 0x0010 */
    int nPhrases;               /* 0x0210 */
    AixPhrase phrases[360];     /* 0x0214 */
    int nLoop;                  /* 0x1894 */
    AixLoop loops[4];           /* 0x1898 */
} AixInfo;
typedef char AixInfo_size_check[(sizeof(AixInfo) == 0x18B8) ? 1 : -1];

/* Clear info, then set one output track, one phrase and one loop (0032f938.c). */
void aixsjd_create_dummy_header(AixInfo *info);

typedef struct AixDmx {
    char unk00;
    char stat;                  /* 0x01 */
    char nOutMax;               /* 0x02 */
    char unk03;
    char more;                  /* 0x04 */
    char unk05[0x08 - 0x05];
    int total;                  /* 0x08 */
    int unk0C;                  /* 0x0C */
    int unk10;                  /* 0x10 */
    char unk14[0x1C - 0x14];
    SjObj *sj;                  /* 0x1C */
    SjObj *out[4];              /* 0x20 */
    char unk30[0xA0 - 0x30];
    AixInfo info;               /* 0xA0 */
    int noHdr;                  /* 0x1958 */
    void (*hdrCb)(void *arg, AixInfo *info);    /* 0x195C */
    void *hdrCbArg;             /* 0x1960 */
} AixDmx;

/* AixpHn.stat */
#define AIXP_STAT_PREP      1
#define AIXP_STAT_PLAYING   2
#define AIXP_STAT_PLAYEND   3
#define AIXP_STAT_ERROR     4

/* The AIX player handle (AIXP). */
typedef struct AixpHn {
    signed char used;                   /* 0x00 0 when the handle is free */
    signed char stat;                   /* 0x01 AIXP_STAT_* */
    signed char maxnch;                 /* 0x02 channels of each track's handle (0x32D504) */
    signed char ntrk;                   /* 0x03 */
    AixDmx *dmx;                        /* 0x04 demultiplexer */
    ADXStm *stm;                        /* 0x08 file stream */
    AdxPly *adxt[32];                   /* 0x0C one per track, as many as AixInfo.tracks */
    SjObj *sjDefault;                   /* 0x8C the handle's own joint, destroyed with it
                                         * (0x32D7E8); sj is set to it to play from a file */
    SjObj *sj;                          /* 0x90 the input joint, reset by aixp_start_stm
                                         * (0x32E644) */
    SjObj *trkSj[32];                   /* 0x94 one per track; the length is inferred from adxt's */
    int unk114;                         /* 0x114 */
    int unk118;                         /* 0x118 second size for func_00328C80 (lw 0x32DDA8) */
    char unk11C[0x1A8 - 0x11C];
    int pause;                          /* 0x1A8 set by aixp_Pause */
    int unk1AC;                         /* 0x1AC set once the next phrase is prepared */
    signed char unk1B0;                 /* 0x1B0 */
    signed char unk1B1;                 /* 0x1B1 */
    signed char unk1B2;                 /* 0x1B2 */
    char unk1B3[0x1BC - 0x1B3];
    int unk1BC;                         /* 0x1BC phrase number taken from unk1C0 */
    int unk1C0;                         /* 0x1C0 phrase number to prepare */
    int loopStart;                      /* 0x1C4 */
    int loopEnd;                        /* 0x1C8 */
    char *fnameBuf;                     /* 0x1CC buffer a file name is copied into (0x32D950) */
    char *fname;                        /* 0x1D0 */
    void *dir;                          /* 0x1D4 as ADXStm.dir */
    int fileOfst;                       /* 0x1D8 first sector of the range */
    int fileNsct;                       /* 0x1DC its size in sectors */
    unsigned int source;                /* 0x1E0 0: a named file (0x32D984), 1: a file of an AFS
                                         * partition (0x32DB24), 2: a joint, destroyed on stop
                                         * (0x32DC18) */
    float unk1E4;                       /* 0x1E4 reload time; 0.0 means half of unk118 */
    int baseLevel;                      /* 0x1E8 added to every track level */
    int trackLevel[32];                 /* 0x1EC one per track */
    int mode;                           /* 0x26C 1: the tracks are made by adxt_Create3D
                                         * (0x32EE00) */
    int (*nextFn)(void *obj, int phno, int last);   /* 0x270 picks the next phrase */
    void *nextObj;                      /* 0x274 */
} AixpHn;                               /* 0x278, as AIXP_Destroy clears it (0032d720.c) */

typedef char AixpHn_size_check[(sizeof(AixpHn) == 0x278) ? 1 : -1];

/* The player's server step, and the step that passes the stream its sizes. */
extern void func_0032E770(AixpHn *hn);
extern void aixp_set_reload_time_sub(AixpHn *hn);

/* Player calls. */
extern void aixp_pause_track(AixpHn *hn, int sw);
extern void aixp_start_stm(AixpHn *hn);
extern void aixp_start_track(AixpHn *hn);
extern void aixp_set_track_lnk_sw(AixpHn *hn, int sw);
extern int aixp_is_track_playing(AixpHn *hn);
extern int aixp_is_track_playend(AixpHn *hn);
extern int AIXP_GetByteRate(AixpHn *hn);
/* Volume of track trno's handle. */
extern void aixp_set_hardware_vol(AixpHn *hn, int trno, int vol);
/* Demultiplexer calls; each reads or writes one field of an AixDmx. */
extern int func_0032F468(void *dmx);        /* stat */
extern int func_0032F4C8(void *dmx);        /* the byte at 0xAC */
extern int func_0032F4F0(void *dmx);        /* the word at 0x2B0 */
extern int func_0032F570(void *dmx);        /* the word at 0x1958 */
extern void func_0032F4B8(void *dmx, int sw);
extern void func_0032F4C0(void *dmx, int sw);
extern void func_0032F4A8(AixDmx *dmx);                 /* stat = 0 */
extern void func_0032F4B0(AixDmx *dmx, SjObj *sj);      /* the input joint */
extern void func_0032F428(AixDmx *dmx);                 /* clears it */
extern void AIXSJD_GetPhMediaInf(AixDmx *dmx, int phno, int *ofs, int *len);
extern void AIXSJD_Start(AixDmx *dmx);

extern int aixsjd_parse_file_header(unsigned char *ptr, int len, AixInfo *info);
/* The message "E2003043001 : Packet header parsing failed." */
extern char D_00453048[];
/* Reads the 0x10 byte packet header at ptr into hdr. Returns 0x10, or 0 when len is short. */
extern int aixsjd_parse_packet_header(unsigned char *ptr, unsigned int len, AixHdr *hdr);
extern void SJ_SplitChunk(SjChunk *ck, int len, SjChunk *head, SjChunk *tail);
/* Demultiplexes packets; func_003301B0 calls it again when it returns -1. */
extern int func_0032FC38(AixDmx *dmx);
/* One server step of a decoder. */
extern void func_003301B0(AixDmx *d);

/* The highest track number the calls accept. It is one more than the arrays above hold. */
#define AIXP_TRNO_MAX       0x20

#define AIXP_NUM            4
extern AixpHn D_003D1488[AIXP_NUM];

extern void AIXP_Destroy(AixpHn *hn);
extern void AIXP_Stop(AixpHn *hn);
extern void AIXP_ExecHndl(AixpHn *hn);
extern int func_0032DC90(AixpHn *hn);       /* AIXP_GetStat: stat, or -1 for a null handle */
extern void aixp_Pause(AixpHn *hn, int sw);
/* The ADXT handle of track trno; 0 past AIXP_TRNO_MAX. */
extern AdxPly *AIXP_GetAdxt(AixpHn *hn, int trno);
extern void aixp_stop_track(AixpHn *hn);
extern void aixp_destroy_track(AixpHn *hn);
/* Sets the level of track trno, with and without the lock pair; its handle gets baseLevel more. */
extern void AIXP_SetTrackVol(AixpHn *hn, int trno, int level);
extern void aixp_SetTrackVol(AixpHn *hn, int trno, int level);

/* The player's error report and its lock pair. */
extern void Obj33F8_Tramp_0033F130_FCB0(const char *msg);
extern void Obj33F8_Tramp_0033B658_FC70(void);
extern void Obj33F8_Tramp_0033B670_FC88(void);

#endif /* GODHAND_CRIAIX_H */
