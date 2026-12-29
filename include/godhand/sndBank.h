/* include/godhand/sndBank.h - sound bank registration (sn code at 0x374B70 and 0x375988).
 *
 * Field names are ours, except those of the stream bank records (below); offsets are exact.
 */
#ifndef GODHAND_SNDBANK_H
#define GODHAND_SNDBANK_H

/* A bank file header. The offsets are from the header. */
typedef struct SndBankHdr {
    int id;                     /* 0x00 */
    int dataOfs;                /* 0x04 */
    int unk08;
    int unk0C;
    int tblOfs;                 /* 0x10 */
    int num;                    /* 0x14 */
    int tbl2Ofs;                /* 0x18 */
    int tbl3Ofs;                /* 0x1C */
} SndBankHdr;

/* A registered bank slot: the header with its offsets resolved. */
typedef struct SndBank {
    int id;                     /* 0x00 */
    char *data;                 /* 0x04 */
    int sysMem;                 /* 0x08 */
    int size;                   /* 0x0C */
    char *tbl;                  /* 0x10 */
    int num;                    /* 0x14 */
    char *tbl2;                 /* 0x18 */
    char *tbl3;                 /* 0x1C */
} SndBank;

/* One entry of a bank's extra block. */
typedef struct SndSeBankEnt {
    char unk00[0xA];
    unsigned char trackNum;     /* 0x0A */
    unsigned char unk0B;        /* 0x0B bits 2 and 3: 2 and 3 always give 0 from 0x37C630 */
    unsigned char steScale;     /* 0x0C scales steVol, 0..0x7F */
    unsigned char srdScale;     /* 0x0D scales srdVol, 0..0x7F */
    char unk0E[2];
    unsigned char unk10;        /* 0x10 0 starts the sequence from 0 (0x3731C0) */
    char unk11[15];             /* 0x11 */
} SndSeBankEnt;
typedef char SndSeBankEnt_size_check[sizeof(SndSeBankEnt) == 0x20 ? 1 : -1];

/* A bank's optional extra block. In the file ent and data2 are offsets from the block;
 * func_00374B70 turns them into pointers once and sets fixed. */
typedef struct SndBankExt {
    int unk00;
    SndSeBankEnt *ent;          /* 0x04 */
    char *data2;                /* 0x08 */
    unsigned char fixed;        /* 0x0C */
} SndBankExt;

/* Each bank's extra block, or 0. */
extern SndBankExt *D_00773250[];

/* Register a bank in slot `bank` and tell the driver. func_00374B70 also takes the optional extra
 * block and fills D_0076DF10; SdeSsqHedOpen fills D_0076EA50. */
void func_00374B70(short bank, SndBankHdr *hdr, int sysMem, int size, SndBankExt *ext);
void SdeSsqHedOpen(short bank, SndBankHdr *hdr, int sysMem, int size);
/* Clear slot index of D_0076EA50 (0x375A78). */
void func_00375A78(short index);
/* Is a bank in use? 1 when a request waits on it, 2 when a channel plays it, else 0 (0x375128). */
int func_00375128(short bank);

/* Two of the bank tables, 48 slots each; the third, of stream banks, is D_0076E510 below. */
extern SndBank D_0076DF10[];
extern SndBank D_0076EA50[];

/* One row of a stream bank (0x60 bytes). The field names of SndStrRow, SndStrTag and SndStrBank are
 * those of SND_STR_TBL, SND_STR_TAG and SND_STR_HED in the debug info of Viewtiful Joe 2 (PS2,
 * 6 Aug 2004). */
typedef struct SndStrRow {
    short blkNo;                /* 0x00 */
    short reqNo;                /* 0x02 */
    short strNo;                /* 0x04 the row's file, an index into SndStrBank.tag */
    char unk06[8];
    unsigned short bitFlag;     /* 0x0E SNDSTR_ROW_OFF */
    char unk10[0x30];
    int trkMax;                 /* 0x40 copied from the file's tag, up to loopEndAdrs */
    int smpRate;                /* 0x44 */
    int fileOfst;               /* 0x48 */
    int fileSize;               /* 0x4C */
    int loopTopAdrs;            /* 0x50 */
    int loopEndAdrs;            /* 0x54 */
    char unk58[8];
} SndStrRow;

#define SNDSTR_ROW_OFF  0x8000  /* SndStrRow.bitFlag: the row holds no sound */

typedef char SndStrRow_size_check[sizeof(SndStrRow) == 0x60 ? 1 : -1];
typedef char SndStrRow_bitFlag_check[((int)&((SndStrRow *)0)->bitFlag == 0x0E) ? 1 : -1];
typedef char SndStrRow_trkMax_check[((int)&((SndStrRow *)0)->trkMax == 0x40) ? 1 : -1];
typedef char SndStrRow_loopEndAdrs_check[((int)&((SndStrRow *)0)->loopEndAdrs == 0x54) ? 1 : -1];

/* One file of a stream bank. */
typedef struct SndStrTag {
    int trkMax;                 /* 0x00 */
    int smpRate;                /* 0x04 */
    int fileOfst;               /* 0x08 */
    int fileSize;               /* 0x0C */
    int loopTopAdrs;            /* 0x10 */
    int loopEndAdrs;            /* 0x14 */
    char unk18[8];
} SndStrTag;

typedef char SndStrTag_size_check[sizeof(SndStrTag) == 0x20 ? 1 : -1];

/* A registered stream bank. */
typedef struct SndStrBank {
    int strNum;                 /* 0x00 rows; retail reads its low half (0x386E08) */
    SndStrRow *str;             /* 0x04 */
    int unk08;
    SndStrTag *tag;             /* 0x0C */
    char unk10[0x10];
} SndStrBank;

typedef char SndStrBank_size_check[sizeof(SndStrBank) == 0x20 ? 1 : -1];
typedef char SndStrBank_tag_check[((int)&((SndStrBank *)0)->tag == 0x0C) ? 1 : -1];

/* Four banks: sdeStrWorkClear clears 0x80 bytes here (0x377D9C). */
extern SndStrBank D_0076E510[4];

/* Copy row reqNo of stream bank blkNo to row, with its file's tag; 0, or -1 with an empty row
 * (strTblSetError) when the bank has no such row or the row is off. */
int SdeStrTblGet(short blkNo, short reqNo, SndStrRow *row);
/* Clear row, set its two numbers and turn it off. */
void strTblSetError(short blkNo, short reqNo, SndStrRow *row);

/* The command record posted to the sound driver for a bank (D_0076A880). */
typedef struct SndBankCmd {
    int unk00;
    int bank;                   /* 0x04 */
    int id;                     /* 0x08 */
    char *data;                 /* 0x0C */
    int sysMem;                 /* 0x10 */
    int size;                   /* 0x14 */
    char *tbl;                  /* 0x18 */
    int num;                    /* 0x1C */
    char *tbl2;                 /* 0x20 */
    char *tbl3;                 /* 0x24 */
} SndBankCmd;

extern SndBankCmd D_0076A880;

#endif /* GODHAND_SNDBANK_H */
