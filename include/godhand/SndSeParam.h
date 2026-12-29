/* include/godhand/SndSeParam.h - one sound effect's parameter record, as the
 * debug page at 0x378D18 prints it (the format strings at 0x45B370..0x45B5A8
 * name every field). The page reads it at owner + 0x9C. A bank entry, 0x20
 * bytes, carries the volume scales the page applies when the record points
 * into a bank. Field names follow the debug labels; reqNo, paraChg and dopPch, which
 * the page doesn't print, are SND_ISS_TBL's in the debug info of Viewtiful Joe 2
 * (PS2, 6 Aug 2004). 0x30 bytes: InitSoundBlock_374D98 clears 0x30 (0x374DCC),
 * and a bank's rows are 0x30 apart (0x376BC0).
 */
#ifndef GODHAND_SNDSEPARAM_H
#define GODHAND_SNDSEPARAM_H

#define SNDSE_FLAG_DUMMY     0x8000     /* flags: "DUMMY DATA", nothing else printed */
#define SNDSE_FLAG_PRIO_F    0x10       /* flags: PRIO_MODE F, else B */
#define SNDSE_FLAG_TAKE_SAME 0x20       /* flags: may stop a sound of its own priority (0x37CFC0);
                                         * the name is ours */
#define SNDSE_FLAG_PAN_FIX   0x02       /* flags: PAN_FLAG FIX, else SOFT */
#define SNDSE_EFX_ON         0x01       /* efx: EFX_FLAG ON */
#define SNDSE_TBL_FIX        (-1)       /* tblIdx: "FIX" */
#define SNDSE_NO_BANK_ENT    0xFFFF     /* bankEnt: no bank entry */
#define SNDSE_VOL_MAX        0x7F

typedef struct SndSeBankEnt {
    char unk00[0xC];
    unsigned char steScale;             /* 0x0C scales steVol, 0..0x7F */
    unsigned char srdScale;             /* 0x0D scales srdVol, 0..0x7F */
    char unk0E[0x20 - 0xE];
} SndSeBankEnt;                         /* 0x20 */

typedef struct SndSeBank {
    int unk00;
    SndSeBankEnt *ent;                  /* 0x04 */
} SndSeBank;

typedef struct SndSeParam {
    short bank;                         /* 0x00 index into the bank table */
    short reqNo;                        /* 0x02 row of the bank */
    short smpNo;                        /* 0x04 SMP_NO */
    signed char chNo;                   /* 0x06 CH_NO */
    signed char poly;                   /* 0x07 POLY */
    signed char prioNo;                 /* 0x08 PRIO_NO */
    signed char srdType;                /* 0x09 SRD_TYPE, index into a name table */
    unsigned short paraChg;             /* 0x0A */
    unsigned short efx;                 /* 0x0C SNDSE_EFX_ON */
    unsigned short flags;               /* 0x0E SNDSE_FLAG_* */
    short steVol;                       /* 0x10 STE_VOL */
    short srdVol;                       /* 0x12 SRD_VOL */
    short stePan;                       /* 0x14 STE_PAN */
    short srdDir;                       /* 0x16 SRD_DIR */
    short rndPchL;                      /* 0x18 RND_PCH_L */
    short rndPchH;                      /* 0x1A RND_PCH_H */
    short dopPch;                       /* 0x1C */
    signed char tblIdx;                 /* 0x1E TBL_IDX, SNDSE_TBL_FIX */
    signed char unk1F;
    signed char free[4];                /* 0x20 FREE[0..3] */
    unsigned char unk24[4];             /* 0x24 to 0x26 go into a voice's flags (0x2CE328) */
    unsigned short bankEnt;             /* 0x28 SNDSE_NO_BANK_ENT */
    char unk2A[6];
} SndSeParam;

typedef char SndSeParam_size_check[sizeof(SndSeParam) == 0x30 ? 1 : -1];
typedef char SndSeParam_bankEnt_check[((int)&((SndSeParam *)0)->bankEnt == 0x28) ? 1 : -1];

#endif
