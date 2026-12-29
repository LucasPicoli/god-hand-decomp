/* cygnus-2.96 matched TU — CRI ADX middleware (libadxe).
   Source recovered from recvx-decomp (CC0) and re-matched under ee-gcc 2.96. */
#include "godhand/newlibString.h"
#include "godhand/adxPly.h"

extern void Forward33B658_33E678(void);            /* ADXCRS_Lock  */
extern void Forward33B670_33E690(void);            /* ADXCRS_Unlock */

__attribute__((section(".text.ADXAMP_Destroy")))
void ADXAMP_Destroy(AdxAmp *amp) {
    if (amp != 0) {
        Forward33B658_33E678();
        func_003A52F0(amp, 0, sizeof(AdxAmp));
        Forward33B670_33E690();
    }
}
