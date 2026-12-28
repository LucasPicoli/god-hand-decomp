/* include/godhand/adxPd.h - the ADPCM block decoder of an ADXB decoder (CRI libadxe, code at
 * 0x33F888..0x33FC70 and 0x341F00..0x342860).
 *
 * Sixteen of them live at D_003EB858; ADXPD_Create (0x33F8B8) hands one out. ADXPD_EntrySte and its
 * mono twins queue the blocks of one pass, ADXPD_Start arms it and ADXPD_ExecHndl decodes them.
 * Field names are ours unless a CRI function name gives them; offsets are exact.
 */
#ifndef GODHAND_ADXPD_H
#define GODHAND_ADXPD_H

#define ADXPD_NUM           16

/* AdxDec.stat */
#define ADXPD_STAT_FREE     0       /* the Entry functions only take a decoder in this state */
#define ADXPD_STAT_START    1       /* set by ADXPD_Start */
#define ADXPD_STAT_DECODE   2
#define ADXPD_STAT_END      3       /* the pass is decoded; ADXPD_Reset frees it */

typedef struct AdxDec {
    int used;                           /* 0x00 */
    int id;                             /* 0x04 index in D_003EB858 */
    int unk08;                          /* 0x08 */
    int stat;                           /* 0x0C ADXPD_STAT_* */
    int ndecblk;                        /* 0x10 blocks the last pass decoded, over both channels */
    int nch;                            /* 0x14 1 mono, 2 stereo */
    signed char *ibuf;                  /* 0x18 the ADX blocks */
    int nblk;                           /* 0x1C blocks to decode, both channels counted */
    short *obufL;                       /* 0x20 output samples: mono or left */
    short *obufR;                       /* 0x24 output samples: right */
    short dlyL[2];                      /* 0x28 the last two samples, mono or left */
    short dlyR[2];                      /* 0x2C the last two samples, right */
    short coef0;                        /* 0x30 prediction coefficients (ADX_GetCoefficient) */
    short coef1;                        /* 0x32 */
    short key;                          /* 0x34 scale key, stepped as blocks are decoded */
    short keyMul;                       /* 0x36 */
    short keyAdd;                       /* 0x38 */
} AdxDec;                               /* 0x3C */
typedef char AdxDec_size_check[sizeof(AdxDec) == 0x3C ? 1 : -1];
typedef char AdxDec_ndecblk_check[(int)&((AdxDec *)0)->ndecblk == 0x10 ? 1 : -1];
typedef char AdxDec_dlyL_check[(int)&((AdxDec *)0)->dlyL == 0x28 ? 1 : -1];
typedef char AdxDec_key_check[(int)&((AdxDec *)0)->key == 0x34 ? 1 : -1];

extern AdxDec D_003EB858[ADXPD_NUM];

/* A free decoder, set up for a 500 Hz cutoff at 44100 Hz, or 0 when all are taken. */
extern AdxDec *ADXPD_Create(void);
extern void ADXPD_Destroy(AdxDec *dec);
/* Sets the prediction coefficients for a sample rate and cutoff frequency. */
extern void ADXPD_SetCoef(AdxDec *dec, int sfreq, int cof);
extern void ADXPD_SetDly(AdxDec *dec, short *dly0, short *dly1);
/* dly0 gets each channel's last sample (left, right), dly1 the one before it. */
extern void ADXPD_GetDly(AdxDec *dec, short *dly0, short *dly1);
extern void Obj33F8_StoreS16Trio_34_FA00(AdxDec *dec, short key, short keyMul, short keyAdd);
extern void Obj33F8_LoadU16Trio_34_FA10(AdxDec *dec, short *key, short *keyMul, short *keyAdd);
/* Returns AdxDec.stat. */
extern int Obj33F8_GetWord_C_FA68(AdxDec *dec);
/* Queues nblk blocks (both channels counted) of stereo; returns 0 when the decoder isn't free. */
extern int ADXPD_EntrySte(AdxDec *dec, signed char *ibuf, int nblk, short *obufL, short *obufR);
/* The same for mono, which decodes into obufL; obufR is only kept. */
extern int func_0033FA70(AdxDec *dec, signed char *ibuf, int nblk, short *obufL, short *obufR);
extern int func_0033FAD0(AdxDec *dec, signed char *ibuf, int nblk, short *obufL, short *obufR);
extern void ADXPD_Start(AdxDec *dec);
/* Frees the decoder and clears its delay samples. */
extern void ADXPD_Stop(AdxDec *dec);
/* Frees a decoder whose pass has ended. */
extern void ADXPD_Reset(AdxDec *dec);
/* Returns AdxDec.ndecblk. */
extern int Obj33F8_GetWord_10_FB60(AdxDec *dec);
/* Sets D_003EB850. */
extern void Obj33F8_SetFlag_D003EB850_FB68(void);
/* Decodes the queued blocks of a started decoder. */
extern void ADXPD_ExecHndl(AdxDec *dec);

/* Decode nblk blocks and return the number decoded. dly and key are updated for the next pass. */
extern int ADX_DecodeMono4(signed char *ibuf, int nblk, short *obuf, short *dly, short coef0,
                           short coef1, short *key, short keyMul, short keyAdd);
extern int ADX_DecodeSte4(signed char *ibuf, int nblk, short *obufL, short *dlyL, short *obufR,
                          short *dlyR, short coef0, short coef1, short *key, short keyMul,
                          short keyAdd);
/* The two ways ADX_DecodeSte4 decodes, chosen by D_003EC660. */
extern int ADX_DecodeSte4AsSte(signed char *ibuf, int nblk, short *obufL, short *dlyL, short *obufR,
                               short *dlyR, short coef0, short coef1, short *key, short keyMul,
                               short keyAdd);
extern int func_003420E0(signed char *ibuf, int nblk, short *obufL, short *dlyL, short *obufR,
                         short *dlyR, short coef0, short coef1, short *key, short keyMul,
                         short keyAdd);

#endif
