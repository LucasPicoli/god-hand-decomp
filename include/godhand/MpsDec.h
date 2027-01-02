/* include/godhand/MpsDec.h - the MPEG program stream header decoder of CRI
 * libmps (MPS).
 *
 * mpsdec_DecOneHd looks at the start code under the read pointer and hands
 * the header to its parser: mpsdec_DecPackHd (pack header), mpsdec_DecSysHd
 * (system header) or mpsdec_DecPketHd (packet header). Each parser writes its
 * own block of the decoder record.
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_MPSDEC_H
#define GODHAND_MPSDEC_H

#include "godhand/criSjIf.h"

/* MPS_CheckDelim results: the start code at the pointer. */
#define MPS_DELIM_PACK    0x10000   /* 00 00 01 BA */
#define MPS_DELIM_SYSHDR  0x20000   /* 00 00 01 BB */
#define MPS_DELIM_PES     0x40000   /* 00 00 01 BC..FF */
#define MPS_DELIM_END     0x80000   /* 00 00 01 B9 */

/* pack_header (mpsdec_DecPackHd). */
typedef struct MpsPackHd {
    long scr;                           /* 0x00 system_clock_reference */
    int isMpeg1;                        /* 0x08 1 when the two bits after the start code are 00 */
    int muxRate;                        /* 0x0C program_mux_rate */
} MpsPackHd;

/* system_header (mpsdec_DecSysHd). */
typedef struct MpsSysHd {
    int headerLen;                      /* 0x00 header_length */
    int rateBound;                      /* 0x04 */
    int audioBound;                     /* 0x08 */
    int videoBound;                     /* 0x0C */
    int fixedFlag;                      /* 0x10 */
    int cspsFlag;                       /* 0x14 */
    int sysAudioLock;                   /* 0x18 */
    int sysVideoLock;                   /* 0x1C */
} MpsSysHd;

/* One P-STD buffer entry of a system header, as the callback gets it. */
typedef struct MpsSysBufEnt {
    unsigned char streamId;
    unsigned char scale;
    unsigned short size;
} MpsSysBufEnt;

/* What mpsdec_DecSysHd hands its callback. */
typedef struct MpsSysHdCbInfo {
    int rateBound;
    unsigned char audioBound;
    unsigned char fixedFlag;
    unsigned char cspsFlag;
    unsigned char sysAudioLock;
    unsigned char sysVideoLock;
    unsigned char videoBound;
    unsigned char packetRateRestriction;
    unsigned char reserved;
    int numEnt;
    MpsSysBufEnt ent[48];
} MpsSysHdCbInfo;

/* PES packet header (mpsdec_DecPketHd). */
typedef struct MpsPktHd {
    long pts;                           /* 0x00 -1 when absent */
    long dts;                           /* 0x08 -1 when absent */
    int streamId;                       /* 0x10 */
    int streamType;                     /* 0x14 0 audio, 1 video, 2 private, 3 padding, 4 other */
    int streamSub;                      /* 0x18 stream number within the type */
    int pktLen;                         /* 0x1C PES_packet_length */
    int stdBufSize;                     /* 0x20 P-STD buffer size in bytes */
    int payloadLen;                     /* 0x24 */
} MpsPktHd;

typedef struct MpsDec {
    char unk00[0x10];
    int pktLenBytes;                    /* 0x10 size of the packet length field, 2 or 4 */
    char unk14[0x18 - 0x14];
    MpsPackHd pack;                     /* 0x18 */
    MpsSysHd sysHd;                     /* 0x28 */
    char unk48[0xA8 - 0x48];
    MpsPktHd pkt;                       /* 0xA8 */
    char unkD0[0xD4 - 0xD0];
    /* 0xD4 what MPS_DecHd calls */
    int (*decHd)(struct MpsDec *d, unsigned char *p, int len, int *hdrLen, int *kind);
    char unkD8[0xE4 - 0xD8];
    void (*sysHdCb)(void *obj, MpsSysHdCbInfo *info);   /* 0xE4 */
    void *sysHdCbObj;                   /* 0xE8 */
    /* 0xEC the two values of MPS_SetPsMapFn; ints, as the handle's conditions they come from */
    int psMapFn;
    int psMapObj;                       /* 0xF0 */
    void (*pktCb)(void *obj, int streamId, long long pts);  /* 0xF4 */
    void *pktCbObj;                     /* 0xF8 */
} MpsDec;

/* One MPS handle: f0 is 1 while the slot is free. */
typedef struct {
    Sint32 f0;
    Sint8  pad4[252];
} MPS;

/* The library work with its handles. */
typedef struct {
    Sint32 pad0[3];
    Sint32 num;
    MPS    hn[1];
} MPSLIB;

extern int MPS_CheckDelim(const unsigned char *p);
/* Store the program stream map function and its object (00323a00.c). */
extern void MPS_SetPsMapFn(MpsDec *d, int fn, int obj);
/* Set the function called for each packet header, or 0 for none (00325240.c). */
extern void MPS_SetPesFn(MpsDec *d, void (*fn)(void *obj, int streamId, long long pts), void *obj);
/* Decode the headers at p. *hdrLen: their bytes. *kind: the MPS_DELIM_* found; 0 or an error
 * (0032d3a8.c). */
extern int MPS_DecHd(MpsDec *d, unsigned char *p, int len, int *hdrLen, int *kind);
extern int mpsdec_DecOneHd(MpsDec *d, unsigned char *p, int unused, int *len, int *kind);
extern void mpsdec_DecPackHd(MpsDec *obj, unsigned char *buf, int *outLen);
extern void mpsdec_DecSysHd(MpsDec *obj, unsigned char *buf, int *outLen);
extern void mpsdec_DecPketHd(MpsDec *obj, unsigned char *buf, int *outHdrLen, int lenBytes);

#endif /* GODHAND_MPSDEC_H */
