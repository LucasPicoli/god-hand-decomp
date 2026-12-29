/* include/godhand/sceFs.h - the SDK's file service (sifdev): its descriptors and RPC packets. */
#ifndef GODHAND_SCEFS_H
#define GODHAND_SCEFS_H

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

extern sceFsIob D_007814C0[32]; /* the descriptor table */
extern int _sceFsWaitS(int cmd);
int sceOpen(const char *name, int flags, ...);
int sceLseek(int fd, int offset, int whence);
int sceRead(int fd, void *buf, int size);
int sceClose(int fd);
sceFsIob *new_iob(void);
sceFsIob *get_iob(int fd);

#endif
