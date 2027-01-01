/* include/godhand/criFs.h - CRI host file system: root and device paths, the path built for a file
 * name, and the file list (cygnus code at 0x333C00 and 0x334CA0..0x335334). */
#ifndef GODHAND_CRIFS_H
#define GODHAND_CRIFS_H

#include "godhand/libcdvd.h"

extern char D_003DA250[];         /* the path htCiIsExistFile, htCiGetFileSize64 and htCiOpen
                                   * build with htci_conv_fname */
extern char D_003DA398[];         /* root directory path */
extern char D_003DA4A0[];         /* device prefix */
extern const char D_00454A00[];   /* "/" */
extern const char D_00454BB0[];   /* "host:" */

/* The function table a CVFS device hands to cvFsAddDev. Retail's three are at 0x3D90E8 (dvCi),
 * 0x3D9F78 (htCi) and 0x3DED08 (mfCi). */
typedef void (*CvFsErrFn)(void *obj, const char *msg, int arg);
typedef struct CvFsDevIf {
    void (*execServer)(void);                      /* 0x00 */
    void (*setErrFn)(CvFsErrFn fn, int obj);       /* 0x04 */
    int (*getFileSize)(char *fname);               /* 0x08 */
    int unk0C;
    int (*open)(char *fname, int mode, int arg);   /* 0x10 */
} CvFsDevIf;

/* Passes msg to the error callback set with func_00330E70. */
extern void cvFsError(const char *msg);
extern void cvFsCallUsrErrFn(void *obj, const char *msg, int arg);
/* The table openfn returns. It is listed under name, in capitals, unless name is already listed;
 * 0 when the list is full. */
extern CvFsDevIf *addDevice(char *name, void *(*openfn)(void));
/* The table of the device path names, else of the default device; 0 when neither is listed. */
extern CvFsDevIf *variousProc(char *path, char *out, const char *src);
/* The size of a host file; 0 after an error. */
extern long htCiGetFileSize64(char *name);
/* htCiGetFileSize64, forwarded. */
extern long Forward334310_334B20(char *name);
/* The upper and lower words of a host file's size. */
extern int htci_filesize_upper(char *name);
extern int htci_filesize_lower(void *hn);

/* Copies src to dst (strcpy). */
extern char *func_003A57C4(char *dst, const char *src);
/* Appends src to dst (strcat). */
extern char *func_003A53A8(char *dst, const char *src);

/* A file list as analysis_flist builds it: num entries of 8 bytes (first sector, bytes) at tbl,
 * then from 8 * nmax the names, width + 1 bytes each. */
typedef struct LineTable {
    char *tbl;                  /* 0x00 */
    int num;                    /* 0x04 */
    int nmax;                   /* 0x08 */
    int width;                  /* 0x0C */
} LineTable;

struct IopReq;      /* iopReq.h */

/* A file handle of the host device (htCi). */
typedef struct HtCiHn {
    char used;                  /* 0x00 */
    char sized;                 /* 0x01 1 when the size came from the file list */
    signed char stat;           /* 0x02 0 stopped, 1 done, 2 reading */
    char unk03[5];
    long fsize;                 /* 0x08 file size in bytes */
    int fsct;                   /* 0x10 the same in sectors, rounded up */
    int unk14;                  /* 0x14 */
    int fd;                     /* 0x18 host file descriptor */
    int ofs;                    /* 0x1C next sector to read */
    void *buf;                  /* 0x20 destination of the read */
    int rqsct;                  /* 0x24 sectors asked for */
    int rdsct;                  /* 0x28 sectors read */
    struct IopReq *req;         /* 0x2C the read request, 0 when none is out */
} HtCiHn;
typedef char HtCiHn_size_check[sizeof(HtCiHn) == 0x30 ? 1 : -1];

/* A short busy wait, between two polls of a stream that stops (00333fd8.c). */
void func_00333FD8(void);

/* A file handle of the disc device (dvCi). */
typedef struct DvCiHn {
    char used;                  /* 0x00 */
    char sized;                 /* 0x01 1 when the size came from the file list */
    signed char stat;           /* 0x02 0 stopped, 1 done, 2 reading */
    char unk03;
    unsigned int fsize;         /* 0x04 file size in bytes */
    int fsct;                   /* 0x08 the same in sectors, rounded up */
    int ofs;                    /* 0x0C next sector to read */
    int rqsct;                  /* 0x10 sectors asked for */
    int rdsct;                  /* 0x14 sectors read */
    void *buf;                  /* 0x18 destination of the read */
    struct IopReq *req;         /* 0x1C the read request, 0 when none is out */
    sceCdlFILE file;            /* 0x20 where the file is on the disc */
    sceCdRMode mode;            /* 0x44 */
} DvCiHn;
typedef char DvCiHn_size_check[sizeof(DvCiHn) == 0x48 ? 1 : -1];

/* Clear a file handle of the disc (0x48 bytes), the host (0x30) and the memory (0x38) device. */
extern void Forward3A52F0_332BE0(void *hn);
extern void Forward3A52F0_334500(void *hn);
extern void Forward3A52F0_336588(void *hn);

/* 1 if one of name's first 16 characters is ':' (0x334CB8), else 0. */
extern int htci_is_inc_colon(const char *name);
/* 1 if fname starts with "host", else 0. */
extern int htci_is_bgn_host(char *fname);
/* Looks name up in the file list: out[0] is its file descriptor and out[1] its size, both 0 when
 * it isn't listed. */
extern void htci_get_finf(char *name, int *out);
/* Builds the path to open for name in path. */
extern void htci_conv_fname(const char *name, char *path);

#endif /* GODHAND_CRIFS_H */
