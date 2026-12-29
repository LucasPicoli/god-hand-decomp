/* include/godhand/ps2rna.h - the PS2RNA handle (CRI, cygnus code at 0x337400..).
 *
 * Offsets are exact; field names are ours.
 */
#ifndef GODHAND_PS2RNA_H
#define GODHAND_PS2RNA_H

#include "godhand/criDtr.h"
#include "godhand/criStm.h"

#define PS2RNA_NUM          16

/* One PS2RNA handle (0x64 bytes). Each xxxSent field is the value of xxx last sent to the IOP; the
 * setting names are those of the PS2RNA_Set* function that writes them. */
typedef struct RnaObj {
    signed char used;                       /* 0x00 */
    signed char spu2CorePrev;               /* 0x01: the core before a change (0x337BBC) */
    char pad02[2];
    int maxnch;                             /* 0x04 */
    StmEnt *ent[2];                         /* 0x08 */
    DtrObj *dtr[2];                         /* 0x10 */
    SjObj *sj[2];                           /* 0x18 */
    /* The IOP side's handle, named and typed as src/cod/003260.c's PS2RNA_OBJ
     * has it. With int here and in Ps2RnaCmd, ps2rna_sndcbf is 205 for 202 instructions. */
    void *ioprna;                           /* 0x20 */
    int unk24;                              /* 0x24 */
    int unk28;                              /* 0x28 */
    int unk2C;                              /* 0x2C */
    int sfreq;                              /* 0x30 */
    int sfreqSent;                          /* 0x34 */
    int outvol;                             /* 0x38: 0 down to -999 */
    int outvolSent;                         /* 0x3C */
    int outpan[2];                          /* 0x40 */
    int outpanSent[2];                      /* 0x48 */
    signed char playsw;                     /* 0x50 */
    signed char playswSent;                 /* 0x51 */
    signed char nch;                        /* 0x52 */
    signed char nchSent;                    /* 0x53 */
    signed char stmType;                    /* 0x54 */
    signed char stmTypeSent;                /* 0x55 */
    signed char spu2Core;                   /* 0x56 */
    signed char spu2CoreSent;               /* 0x57 */
    signed char unk58;                      /* 0x58 */
    signed char unk59;                      /* 0x59 */
    signed char discardswSent;              /* 0x5A */
    signed char discardsw;                  /* 0x5B */
    int outBalance;                         /* 0x5C */
    int outBalanceSent;                     /* 0x60 */
} RnaObj;

typedef char RnaObj_size_check[sizeof(RnaObj) == 0x64 ? 1 : -1];

/* One command for the IOP. */
typedef struct {
    short cmd;
    short rsv;
    void *ioprna;
    int arg1;
    int arg2;
} Ps2RnaCmd;

typedef struct {
    int ncmd;
    int rsv[3];
    Ps2RnaCmd cmd[128];
} Ps2RnaCmdBuf;

extern RnaObj D_003E2B68[PS2RNA_NUM];
extern int D_003DF768[1000];    /* IOP level for each output volume step, 0x100 down */
/* Setters of a handle; the Obj3260_* ones (ADXRNA_* in CRI's library) pass on to PS2RNA_*. */
extern int PS2RNA_SetBitPerSmpl(RnaObj *rna, int bps);
extern void PS2RNA_SetDiscardSw(RnaObj *rna, int sw);
extern void PS2RNA_SetTransSw(RnaObj *rna, int sw);
extern void PS2RNA_SetPlaySw(RnaObj *rna, int sw);
extern void PS2RNA_SetNumChan(RnaObj *rna, int nch);
extern void PS2RNA_SetSfreq(RnaObj *rna, int sfreq);
extern int PS2RNA_GetNumData(RnaObj *rna);
extern int Obj3260_Tramp_003383B0_D358(RnaObj *rna);    /* samples waiting in the output */
extern void Obj3260_Tramp_00338848_D428(RnaObj *rna, int bps);
extern void Obj3260_Tramp_00338710_D3C8(RnaObj *rna, int sfreq);
extern void Obj3260_Tramp_003386E0_D3B0(RnaObj *rna, int nch);
extern void Obj3260_Tramp_003382A0_D320(RnaObj *rna, int sw);   /* transfer switch */
extern void Obj3260_Tramp_00338338_D338(RnaObj *rna, int sw);   /* play switch */
extern void Obj3260_NoOp_D490(RnaObj *rna, int nsmpl);          /* does nothing */
/* Reads neither argument; returns 0. */
extern int Obj3260_CallReturn0_003388F8_D498(RnaObj *rna, void *info);
/* The send callback: fills buf with the changed settings; arg is not read. */
extern void ps2rna_sndcbf(int arg, Ps2RnaCmdBuf *buf);

#endif
