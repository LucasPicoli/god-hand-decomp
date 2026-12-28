/* cygnus-2.96 matched TU. */
#include "godhand/adxbObj.h"
#include "godhand/adxsjd.h"

extern void Forward33B658_3403C8(void);
extern void Forward33B670_3403E0(void);
extern void func_00335CD8(int a0);
extern void LSC_Destroy(void *a0);
extern void func_00335CE0(void);

__attribute__((section(".text.ADXSJD_TermSupply")))
void ADXSJD_TermSupply(void *obj) {
    AdxSjd *sjd = obj;

    func_0033C4E8(sjd->adxb);
    func_0033C290(sjd->adxb);
}

__attribute__((section(".text.PL2ENC_Reset")))
void PL2ENC_Reset(void *enc) {
    Forward33B658_3403C8();
    pl2enc_Reset(enc);
    Forward33B670_3403E0();
}

__attribute__((section(".text.func_00335500")))
void func_00335500(void *a0) {
    func_00335CD8((int)a0);
    LSC_Destroy(a0);
    func_00335CE0();
}
