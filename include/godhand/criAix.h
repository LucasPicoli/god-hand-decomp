/* include/godhand/criAix.h - CRI AIX demultiplexer (cygnus code at 0x32F580..).
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_CRIAIX_H
#define GODHAND_CRIAIX_H

#include "godhand/criSj.h"

typedef struct AixHdr {
    int f0;                     /* 0x00 */
    int f4;                     /* 0x04 */
    unsigned char f8;           /* 0x08 */
    unsigned char f9;           /* 0x09 */
    short fA;                   /* 0x0A */
    int fC;                     /* 0x0C */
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

typedef struct AixDmx {
    char unk00;
    char stat;                  /* 0x01 */
    char nOutMax;               /* 0x02 */
    char unk03;
    char more;                  /* 0x04 */
    char unk05[0x08 - 0x05];
    int total;                  /* 0x08 */
    char unk0C[0x1C - 0x0C];
    SjObj *sj;                  /* 0x1C */
    SjObj *out[4];              /* 0x20 */
    char unk30[0xA0 - 0x30];
    AixInfo info;               /* 0xA0 */
    int noHdr;                  /* 0x1958 */
    void (*hdrCb)(void *arg, AixInfo *info);    /* 0x195C */
    void *hdrCbArg;             /* 0x1960 */
} AixDmx;

extern int aixsjd_parse_file_header(unsigned char *ptr, int len, AixInfo *info);
extern void SJ_SplitChunk(SjChunk *ck, int len, SjChunk *head, SjChunk *tail);
/* Demultiplexes packets; func_003301B0 calls it again when it returns -1. */
extern int func_0032FC38(AixDmx *dmx);
/* One server step of a decoder. */
extern void func_003301B0(AixDmx *d);

#endif /* GODHAND_CRIAIX_H */
