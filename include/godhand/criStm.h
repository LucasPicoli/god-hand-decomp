/* include/godhand/criStm.h - CRI stream handle pool (cygnus code at 0x336E88..).
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_CRISTM_H
#define GODHAND_CRISTM_H

#include "godhand/newlibString.h"
#include "godhand/criSjIf.h"

typedef struct StmEnt {
    char used;                  /* 0x00 */
    void *f4;                   /* 0x04 the IOP joint */
    SjObj *obj;                 /* 0x08 the temporary joint */
    void *sjx;                  /* 0x0C */
    SjChunk ck;                 /* 0x10 its buffer in IOP memory, given to obj */
} StmEnt;


extern int D_003E0708;          /* pool entry count */
extern int D_003E070C;          /* heap size */
extern int D_003E0710;          /* config flag */
extern void *D_003E0714;        /* IOP heap block */
extern char *D_003E0718;        /* aligned heap base */
extern char D_003E071C;         /* heap owned */
extern StmEnt D_003E0768[];

/* D_003E0710 once the caller set the pool size; with no entries PS2RNA calls do nothing. */
#define CRISTM_POOL_CONFIGURED  1
#define PS2RNA_BITS_PER_SAMPLE  16      /* the only sample width PS2RNA plays */


/* printf-style logger. */
extern void ADXPS2_PrintfErr(const char *fmt, ...);
/* memcpy. */
extern void *func_003A5148(void *dst, const void *src, unsigned int n);

#endif /* GODHAND_CRISTM_H */
