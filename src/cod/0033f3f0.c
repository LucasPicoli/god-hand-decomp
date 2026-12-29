/* cygnus-2.96 matched TU. */
#include "godhand/adxfObj.h"
#include "godhand/adxf.h"
#include "godhand/criStm.h"          /* memset (func_003A52F0) */
#include "godhand/globals.h"

/* 0x33F3F0, 216 bytes, ADXF: reference-counted init. Every call sets the build banner pointer;
 * the first call also resets the file and partition tables. It is
 * ADXF_Init in recvx-decomp and 3s-decomp (adx_fini.c), which only read the pointer; retail stores
 * it (0x33F418). */
__attribute__((section(".text.func_0033F3F0")))
void func_0033F3F0(void)
{
    D_007588F0 = D_00456940;
    if (D_003EAEC0 == 0) {
        func_003A52F0(D_003EAEC8, 0, 0x440);
        func_003A52F0(D_003EB308, 0, 0x400);
        func_003A52F0(D_003EB710, 0xFF, 0x100);
        func_003A52F0(D_003EB810, 0, 0x20);
        D_003EB830 = 0;
        D_003EB708 = 0;
        D_003EB834 = 0;
        D_003EB838 = 0;
        D_003EB83C = -1;
        D_003EB840 = 1;
    }
    D_003EAEC0++;
}
