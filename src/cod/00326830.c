/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/adxsjd.h"

extern void adxsjd_clear(AdxSjd *sjd);
extern void (*D_003EADB8)(void *, void *);
extern char D_003EADC0[];

/* clone */


__attribute__((section(".text.ADXSJD_Start")))
void ADXSJD_Start(AdxSjd *sjd) {
    adxsjd_clear(sjd);
    sjd->unk01 = 1;
}

/* clone */





__attribute__((section(".text.func_0033F0F0")))
void func_0033F0F0(void) {
    func_003A52F0(D_003EADC0, 0, 0x100);
    D_003EADB8 = 0;
    D_003EADBC = 0;
}
