/* The ADPCM block decoder (AdxDec), and the table lookup of CRICFG_Read. */
#include "godhand/NameTable.h"
#include "godhand/globals.h"
#include "godhand/adxPd.h"

/* ── Forward declarations ───────────────────────────────────────────────── */
extern void func_003A52F0(void *a0, int a1, int a2);
extern void ADX_GetCoefficient();          /* K&R: fp args, complex signature    */
extern void Forward33B568_33B658(void);
extern void Forward33B5C8_33B670(void);
extern void func_0033F130(int);

/* ── Branched functions — T0 attempt failed (wrong code size) ────────────── */
extern int Obj0000_Get_D_003C80A4_NE_0_325620(void);

/* adxmng_DecideFramework: resolve a mode of -1 to 2 when D_003C80A4 is set, else 1. */
__attribute__((section(".text.adxmng_DecideFramework")))
int adxmng_DecideFramework(int mode) {
    if (mode == -1) {
        if (Obj0000_Get_D_003C80A4_NE_0_325620() == 1) mode = 2;
        else mode = 1;
    }
    return mode;
}

/* Clears the pool. */
__attribute__((section(".text.Obj33F8_Init_D003EB858_F888")))
void Obj33F8_Init_D003EB858_F888(void) {
    func_003A52F0(D_003EB858, 0, sizeof(D_003EB858));
}

/* Sets the prediction coefficients for a sample rate and cutoff frequency. */
__attribute__((section(".text.ADXPD_SetCoef")))
void ADXPD_SetCoef(AdxDec *dec, int sfreq, int cof) {
    ADX_GetCoefficient(cof, sfreq, &dec->coef0, &dec->coef1);
}

/* Sets the delay samples: dly0 holds each channel's last sample, dly1 the one before. */
__attribute__((section(".text.ADXPD_SetDly")))
void ADXPD_SetDly(AdxDec *dec, short *dly0, short *dly1) {
    dec->dlyL[0] = dly0[0];
    dec->dlyL[1] = dly1[0];
    dec->dlyR[0] = dly0[1];
    dec->dlyR[1] = dly1[1];
}

/* Reads the delay samples back in the same form. */
__attribute__((section(".text.ADXPD_GetDly")))
void ADXPD_GetDly(AdxDec *dec, short *dly0, short *dly1) {
    dly0[0] = dec->dlyL[0];
    dly1[0] = dec->dlyL[1];
    dly0[1] = dec->dlyR[0];
    dly1[1] = dec->dlyR[1];
}

/* Sets the scale key. */
__attribute__((section(".text.Obj33F8_StoreS16Trio_34_FA00")))
void Obj33F8_StoreS16Trio_34_FA00(AdxDec *dec, short key, short keyMul, short keyAdd) {
    dec->key = key;
    dec->keyMul = keyMul;
    dec->keyAdd = keyAdd;
}

/* Reads the scale key. */
__attribute__((section(".text.Obj33F8_LoadU16Trio_34_FA10")))
void Obj33F8_LoadU16Trio_34_FA10(AdxDec *dec, short *key, short *keyMul, short *keyAdd) {
    *key = dec->key;
    *keyMul = dec->keyMul;
    *keyAdd = dec->keyAdd;
}

/* Returns the decoder to the pool. */
__attribute__((section(".text.ADXPD_Destroy")))
void ADXPD_Destroy(AdxDec *dec) {
    if (dec) {
        dec->used = 0;
        func_003A52F0(dec, 0, sizeof(*dec));
    }
}

/* Returns the decoder's state. */
__attribute__((section(".text.Obj33F8_GetWord_C_FA68")))
int Obj33F8_GetWord_C_FA68(AdxDec *dec) {
    return dec->stat;
}

/* ── Branched store functions — moved to src/cod/0033fa70.c ──────────────── */
/* func_0033FA70, ADXPD_EntrySte and func_0033FAD0 match under sn-2.95.3-136   */
/* only.  This TU needs cygnus-2.96, so the three live in their own TU.       */

/* Starts a pass on a free decoder. */
__attribute__((section(".text.ADXPD_Start")))
void ADXPD_Start(AdxDec *dec) {
    if (dec->stat == ADXPD_STAT_FREE) {
        dec->ndecblk = 0;
        dec->stat = ADXPD_STAT_START;
    }
}

/* Frees the decoder and clears both channels' delay samples. */
__attribute__((section(".text.ADXPD_Stop")))
void ADXPD_Stop(AdxDec *dec) {
    dec->stat = ADXPD_STAT_FREE;
    func_003A52F0(dec->dlyL, 0, sizeof(dec->dlyL) + sizeof(dec->dlyR));
}

