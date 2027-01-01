/* ee-2.9-991111 matched TU. */
#include "godhand/eetypes.h"
#include "godhand/sync.h"
#include "godhand/timerCounter.h"

/* Status bits: interrupts enabled, error level, exception level. */
#define ST_EIE 0x10000
#define ST_ERL 4
#define ST_EXL 2

/* Write value to timer 2's register at reg with interrupts off and ERL set, then
 * return to the caller through eret, which clears ERL. */
__attribute__((section(".text.SetT2")))
void SetT2(unsigned int reg, int value)
{
    u_int eie;
    u_int status;

    GH_MFC0_STATUS(eie);
    eie &= ST_EIE;
    if (eie) {
        do {
            GH_DI_MFC0_STATUS(status);
        } while (status & ST_EIE);
    }
    GH_MFC0_STATUS(status);
    GH_SYNC_P();
    status |= ST_ERL | ST_EXL;
    status ^= ST_EXL;
    GH_MTC0_STATUS(status | eie);
    GH_SYNC_P();
    *(u_int *)reg = value;              /* reg is the register's address */
    GH_MTC0_ERROREPC_RA();
    GH_SYNC_P();
    GH_ERET();
}
