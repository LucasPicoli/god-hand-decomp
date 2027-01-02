/* include/godhand/sceFs.h - the SDK's file service (sifdev): its descriptors and RPC packets. */
#ifndef GODHAND_SCEFS_H
#define GODHAND_SCEFS_H

#include "godhand/sif.h"

/* sceFsIob.flags bits; the names are ours. */
#define SCEFS_NOWAIT        0x8000      /* the call returns before the IOP is done (0x3B46D8) */
#define SCEFS_NOWRITEBACK   0x20000000  /* no cache write-back of the buffer (0x3B49E0) */

/* One open file or directory; a descriptor is an index into the table (0x3B5390). */
typedef struct sceFsIob {
    int fd;                     /* 0x0 the IOP's descriptor */
    int flags;                  /* 0x4 0 when the entry is free */
    int unk8;
    int unkC;
} sceFsIob;                     /* 0x10 */

/* The directory calls' packet: sceDclose sends these 0x14 bytes (0x3B5480), sceDread
 * 0x20 (0x3B55EC). */
typedef struct sceFsDirPkt {
    int sema;                   /* 0x00 signalled when the call is done */
    void *dst;                  /* 0x04 where the IOP writes the result */
    int size;                   /* 0x08 bytes of result */
    int fd;                     /* 0x0C */
    void *buf;                  /* 0x10 sceDread's entry */
} sceFsDirPkt;

/* sceOpen's packet, 0x418 bytes (0x3B4220). */
typedef struct sceFsOpenPkt {
    int sema;                   /* 0x000 */
    void *dst;                  /* 0x004 */
    int size;                   /* 0x008 */
    int flags;                  /* 0x00C */
    int mode;                   /* 0x010 */
    char name[0x400];           /* 0x014 */
    int unit;                   /* 0x414 the descriptor */
} sceFsOpenPkt;

/* sceClose's packet, 0x14 bytes (0x3B44B0). */
typedef struct sceFsClosePkt {
    int sema;                   /* 0x00 */
    void *dst;                  /* 0x04 */
    int size;                   /* 0x08 */
    int fd;                     /* 0x0C */
    int unit;                   /* 0x10 */
} sceFsClosePkt;

/* The packet of the calls that send only a name (func_003B5120). */
typedef struct sceFsNamePkt {
    int sema;                   /* 0x000 */
    void *dst;                  /* 0x004 */
    int size;                   /* 0x008 */
    char name[0x400];           /* 0x00C */
} sceFsNamePkt;

typedef struct sceFsIoctlData {
    char b[0x400];
} sceFsIoctlData;

/* sceIoctl's packet, 0x420 bytes (0x3B4D98). */
typedef struct sceFsIoctlPkt {
    int sema;                   /* 0x000 */
    void *dst;                  /* 0x004 */
    int size;                   /* 0x008 */
    int fd;                     /* 0x00C */
    int req;                    /* 0x010 */
    sceFsIoctlData data;        /* 0x014 */
    int unk414;
    int unk418;
    int dataSize;               /* 0x41C */
} sceFsIoctlPkt;
typedef char sceFsIoctlPkt_size_check[sizeof(sceFsIoctlPkt) == 0x420 ? 1 : -1];

/* sceLseek's packet, 0x1C bytes (0x3B4628). */
typedef struct sceFsLseekPkt {
    int sema;                   /* 0x00 */
    void *dst;                  /* 0x04 */
    int size;                   /* 0x08 */
    int fd;                     /* 0x0C */
    int offset;                 /* 0x10 */
    int whence;                 /* 0x14 */
    int unit;                   /* 0x18 */
} sceFsLseekPkt;

/* sceLseek64's packet, 0x20 bytes (0x3B56A0). */
typedef struct sceFsLseek64Pkt {
    int sema;                   /* 0x00 */
    void *dst;                  /* 0x04 */
    int size;                   /* 0x08 */
    int fd;                     /* 0x0C */
    long offset;                /* 0x10 */
    int whence;                 /* 0x18 */
    int unit;                   /* 0x1C */
} sceFsLseek64Pkt;

/* sceRead's packet, 0x20 bytes (0x3B4868). */
typedef struct sceFsReadPkt {
    int sema;                   /* 0x00 */
    void *dst;                  /* 0x04 */
    int size;                   /* 0x08 */
    int fd;                     /* 0x0C */
    void *buf;                  /* 0x10 */
    int nbyte;                  /* 0x14 */
    int unk18;
    int unit;                   /* 0x1C */
} sceFsReadPkt;

/* sceWrite's packet, 0x30 bytes (0x3B4AD8). */
typedef struct sceFsWritePkt {
    int sema;                   /* 0x00 */
    void *dst;                  /* 0x04 */
    int size;                   /* 0x08 */
    int fd;                     /* 0x0C */
    void *buf;                  /* 0x10 */
    int nbyte;                  /* 0x14 */
    int head;                   /* 0x18 bytes before the first 16 byte boundary */
    unsigned char data[16];     /* 0x1C those bytes */
    int unit;                   /* 0x2C */
} sceFsWritePkt;

/* The one packet all these calls build. */
typedef union sceFsPkt {
    sceFsOpenPkt open;
    sceFsClosePkt close;
    sceFsNamePkt name;
    sceFsIoctlPkt ioctl;
    sceFsDirPkt dir;
    sceFsLseekPkt lseek;
    sceFsLseek64Pkt lseek64;
    sceFsReadPkt read;
    sceFsWritePkt write;
} sceFsPkt;

extern sceFsPkt D_0077FFC0;
extern sceFsIob D_007814C0[32]; /* the descriptor table */
/* The semaphores of the calls nobody waits for, -1 when free. Volatile, because the reply interrupt
 * frees them (_sceFs_Rcv_Intr, 0x3B3E10); without it that function is 3 instructions short (234 for
 * 237). */
extern volatile int D_003FAE58[32];
/* The names these calls give their semaphores. */
extern char D_00460150[];       /* sceLseek's */
extern char D_00460168[];       /* sceRead's */
extern char D_00460180[];       /* sceWrite's */
extern char D_004602D0[];       /* sceLseek64's */
/* The power-off callback record, the data of SIF command 0x80000013. */
typedef struct PoffCb {
    void (*fn)(void *);
    void *arg;
} PoffCb;

extern PoffCb D_00781740;
extern char D_00781700[];       /* the data of SIF command 0x80000011 */
extern sceSifClientData D_007816C0;     /* the file server's client */
extern void *D_0077FF80[2];     /* the two reply buffers' addresses, sent once bound */
extern char D_00780C40[][0x440];        /* the reply buffers */
extern int D_003FAEE0;          /* 1 when the IOP side answers version 2 */
extern void _sceFs_Rcv_Intr(void *pkt, void *data);
extern void _sceFs_Poff_Intr(int a0, PoffCb *cb);
extern void _sceFsIobSemaMK(void);
extern int sceFsSifCallRpc(void *cd, int fno, int mode, void *send, int ssize, void *recv,
                           int rsize, void *end, void *earg, int nowait);
int sceFsInit(void);
extern int _sceFsWaitS(int cmd);
extern void SignalSema_3B3EF8(void);    /* releases what _sceFsWaitS took (D_003FAEE4) */
int sceOpen(const char *name, int flags, ...);
int sceLseek(int fd, int offset, int whence);
int sceRead(int fd, void *buf, int size);
int sceWrite(int fd, void *buf, int size);
int sceClose(int fd);
int sceFsReset(void);                  /* forget the IOP's file service */
sceFsIob *new_iob(void);
sceFsIob *get_iob(int fd);

#endif
