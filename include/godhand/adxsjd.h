/* include/godhand/adxsjd.h - the ADX stream-joint decoder slots (cygnus code at 0x3265A8..).
 *
 * Sixteen slots of 0xAC bytes at D_003CF9F0. A slot is free while `used`
 * is 0. Field names are ours; offsets are exact.
 */
#ifndef GODHAND_ADXSJD_H
#define GODHAND_ADXSJD_H

#include "godhand/criSj.h"

struct ADX_BASIC;

#define ADXSJD_SLOTS 16
#define ADXSJD_MAX_SJ 15        /* stream joints per slot, 0x0C..0x47 */

/* AdxSjd.unk01, the decoder's state as Obj3260_GetByte_1_D778 returns it */
#define ADXSJD_STAT_DECODE  2       /* adxsjd_decode_prep has read the header (0x326B70) */
#define ADXSJD_STAT_END     3       /* no more data to decode (0x326D40, 0x326DAC, 0x326F3C) */
#define ADXSJD_STAT_ERROR   4       /* a bad header (0x326964, 0x326A54) */

typedef struct AdxSjd {
    signed char used;           /* 0x00 1 while the slot is allocated */
    signed char unk01;          /* 0x01 */
    signed char nsj;            /* 0x02 number of stream joints */
    signed char isAu;           /* 0x03 set for an AU stream, tested at 0x326D14 */
    struct ADX_BASIC *adxb;     /* 0x04 the ADXB decoder */
    int owner;                  /* 0x08 creator argument */
    int sj[ADXSJD_MAX_SJ];      /* 0x0C stream joint handles */
    int unk48;                  /* 0x48 */
    int unk4C;                  /* 0x4C */
    int unk50;                  /* 0x50 */
    int unk54;                  /* 0x54 */
    char unk58[0xAC - 0x58];
} AdxSjd;

extern AdxSjd D_003CF9F0[ADXSJD_SLOTS];

/* The getters of a slot (AdxPly.sjd). */
extern int Obj3270_GetVia4_Obj33C8_14_7788(void *a0);
extern int Obj3270_GetVia4_0033CEF0_77B8(void *a0);
extern int Obj3270_GetVia4_Obj33C8_18_77E8(void *a0);
extern int Obj3270_GetVia4_0033CE98_77A0(void *a0);
extern int Obj3270_GetVia4_Obj33C8_10_77D0(void *a0);
extern int Obj3270_GetVia4_Obj33C8_98_7770(void *a0);
extern int Obj3270_GetField_30(void *a0);
extern int GetVia4_Obj33C8_GetShort_24_327800(void *sj);
extern int GetVia4_Obj33C8_GetField_34_7878_327878(void *sj);
extern void *func_00327968(void *a0);
extern void StoreArgAndUpdateChildB(void *obj, int nsmpl);
extern int Obj3260_GetByte_1_D778(AdxSjd *sjd);         /* unk01, an ADXSJD_STAT_* */
extern void ADXSJD_Start(AdxSjd *sjd);
extern void ADXSJD_Stop(AdxSjd *sjd);
extern void ADXSJD_ExecHndl(AdxSjd *sjd);
extern int Obj3270_GetField_2C(void *a0);
/* Tells the decoder that no more data will come. */
extern void ADXSJD_TermSupply(AdxSjd *sjd);
/* Returns PS2RNA_GetNumRoom(rna) (003260.c). */
extern int ADXRNA_GetNumRoom(int *rna);

#endif
