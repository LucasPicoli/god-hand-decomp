/* cygnus-2.96 matched TU. */
#include "godhand/criStm.h"
#include "godhand/globals.h"

/* Warn about any sample width other than 16 bits, unless the pool was configured with no entries.
 * The int return stays without a value: as void, cygnus emits a `j` tail call where retail has `jal`. */
__attribute__((section(".text.PS2RNA_SetBitPerSmpl")))
int PS2RNA_SetBitPerSmpl(long handle, long bitsPerSample) {
    if ((D_003E0710 != CRISTM_POOL_CONFIGURED || D_003E0708 > 0) &&
        bitsPerSample != PS2RNA_BITS_PER_SAMPLE) {
        ADXPS2_PrintfErr(D_004557C8, bitsPerSample);
    }
}
