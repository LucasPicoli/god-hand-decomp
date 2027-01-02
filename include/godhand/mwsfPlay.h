/* include/godhand/mwsfPlay.h - the playback record MWSF builds at start (cygnus code at 0x344948).
 *
 * func_00344948 turns the picture info SFD_GetIdFrm gives (SfdFrmInf, sftim.h) into the
 * playback record the server keeps (MwsfPlayRec): it converts the format
 * codes, scales the frame times by the stream rate, and copies the request's
 * trailing block of 64-bit words unchanged.
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_MWSFPLAY_H
#define GODHAND_MWSFPLAY_H

/* What the request carries through unchanged (a struct copy, so ld/sd runs), filled by
 * sfmpv_SetFrmInf from the frame and its picture attributes. */
typedef struct MwsfTail {
    int unk00;                  /* 0x00 1 or 2 (0x354FA0, 0x354FA8) */
    char unk04[4];
    long decTime;               /* 0x08 (0x354FB4) */
    unsigned int picStruct;     /* 0x10 0 none, 1-2 field, 3 frame (0x344CB8) */
    char unk14[0x24 - 0x14];
    signed char progressive;    /* 0x24 (0x344CE4) */
    char unk25[0x38 - 0x25];
} MwsfTail;

typedef struct MwsfPlayRec {
    int w00;                            /* 0x00 */
    int unk04;                          /* 0x04 func_003447A8 puts the frame id here */
    int fmtC;                           /* 0x08 */
    int a0C;                            /* 0x0C */
    int a10;                            /* 0x10 */
    int a14;                            /* 0x14 */
    int a18;                            /* 0x18 */
    int fmtB;                           /* 0x1C */
    int rate;                           /* 0x20 the stream rate */
    int scaledB;                        /* 0x24 */
    int timeA;                          /* 0x28 */
    int unitA;                          /* 0x2C */
    int stm;                            /* 0x30 the stream it belongs to */
    int scaledA;                        /* 0x34 */
    int timeB;                          /* 0x38 */
    int w3C;                            /* 0x3C */
    int w40;                            /* 0x40 */
    char unk44[8];
    int dataLen;                        /* 0x4C */
    MwsfTail tail;                      /* 0x50 */
    int payload;                        /* 0x88 */
    int payloadLen;                     /* 0x8C */
} MwsfPlayRec;
typedef char MwsfPlayRec_size_check[sizeof(MwsfPlayRec) == 0x90 ? 1 : -1];

#endif
