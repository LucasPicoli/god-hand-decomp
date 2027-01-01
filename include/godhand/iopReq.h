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

extern IopReq D_003D8410;           /* the only one */

/* SRD counters and flags. The user thread (dvCi/htCi requests, SRD_WaitComplete)
 * and the file-system server (adxt_ExecFsSvr) both step the request: each takes
 * the SVM_TestAndSet lock D_003D844C first, and SRD_WaitForExecServer spins until the
 * other thread clears it, so these words change under the reader.
 * Plain, D_003D8464 gives 120 vs 122 words in srd_exec_dvd and D_003D8468
 * 3 differing words in srd_exec_hst. */
extern volatile int D_003D8464;     /* 1 while func_003315D8 is inside the CD error poll */
extern volatile int D_003D8468;     /* reads started */
/* Flags func_003315D8 reads, and what its last error poll returned. Volatile because retail uses
 * each through its own full address (lui, addiu, then offset 0: 0x3315DC, 0x331620, 0x33168C),
 * which gcc gives only a volatile access here: D_003D8480 and D_003D8484, plain words of the same
 * library, are read with one %lo load (func_00331DB8, func_00331D40). As a plain int, an array, a
 * struct member, or through a pointer or an inline function it is 65 to 70 for 71 instructions.
 * No instruction shows another writer: only func_003315D8 uses them (the first two are 0 and 1 in
 * the ELF). 3s-decomp's cri_srd.c has those two as srd_geterror_locked and srd_geterror_call,
 * volatile, with the same values. */
extern volatile int D_003D8458;
extern volatile int D_003D845C;
extern volatile int D_003D8494;
extern int D_003D8474;              /* requests given back (SRD_Destroy) */

/* The CD drive's error code, -1 when it can't be asked. */
int sceCdGetError(void);

/* Keeps code in D_003D847C and moves the code that was there to D_003D8478. */
void SRD_SetHistory(int code);
/* Lock and unlock the host file calls when D_003D8484 is 1. */
void func_00331D40(void);
void func_00331D78(void);
/* The host file calls: open, close, and seek (D_003D8480 == 1 keeps all 64 bits). */
int SRD_SceOpen(char *path, int mode);
int SRD_SceClose(int fd);
long func_00331DB8(int fd, long pos, int whence);

/* Takes the request if it is free; 0 when it is in use. */
IopReq *SRD_Create(void);
/* Fill in a DVD read (from sector lsn) or a host file read (from sector h_skpos); 1 when taken, 0
 * when a read is still pending. */
int SRD_ReqRdDvd(IopReq *srd, unsigned int lsn, unsigned int nsct, void *buf, sceCdRMode *mode);
int SRD_ReqRdHst(IopReq *srd, int h_fd, int h_skpos, unsigned long h_byte, void *h_buf);
/* Step a DVD or a host file request. */
void srd_exec_dvd(IopReq *srd);
void srd_exec_hst(IopReq *srd);
/* Wait until no thread steps the request; wait until the read is over. */
void SRD_WaitForExecServer(void);
void SRD_WaitComplete(IopReq *srd);

/* A short busy wait, between two polls of a request (003312b8.c). */
void func_003312B8(void);

/* Asks the server to cancel the request. */
void SRD_Break(IopReq *srd);

/* Gives the sector-read object back. */
void SRD_Destroy(IopReq *srd);

/* Poll the CD error status while a DVD read runs; 1 after a hard error. */
int func_003315D8(IopReq *req);

#endif /* GODHAND_IOPREQ_H */
