#include "godhand/globals.h"
#include "godhand/adxPly.h"
#include "godhand/adxInit.h"

/* ── External forward declarations ──────────────────────────────────────── */
extern void Forward33B658_33E678(void);   /* target of Obj3290_Tramp_0033E678_9028 trampoline     */
extern void Forward33B670_33E690(void);   /* target of Obj3290_Tramp_0033E690_9040 trampoline     */
extern void SVM_TestAndSet(void);   /* target of Obj3290_Tramp_0033BF18_9058 trampoline     */
extern void NoOp_33E6A8(void);   /* target of Obj3290_Tramp_0033E6A8_9070 trampoline     */
extern void NoOp_33E6B0(void);   /* target of Obj3290_Tramp_0033E6B0_9088 trampoline     */
extern void Obj0000_Set_D_003D8488_3313F0(void);   /* target of Obj3290_Tramp_003313F0_9278 trampoline     */
extern void GetD003D848C_3313E0(void);   /* target of Obj3290_Tramp_003313E0_9298 trampoline     */

/* ── External global ─────────────────────────────────────────────────────── */

/* ────────────────────────────────────────────────────────────────────────── */
/* call_chain — 6 functions (deferred)                    */
/* ────────────────────────────────────────────────────────────────────────── */

/* CRI libadxe (ADXPS2): register the "MFS" (mfCi) and "CDV" (dvCi) file devices, make "CDV" the
 * default, and set the DVCI read mode and root directory from cfg (zeros without one). */
__attribute__((section(".text.ADXPS2_SetupDvdFs")))
void ADXPS2_SetupDvdFs(AdxDvdCfg *cfg)
{
    /* The version text is read and thrown away: retail calls memcmp(x, x, size in bits) at
     * 0x3290DC (0x80) and 0x3290F8 (0xE8), which is what the compiler makes of a discarded read
     * of a volatile array. */
    D_003D13D0;
    D_003D13E0;
    func_00330E70(Obj3290_TrampViaA1_0033F130_90A0, 0);
    cvFsAddDev(D_00451F30, mfCiGetInterface, 0);
    func_00330E70(Obj3290_TrampViaA1_0033F130_90A0, 0);
    cvFsAddDev(D_00451F38, dvCiGetInterface, 0);
    cvFsSetDefDev(D_00451F38);
    if (cfg != 0) {
        dvCiSetRdMode(cfg->unk08, cfg->unk0C, cfg->unk10, cfg->unk04);
        dvCiSetRootDir(cfg->rootDir);
    } else {
        dvCiSetRdMode(0, 0, 0, 0);
        dvCiSetRootDir(0);
    }
}

/* ADXPS2_LoadFcacheDvd: 0x5C B, branched call: lw args from *a0, jal dvCiLoadFcache */

/* func_00329438: 0x58 B, wraps NoOp_33E6A8 + adxt_Create + NoOp_33E6B0 */
__attribute__((section(".text.func_00329438")))
AdxPly *func_00329438(int maxnch, char *work, int size) {
    AdxPly *r;
    NoOp_33E6A8();
    r = adxt_Create(maxnch, work, size);
    NoOp_33E6B0();
    return r;
}

/* func_003297A8: 0x48 B, wraps NoOp_33E6A8 + adxt_Create3D + NoOp_33E6B0 */
__attribute__((section(".text.func_003297A8")))
AdxPly *func_003297A8(char *work, int size) {
    AdxPly *r;
    NoOp_33E6A8();
    r = adxt_Create3D(work, size);
    NoOp_33E6B0();
    return r;
}

/* adxt_Create3D: 0x54 B, call adxt_Create then ADXT_AttachDolbyProLogicII if result non-null */
__attribute__((section(".text.adxt_Create3D")))
AdxPly *adxt_Create3D(char *work, int size) {
    AdxPly *adxt = adxt_Create(2, work + 0x400, size - 0x400);
    if (adxt != 0) {
        /* (int): the encoder's work area, passed as an address */
        ADXT_AttachDolbyProLogicII(adxt, (int)work, 0x400);
        return adxt;
    }
    return adxt;
}

/* ────────────────────────────────────────────────────────────────────────── */
/* Accessor byte-matches — 9 functions                                        */
/* ────────────────────────────────────────────────────────────────────────── */

/* Obj3290_Tramp_0033E678_9028: addiu sp,-0x10; sd ra; ld ra; j Forward33B658_33E678; addiu sp,+0x10 */
__attribute__((section(".text.Obj3290_Tramp_0033E678_9028")))
void Obj3290_Tramp_0033E678_9028(void) { Forward33B658_33E678(); }

/* Obj3290_Tramp_0033E690_9040: addiu sp,-0x10; sd ra; ld ra; j Forward33B670_33E690; addiu sp,+0x10 */
__attribute__((section(".text.Obj3290_Tramp_0033E690_9040")))
void Obj3290_Tramp_0033E690_9040(void) { Forward33B670_33E690(); }

/* Obj3290_Tramp_0033BF18_9058: addiu sp,-0x10; sd ra; ld ra; j SVM_TestAndSet; addiu sp,+0x10 */
__attribute__((section(".text.Obj3290_Tramp_0033BF18_9058")))
void Obj3290_Tramp_0033BF18_9058(void) { SVM_TestAndSet(); }

/* Obj3290_Tramp_0033E6A8_9070: addiu sp,-0x10; sd ra; ld ra; j NoOp_33E6A8; addiu sp,+0x10 */
__attribute__((section(".text.Obj3290_Tramp_0033E6A8_9070")))
void Obj3290_Tramp_0033E6A8_9070(void) { NoOp_33E6A8(); }

/* Obj3290_Tramp_0033E6B0_9088: addiu sp,-0x10; sd ra; ld ra; j NoOp_33E6B0; addiu sp,+0x10 */
__attribute__((section(".text.Obj3290_Tramp_0033E6B0_9088")))
void Obj3290_Tramp_0033E6B0_9088(void) { NoOp_33E6B0(); }

/* Obj3290_TrampViaA1_0033F130_90A0: addiu sp,-0x10; daddu $a0,$a1,$zero; sd ra; ld ra;
 *               j func_0033F130; addiu sp,+0x10
 * Routes second argument ($a1) to func_0033F130 as first argument ($a0). */
__attribute__((section(".text.Obj3290_TrampViaA1_0033F130_90A0")))
void Obj3290_TrampViaA1_0033F130_90A0(void *a0, void *a1) { func_0033F130(a1); }

/* Obj3290_SetGlobal_D003D1400: lui $v0,%hi(D_003D1400); jr $ra; sw $a0,%lo(D_003D1400)($v0)
 * 3-insn setter: stores word $a0 to global D_003D1400 (sw in delay slot). */
__attribute__((section(".text.Obj3290_SetGlobal_D003D1400")))
void Obj3290_SetGlobal_D003D1400(int a0) { D_003D1400 = a0; }

/* Obj3290_Tramp_003313F0_9278: addiu sp,-0x10; sd ra; ld ra; j Obj0000_Set_D_003D8488_3313F0; addiu sp,+0x10 */
__attribute__((section(".text.Obj3290_Tramp_003313F0_9278")))
void Obj3290_Tramp_003313F0_9278(void) { Obj0000_Set_D_003D8488_3313F0(); }

/* Obj3290_Tramp_003313E0_9298: addiu sp,-0x10; sd ra; ld ra; j GetD003D848C_3313E0; addiu sp,+0x10 */
__attribute__((section(".text.Obj3290_Tramp_003313E0_9298")))
void Obj3290_Tramp_003313E0_9298(void) { GetD003D848C_3313E0(); }
