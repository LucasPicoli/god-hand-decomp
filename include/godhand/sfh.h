/* include/godhand/sfh.h - the Sofdec stream header reader (SFH, CRI libsfd, 0x35D0..). */
#ifndef GODHAND_SFH_H
#define GODHAND_SFH_H

/* A header handle. */
typedef struct SfhObj {
    int stat;                   /* 0x00 -1 for a header SFH_IsSfdHeader rejects, 2 once accepted */
    char *buf;                  /* 0x04 the header's bytes */
    unsigned int size;          /* 0x08 */
    int ver;                    /* 0x0C major * 100 + minor */
} SfhObj;                       /* 0x10 */

/* The handle table at D_00766C90. */
typedef struct SfhLib {
    int num;                    /* 0x00 handles in tbl */
    int cnt;                    /* 0x04 handles in use */
    SfhObj *tbl;                /* 0x08 */
} SfhLib;

#endif
