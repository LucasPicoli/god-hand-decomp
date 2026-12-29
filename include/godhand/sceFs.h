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

/* The one packet all these calls build. */
typedef union sceFsPkt {
    sceFsOpenPkt open;
    sceFsClosePkt close;
    sceFsNamePkt name;
    sceFsIoctlPkt ioctl;
    sceFsDirPkt dir;
} sceFsPkt;

extern sceFsPkt D_0077FFC0;
extern sceFsIob D_007814C0[32]; /* the descriptor table */
extern int _sceFsWaitS(int cmd);
int sceOpen(const char *name, int flags, ...);
int sceLseek(int fd, int offset, int whence);
int sceRead(int fd, void *buf, int size);
int sceClose(int fd);
sceFsIob *new_iob(void);
sceFsIob *get_iob(int fd);

#endif
