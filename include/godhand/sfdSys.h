/* include/godhand/sfdSys.h - the Sofdec system block at D_003EE0C0 (CRI libsfd, src/cod/0034d8.c).
 *
 * Its init routine copies a 0x190-byte default table in, then takes the
 * caller's init record (8 bytes: the table and an int). Field names are ours,
 * taken from that routine; offsets are exact. A field nobody has named yet
 * stays as unkNNN padding.
 */
#ifndef GODHAND_SFDSYS_H
#define GODHAND_SFDSYS_H

#include "godhand/Sfd.h"

#define SFDSYS_DEF_LEN   0x190
#define SFDSYS_CLR_WORDS 8

typedef struct SfdSysPair { char b[8]; } SfdSysPair;    /* byte-aligned 8-byte copy */

/* What the caller hands to init. */
typedef struct SfdSysInit {
    void *tbl;                          /* 0x00 transport table */
    int arg;                            /* 0x04 */
} SfdSysInit;
typedef char SfdSysInit_size_check[sizeof(SfdSysInit) == 0x8 ? 1 : -1];

typedef struct SfdSys {
    char defTbl[SFDSYS_DEF_LEN];        /* 0x000 */
    SfdSysPair pair;                    /* 0x190 */
    int unk198;                         /* 0x198 */
    SfdErrSlot err;                     /* 0x19C D_003EE25C, for calls made without a handle */
    char sub1B0[0xC];                   /* 0x1B0 */
    char sub1BC[0x40];                  /* 0x1BC */
    int clr1FC[2];                      /* 0x1FC */
    int words[SFDSYS_CLR_WORDS];        /* 0x204 cleared by init */
} SfdSys;

extern SfdSys D_003EE0C0;
extern char D_00459760[];
extern char D_003EE280[];
extern void UTY_MemcpyByte(void *dst, const void *src, unsigned int n);
extern void UTY_MemsetDword(void *dst, int val, unsigned int n);
extern void *MEM_Copy(void *dst, const void *src, int n);
extern void Obj34D8_Thunk_DD58(SfdErrSlot *slot);
extern void SFTIM_Init(void *p, int a);
extern void func_0034BA68(void *p);
extern void Obj34D8_ClearTwoWords_1FC(char *p);
extern int SFTRN_Init(void *dst, void *src);

#endif