/* Frees a decoder whose pass has ended. */
__attribute__((section(".text.ADXPD_Reset")))
void ADXPD_Reset(AdxDec *dec) {
    if (dec->stat == ADXPD_STAT_END) {
        dec->stat = ADXPD_STAT_FREE;
    }
}

/* Returns the blocks the last pass decoded. */
__attribute__((section(".text.Obj33F8_GetWord_10_FB60")))
int Obj33F8_GetWord_10_FB60(AdxDec *dec) {
    return dec->ndecblk;
}

/* ── Obj33F8_SetFlag_D003EB850_FB68 — set global flag D_003EB850 = 1 ─────────────────────── */
__attribute__((section(".text.Obj33F8_SetFlag_D003EB850_FB68")))
void Obj33F8_SetFlag_D003EB850_FB68(void) {
    D_003EB850 = 1;
}

/* Decodes the queued blocks of a started decoder, updating its delay samples and key, and marks the
 * pass ended. An odd block count from a stereo pass sets D_003EB850. */
__attribute__((section(".text.ADXPD_ExecHndl")))
void ADXPD_ExecHndl(AdxDec *dec)
{
    if (dec->stat == ADXPD_STAT_START)
        dec->stat = ADXPD_STAT_DECODE;
    if (dec->stat == ADXPD_STAT_DECODE) {
        if (dec->nch == 1) {
            dec->ndecblk = ADX_DecodeMono4(dec->ibuf, dec->nblk, dec->obufL, dec->dlyL, dec->coef0,
                                           dec->coef1, &dec->key, dec->keyMul, dec->keyAdd);
        } else {
            dec->ndecblk = ADX_DecodeSte4(dec->ibuf, dec->nblk, dec->obufL, dec->dlyL, dec->obufR,
                                          dec->dlyR, dec->coef0, dec->coef1, &dec->key, dec->keyMul,
                                          dec->keyAdd);
            if (dec->ndecblk % 2 == 1)
                Obj33F8_SetFlag_D003EB850_FB68();
        }
        dec->stat = ADXPD_STAT_END;
    }
}

/* ── Simple tail-call trampolines (addiu; sd $ra; ld $ra; j target) ─────── */

/* Obj33F8_Tramp_0033B658_FC70 → j Forward33B568_33B658 */
__attribute__((section(".text.Obj33F8_Tramp_0033B658_FC70")))
void Obj33F8_Tramp_0033B658_FC70(void) { Forward33B568_33B658(); }

/* Obj33F8_Tramp_0033B670_FC88 → j Forward33B5C8_33B670 */
__attribute__((section(".text.Obj33F8_Tramp_0033B670_FC88")))
void Obj33F8_Tramp_0033B670_FC88(void) { Forward33B5C8_33B670(); }

/* ── Obj33F8_NoOp_FCA0 — empty function (jr $ra; nop) ───────────────────────── */
__attribute__((section(".text.Obj33F8_NoOp_FCA0")))
void Obj33F8_NoOp_FCA0(void) {}

/* ── Obj33F8_NoOp_FCA8 — empty function (jr $ra; nop) ───────────────────────── */
__attribute__((section(".text.Obj33F8_NoOp_FCA8")))
void Obj33F8_NoOp_FCA8(void) {}

/* Obj33F8_Tramp_0033F130_FCB0 → j func_0033F130 */
__attribute__((section(".text.Obj33F8_Tramp_0033F130_FCB0")))
void Obj33F8_Tramp_0033F130_FCB0(int a0) {
    func_0033F130(a0);
}

/* ── Call-chain functions deferred ───────────────────── */
extern int func_003A5BD8(void *a, void *b, int len);

/* Returns the table entry whose first 0xC bytes equal `name`, or 0 for an empty name or no match. */
__attribute__((section(".text.searchCfgInfo")))
NameEntry *searchCfgInfo(char *name)
{
    NameEntry *e;
    int i;

    if (name[0] == 0) {
        return 0;
    }
    e = D_007588FC;
    for (i = 0; i < D_00758900; i++) {
        if (func_003A5BD8(e, name, NAMETABLE_NAME_LEN) == 0) {
            return e;
        }
        e++;
    }
    return 0;
}

/* ── Call-chain: calls searchCfgInfo + global access ────────────────────── */
extern NameEntry *searchCfgInfo(char *name);

/* Looks up `name` in the entry table and stores its value in *out: 0 on success, -1 with no table, -3 when absent. */
__attribute__((section(".text.CRICFG_Read")))
int CRICFG_Read(char *name, int *out)
{
    NameEntry *e;

    if (D_007588FC == 0) {
        return -1;
    }
    e = searchCfgInfo(name);
    if (e == 0) {
        return -3;
    }
    *out = e->value;
    return 0;
}
