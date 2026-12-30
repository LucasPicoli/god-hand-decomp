/* include/godhand/criSj.h - CRI stream joint (SJ) interface and the Sofdec SJ helpers.
 *
 * Field names are ours; vtable offsets are exact.
 */
#ifndef GODHAND_CRISJ_H
#define GODHAND_CRISJ_H

#include "godhand/criSjIf.h"

/* The memory stream joint (SJMEM). */
typedef struct SjMem {
    void *vtbl;                 /* 0x00 */
    int used;                   /* 0x04 */
    void *uuid;                 /* 0x08 */
    int dataLen;                /* 0x0C bytes of data available */
    int readPos;                /* 0x10 offset of the next read from base */
    Sint8 *base;                /* 0x14 */
    int size;                   /* 0x18 */
    void (*cb)(void *obj, int ev);  /* 0x1C error callback */
    void *cbobj;                /* 0x20 */
} SjMem;
typedef char SjMem_size_check[(sizeof(SjMem) == 0x24) ? 1 : -1];

/* A recorded tag chunk; set is 1 once ck holds the chunk. */
typedef struct SjTagRec {
    int set;                    /* 0x00 */
    SjChunk ck;                 /* 0x04 */
} SjTagRec;

#define SJ_TAG_SET  1           /* SjTagRec.set once ck holds the chunk */

/* The ring-buffer stream joint (CRI's SJRBF), one of a pool of 0x40-byte objects. */
typedef struct SjRbf {
    void *vtbl;                 /* 0x00 */
    int used;                   /* 0x04 */
    void *uuid;                 /* 0x08 */
    int data;                   /* 0x0C bytes of data */
    int free;                   /* 0x10 bytes free */
    int freePos;                /* 0x14 */
    int dataPos;                /* 0x18 */
    Sint8 *buf;                 /* 0x1C */
    int size;                   /* 0x20 */
    int extra;                  /* 0x24 */
    int flow[2][2];             /* 0x28 bytes by lane (0 free, 1 data): [lane][0] taken, [lane][1] put */
    void (*err)(void *obj, int code);   /* 0x38 */
    void *errObj;               /* 0x3C */
} SjRbf;
typedef char SjRbf_size_check[(sizeof(SjRbf) == 0x40) ? 1 : -1];

/* One chunk node of the unified stream joint (CRI's SJUNI). */
typedef struct SjUniChunk {
    struct SjUniChunk *next;    /* 0x00 */
    int unk4;
    SjChunk ck;                 /* 0x08 */
} SjUniChunk;
typedef char SjUniChunk_size_check[(sizeof(SjUniChunk) == 0x10) ? 1 : -1];

/* The unified stream joint (CRI's SJUNI), one of a pool of 0x30-byte objects (0x33A228). */
typedef struct SjUni {
    void *vtbl;                 /* 0x00 */
    signed char used;           /* 0x04 */
    signed char mode;           /* 0x05 1: chunks are split (0x33A81C) and joined (0x33A978,
                                 * 0x33AAD0) */
    char pad6[2];
    void *uuid;                 /* 0x08 */
    SjUniChunk *buf;            /* 0x0C */
    int nchunk;                 /* 0x10 */
    SjUniChunk *free;           /* 0x14 */
    SjUniChunk *list[4];        /* 0x18 by lane */
    void (*err)(void *obj, int code);   /* 0x28 */
    void *errObj;               /* 0x2C */
} SjUni;
typedef char SjUni_size_check[(sizeof(SjUni) == 0x30) ? 1 : -1];

extern int sjuni_GetNumData(SjUni *sj, int id);
extern void sjuni_GetChunk(SjUni *sj, int id, int len, SjChunk *ck);
extern void sjuni_PutChunk(SjUni *sj, int id, SjChunk *ck);
extern void sjuni_UngetChunk(SjUni *sj, int id, SjChunk *ck);
/* Takes a free object from the pool and sets it up on buf, size bytes of chunk nodes; 0 when none
 * is free (0x33A248). */
extern SjUni *sjuni_Create(int mode, SjUniChunk *buf, int size);
/* Empties the lanes and puts every chunk node on the free list. A null or unused e is only reported
 * (0x33A518, 0x33A540). */
extern void sjuni_Reset(SjUni *e);

extern int SJRBF_GetFlowCnt(SjObj *sj, int lane, int kind);
extern Sint8 *SJ_SearchTag(SjChunk *ck, Sint8 *tag, Sint8 *endtag, SjChunk *tagck);

/* Sofdec stream-joint position feed (0x327818..). */
extern int GetVia4_Obj33C8_GetField_28_7818_327818(void *sj);
extern int ADXSJD_GetLpStartOfst(void *sj);
extern int GetVia4_Obj33C8_GetField_30_7860_327860(void *sj);
extern void Forward33CFB8_327970(void *sj);
extern void Forward33CFF8_327988(void *sj);
extern void Obj3270_SetField_34(void *sj, int v);
extern void Obj3270_SetField_3C(void *sj, int v);
extern void Obj3270_SetField_40(void *sj, int v);
extern void Obj3270_SetField_44(void *sj, int v);
extern void Obj3270_SetField_48_4C(void *sj, void (*fn)(char *), void *arg);
extern void func_0033F130(const char *msg);
/* The same with arg appended, and "val val2" as text into str (ADXERR_* in CRI's library). */
extern void func_0033F1A8(const char *msg, const char *arg);
extern void ADXERR_ItoA2(int val, int val2, Sint8 *str, int len);
/* The CRI lock pair. */
extern void Forward33B658_33E678(void);
extern void Forward33B670_33E690(void);
/* An error callback: passes msg to func_0033F130. */
extern void Forward33F130_3248D8(int a0, const char *msg);
/* The default error callbacks of SJMEM, SJRBF and SJUNI: each reports its library's text and reads
 * neither argument. */
extern void Forward340AE8_338A28(void *obj, int code);
extern void Forward340AE8_339438(void *obj, int code);
extern void Forward340AE8_33A028(void *obj, int code);

#endif /* GODHAND_CRISJ_H */
