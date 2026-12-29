/* include/godhand/criCbTbl.h - the CRI callback table D_00758620 (8 groups of 6 slots,
 * cygnus code at 0x33B978..0x33BC48), the lock and unlock callbacks next to it and
 * the init at 0x33BE80. Field names are ours; offsets are exact.
 */
#ifndef GODHAND_CRICBTBL_H
#define GODHAND_CRICBTBL_H

#define CRICB_GROUPS   8
#define CRICB_SLOTS    6

typedef struct CriCbEnt {
    void *func;                 /* 0x00 handler, 0 when the slot is free */
    void *obj;                  /* 0x04 handler argument */
    void *name;                 /* 0x08 label for the error report */
} CriCbEnt;                     /* 0x0C */

extern CriCbEnt D_00758620[CRICB_GROUPS][CRICB_SLOTS];

/* svm_SetCbSvr's texts: bad group, default label, full group. */
extern char D_00455EC8[];
extern char D_00455EF0[];
extern char D_00455EF8[];

extern void SVM_CallErr1(const char *msg);

/* A callback and the argument it is called with. */
typedef struct CriCbPair {
    void (*fn)(int arg);        /* 0x00 0 when unset */
    int arg;                    /* 0x04 */
} CriCbPair;                    /* 0x08 */

typedef char CriCbPair_size_check[sizeof(CriCbPair) == 0x08 ? 1 : -1];

extern CriCbPair D_00758860[8]; /* set by SVM_SetCbBdr, run by SVM_GotoSvrBorder */
extern CriCbPair D_007588A0;    /* lock, called by svm_lock */
extern CriCbPair D_007588A8;    /* unlock, called by svm_unlock */

/* svm_lock and svm_unlock with 2 (the first pair) and with 4. */
extern void Forward33B568_33B688(void);
extern int Forward33B5C8_33B6B8(void);
extern void Forward33B568_33B6A0(void);
extern int Forward33B5C8_33B6D0(void);

/* Clear slot `no` of group `grp` of D_00758620. */
extern void func_0033B978(unsigned int grp, unsigned int no);

/* The error callback and the argument it is called with. */
typedef struct CriErrCb {
    void (*fn)(int arg, const char *msg);   /* 0x00 0 when unset */
    int arg;                                /* 0x04 */
} CriErrCb;                                 /* 0x08 */

typedef char CriErrCb_size_check[sizeof(CriErrCb) == 0x08 ? 1 : -1];

extern CriErrCb D_007588B0;

/* Drop the init count; the last call clears what SVM_Init does, and the error callback. */
extern void SVM_Finish(void);
/* Raise the init count; the first call clears the lock, unlock and other single callbacks and the
 * groups' flags and counters (svm_reset_variable), not the tables D_00758620 and D_00758860. */
extern void SVM_Init(void);
/* Set callback `i` of D_00758860, the ones SVM_GotoSvrBorder runs. */
extern void SVM_SetCbBdr(int i, void (*fn)(int), int arg);
extern void Obj0000_Set_D_007588A0_Pair_33BC18(void (*fn)(int), int arg);
extern void Obj0000_Set_D_007588A8_XY_33BC30(void (*fn)(int), int arg);

#endif
