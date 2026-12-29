/* include/godhand/lsc.h - CRI's LSC object (libadxe): a ring of 16 file ranges that are read one
 * after another through one ADX stream.
 *
 * LSC_EntryFileRange queues an entry at wpos and lsc_StatWait starts the one at rpos. lsc_StatRead
 * follows the read, and lsc_StatEnd removes the entry and moves on.
 *
 * The names of the two records and their members are those of recvx-decomp's lsc.h
 * (github.com/AshfordFamily/recvx-decomp, MIT); retail's own text gives only lsc and fp (0x455040).
 * That game's entry holds a 40-byte copy of the name; this one holds a pointer (0x335768) and a
 * byte sum (0x3357BC), whose name, namesum, is ours. Offsets are exact.
 */
#ifndef GODHAND_LSC_H
#define GODHAND_LSC_H

#include "godhand/criSjIf.h"

#define LSC_SINFO_NUM       16
/* LSC_SINFO.stat */
#define LSC_SI_QUEUED       0           /* set by LSC_EntryFileRange (0x3357D0), and in
                                         * all entries by LSC_Create (0x3354BC) */
#define LSC_SI_STARTED      1           /* set by lsc_StatWait (0x33602C) */
#define LSC_SI_READ         2           /* set by lsc_StatRead once the stream is done (0x3360F0);
                                         * lsc_ExecHndl then calls lsc_StatEnd (0x336294) */
/* LSC_OBJ.stat */
#define LSC_ST_STOP         0           /* set by LSC_Create (0x335440) and LSC_Stop (0x3359C4) */
#define LSC_ST_IDLE         1           /* started with nothing queued (0x33593C), or the ring
                                         * ran empty (0x3361C0) */
#define LSC_ST_BUSY         2           /* started with entries queued (0x33593C, 0x335818);
                                         * lsc_ExecHndl works in no other state (0x336244) */
#define LSC_ST_ERROR        3           /* the stream reported status 4 (0x3360CC) */

typedef struct LSC_SINFO {
    int sid;                            /* 0x00 the previous entry's plus 1 (0x335780) */
    char *fname;                        /* 0x04 */
    int namesum;                        /* 0x08 sum of the bytes of fname when queued (0x3357BC);
                                         * lsc_StatWait checks it (0x335FA0) */
    void *dir;                          /* 0x0C directory pointer, or 0. func_00347AF8 passes on the
                                         * AdxfPtInfo.dir of a partition (0x32478C, 0x347B78) */
    int ofst;                           /* 0x10 first sector */
    int fsct;                           /* 0x14 number of sectors */
    int stat;                           /* 0x18 LSC_SI_* */
    int rdsct;                          /* 0x1C sectors read so far (0x3360E4, 0x3360F4) */
} LSC_SINFO;                            /* 0x20 */

typedef struct LSC_OBJ {
    signed char used;                   /* 0x00 1 once LSC_Create is done with it (0x3354D8) */
    signed char stat;                   /* 0x01 LSC_ST_* */
    signed char rdflg;                  /* 0x02 1 from the start of a read (0x336028); cleared while
                                         * lsc_StatWait sets the read up (0x335FFC) and by LSC_Stop
                                         * (0x3359E0) */
    signed char lpflg;                  /* 0x03 1: lsc_StatEnd queues a finished entry again
                                         * (0x336154, 0x3361E8) */
    signed char pause;                  /* 0x04 1: lsc_ExecHndl does nothing (0x336238) */
    signed char rsv1;                   /* 0x05 */
    short rsv2;                         /* 0x06 */
    SjObj *sj;                          /* 0x08 the stream joint it was created with (0x33545C) */
    SjChunk ck;                         /* 0x0C */
    int bufmin;                         /* 0x14 */
    int bsize;                          /* 0x18 */
    int wpos;                           /* 0x1C entry the next request goes in (0x335714) */
    int rpos;                           /* 0x20 entry being read (0x335F38) */
    int nstm;                           /* 0x24 entries in the ring */
    void *fp;                           /* 0x28 the ADX stream (0x335F54) */
    int fsct;                           /* 0x2C fsct of the entry being read (0x335FF4) */
    int reqsct;                         /* 0x30 */
    int errcnt;                         /* 0x34 cleared by LSC_Stop (0x3359F0) */
    LSC_SINFO sinfo[LSC_SINFO_NUM];     /* 0x38 */
} LSC_OBJ;                              /* 0x238 */

typedef char LSC_SINFO_size_check[sizeof(LSC_SINFO) == 0x20 ? 1 : -1];
typedef char LSC_SINFO_dir_check[(int)&((LSC_SINFO *)0)->dir == 0xC ? 1 : -1];
typedef char LSC_OBJ_wpos_check[(int)&((LSC_OBJ *)0)->wpos == 0x1C ? 1 : -1];
typedef char LSC_OBJ_fsct_check[(int)&((LSC_OBJ *)0)->fsct == 0x2C ? 1 : -1];
typedef char LSC_OBJ_sinfo_check[(int)&((LSC_OBJ *)0)->sinfo == 0x38 ? 1 : -1];
typedef char LSC_OBJ_size_check[sizeof(LSC_OBJ) == 0x238 ? 1 : -1];

extern char D_00454C18[];              /* the error text for a null object */
extern char D_00454C48[];              /* the error text for a null fname, which it prints */

extern int LSC_EntryFileRange(LSC_OBJ *lsc, char *fname, void *dir, int ofst, int fsct);
extern int func_00335638(LSC_OBJ *lsc, char *fname, void *dir, int ofst, int fsct);
/* LSC_EntryFileRange for the whole file: no directory, sectors 0 to 0xFFFFF. */
extern int Tramp_003356B0_00335610(LSC_OBJ *lsc, char *fname);
/* The stat of lsc, inside the lock pair. */
extern int func_00335AA0(LSC_OBJ *lsc);
extern void LSC_CallErrFunc(const char *fmt, ...);
extern void lsc_StatEnd(LSC_OBJ *lsc);
extern void lsc_StatWait(LSC_OBJ *lsc);

#endif
