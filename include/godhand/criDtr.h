/* include/godhand/criDtr.h - CRI's DTR objects (cygnus code at 0x33FDC0..0x3403C8): each moves data
 * from one stream joint to another by SIF DMA. Offsets are exact.
 */
#ifndef GODHAND_CRIDTR_H
#define GODHAND_CRIDTR_H

#include "godhand/IopXfer.h"
#include "godhand/criSjIf.h"

#define DTR_MAX_OBJ   0x20

typedef struct DtrObj {
    signed char used;                   /* 0x00 */
    signed char stat;                   /* 0x01 1 from DTR_Start until DTR_Stop */
    signed char trnflg;                 /* 0x02 1 while a DMA is in flight */
    signed char unk03;
    SjObj *src;                         /* 0x04 */
    SjObj *dst;                         /* 0x08 */
    SjChunk srcCk;                      /* 0x0C the chunk being sent, and where it goes */
    SjChunk dstCk;                      /* 0x14 */
    IopXferDma dma;                     /* 0x1C */
    int dmaId;                          /* 0x2C */
    int srcLane;                        /* 0x30 SJ_LANE_FULL; never read by these functions */
    int dstLane;                        /* 0x34 SJ_LANE_FREE; likewise */
    int unit;                           /* 0x38 a send is a multiple of this many bytes */
    int total;                          /* 0x3C */
} DtrObj;
typedef char DtrObj_size_check[sizeof(DtrObj) == 0x40 ? 1 : -1];

extern DtrObj D_003EBC20[DTR_MAX_OBJ];

/* Takes a free object to move data from src to dst; 0 when all are used. */
extern DtrObj *DTR_Create(SjObj *src, SjObj *dst);
/* Frees the object. */
extern void DTR_Destroy(DtrObj *dtr);
/* Sets stat to 1 and total to 0. */
extern void DTR_Start(DtrObj *dtr);
/* Gives a DMA in flight's chunks back when it ends and sets stat to 0. */
extern void DTR_Stop(DtrObj *dtr);
/* The object's stat. */
extern int func_00340128(DtrObj *dtr);

#endif
