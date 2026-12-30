/* include/godhand/libcdvd.h - records and end functions of the CD library's RPCs. */
#ifndef GODHAND_LIBCDVD_H
#define GODHAND_LIBCDVD_H

/* How to read: sceCdRead's last argument. */
typedef struct sceCdRMode {
    unsigned char trycount;     /* 0x0 */
    unsigned char spindlctrl;   /* 0x1 */
    unsigned char datapattern;  /* 0x2 sector size: 0 is 2048 bytes, 1 is 2328, 2 is 2340 */
    unsigned char pad;          /* 0x3 */
} sceCdRMode;

/* A file on the disc, as sceCdSearchFile finds it. */
typedef struct sceCdlFILE {
    unsigned int lsn;           /* 0x00 first sector */
    unsigned int size;          /* 0x04 bytes */
    char name[16];              /* 0x08 */
    unsigned char date[8];      /* 0x18 */
    unsigned int flag;          /* 0x20 */
} sceCdlFILE;
typedef char sceCdlFILE_size_check[sizeof(sceCdlFILE) == 0x24 ? 1 : -1];

/* What the EE sends for a read. */
typedef struct CdReadCmd {
    unsigned int lbn;           /* 0x00 */
    unsigned int sectors;       /* 0x04 */
    void *buf;                  /* 0x08 */
    sceCdRMode mode;            /* 0x0C */
    struct CdReadData *data;    /* 0x10 where the IOP puts the ends of the buffer */
    int *pos;                   /* 0x14 */
} CdReadCmd;
typedef char CdReadCmd_size_check[sizeof(CdReadCmd) == 0x18 ? 1 : -1];

/* What the IOP leaves for the read's end function: two runs of bytes, their sizes and where in the
 * caller's buffer they go. */
typedef struct CdReadData {
    int size1;                  /* 0x00 */
    int size2;                  /* 0x04 */
    char *dst1;                 /* 0x08 */
    char *dst2;                 /* 0x0C */
    char data1[64];             /* 0x10 */
    char data2[64];             /* 0x50 */
} CdReadData;
typedef char CdReadData_size_check[sizeof(CdReadData) == 0x90 ? 1 : -1];

extern int D_003F8650;          /* the debug level: above 0 the library prints its calls */
extern CdReadCmd D_003F8740;    /* _sceCd_ncmdsdata */
extern CdReadData D_003F9740;   /* _sceCd_rd_intr_data */

/* Set the CD library up (mode 0), and tell it which kind of disc to expect (media). */
int sceCdInit(int mode);
int sceCdMmode(int media);
/* Start reading sectors sectors from lbn into buf; returns 0 when it can't. */
int sceCdRead(unsigned int lbn, unsigned int sectors, void *buf, sceCdRMode *mode);
/* Look name up on the disc (on the given layer of a dual-layer one) and fill fp; 0 when it can't.
 */
int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer);
int func_00398B90(sceCdlFILE *fp, const char *name);    /* sceCdSearchFile: layer 0 */
/* The end function sceCdRead gives its RPC: data is the CdReadData the IOP filled. */
void _sceCd_cd_read_intr(void *data);
/* arg points at the RPC function number, which is recorded. For 0xB it only clears the busy words;
 * otherwise it signals the command semaphore, wakes the callback thread when D_003F8654 and
 * D_0077C3C0 are nonzero (else clears D_003F8674) and clears D_003F86A0. */
void _sceCd_cd_callback(volatile int *arg);

#endif /* GODHAND_LIBCDVD_H */
