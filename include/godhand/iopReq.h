/* include/godhand/iopReq.h - the SRD read request (cygnus code at 0x330FD0..0x331C78).
 *
 * One 0x38-byte record at D_003D8410: SRD_Create hands it out, SRD_ReqRdDvd
 * or SRD_ReqRdHst fills in a DVD or a host-file read, and CdSrd_finishRead
 * steps it with srd_exec_dvd (DVD) or srd_exec_hst (host).
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_IOPREQ_H
#define GODHAND_IOPREQ_H

#include "godhand/libcdvd.h"

/* IopReq.state */
#define SRD_STAT_IDLE   0
#define SRD_STAT_REQ    1       /* filled in, not started */
#define SRD_STAT_READ   2       /* the read runs */
#define SRD_STAT_DONE   3
#define SRD_STAT_ERR    9

typedef struct IopReq {
    signed char used;           /* 0x00 1 while SRD_Create has handed it out */
    signed char devtype;        /* 0x01 1 DVD, 2 host file */
    signed char state;          /* 0x02 SRD_STAT_* */
    char unk03;
    int break_flg;              /* 0x04 1 asks the server to cancel the read */
    unsigned int d_lsn;         /* 0x08 DVD: first sector */
    unsigned int d_sct;         /* 0x0C DVD: sectors to read */
    void *d_buf;                /* 0x10 DVD: destination */
    sceCdRMode d_mode;          /* 0x14 DVD */
    void *h_buf;                /* 0x18 host: destination */
    unsigned long h_byte;       /* 0x20 host: bytes to read */
    long h_skpos;               /* 0x28 host: first sector */
    int handle;                 /* 0x30 host: file handle */
    int err;                    /* 0x34 */
} IopReq;
typedef char IopReq_size_check[(sizeof(IopReq) == 0x38) ? 1 : -1];

/* SRD counters and flags. The user thread (dvCi/htCi requests, SRD_WaitComplete)
 * and the file-system server (adxt_ExecFsSvr) both step the request: each takes
 * the SVM_TestAndSet lock D_003D844C first, and SRD_WaitForExecServer spins until the
 * other thread clears it, so these words change under the reader.
 * Plain, D_003D8464 gives 120 vs 122 words in srd_exec_dvd and D_003D8468
 * 3 differing words in srd_exec_hst. */
extern volatile int D_003D8464;     /* 1 while func_003315D8 is inside the CD error poll */
extern volatile int D_003D8468;     /* reads started */

/* Poll the CD error status while a DVD read runs; 1 after a hard error. */
int func_003315D8(IopReq *req);

#endif /* GODHAND_IOPREQ_H */
