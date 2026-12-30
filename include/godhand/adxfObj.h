/* include/godhand/adxfObj.h - the 0x44-byte slots of the ADXF object pool (CRI libadxe).
 *
 * D_003EAEC8 holds 16 slots. adxf_AllocAdxFs hands out the first slot whose
 * first byte is 0. Field names are ours, taken from the constructor; offsets
 * are exact. A field nobody has named yet stays as unkNNN padding.
 */
#ifndef GODHAND_ADXFOBJ_H
#define GODHAND_ADXFOBJ_H

#define ADXFOBJ_NUM        16
#define ADXFOBJ_STRIDE     0x44
#define ADXFOBJ_BUF_LEN    0x100
#define ADXFOBJ_STATE_USED 1
#define ADXFOBJ_DEF_PARAM  0x200

struct ADXStm;                          /* ADXStm.h */
struct SjObj;                           /* criSjIf.h */

typedef struct AdxfObj {
    signed char used;                   /* 0x00 0 = free slot */
    signed char kind;                   /* 0x01 also the state: 1 or 3 open, 2 busy */
    signed char flag02;                 /* 0x02 adxf_CloseSjStm does nothing when nonzero */
    signed char flag03;                 /* 0x03 */
    struct ADXStm *stm;                 /* 0x04 the handle's stream */
    struct SjObj *sj;                   /* 0x08 the joint of the read under way, 0 if none */
    int unk0C;
    int unk10;
    int unk14;                          /* 0x14 */
    int unk18;                          /* 0x18 */
    int unk1C;                          /* 0x1C */
    int unk20;                          /* 0x20 */
    void *buf;                          /* 0x24 the read's buffer */
    int size;                           /* 0x28 and its size in bytes */
    int param;                          /* 0x2C */
    char unk30[0x14];
} AdxfObj;                              /* 0x44 */

extern AdxfObj D_003EAEC8[ADXFOBJ_NUM];
extern AdxfObj *adxf_AllocAdxFs(void);
extern void *func_00327D00(int a, int len);
extern void func_0033F130(const char *msg); /* ADXERR_CallErrFunc1 in recvx-decomp (MIT) */
extern char D_004515E8[];
extern char D_00451620[];

#endif
