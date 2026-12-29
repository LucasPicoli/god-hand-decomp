/* cygnus-2.96 matched TU. */
#include "godhand/criAix.h"
#include "godhand/globals.h"

/* Needs c_flags_drop -f=-freorder-blocks (like 0032dd18.c / 0032b7.c):
   with the global flag the hn == 0 block is moved to the end. */
/* Set the level of track trno and pass base + track level to its handle. */
__attribute__((section(".text.aixp_SetTrackVol")))
void aixp_SetTrackVol(AixpHn *hn, int trno, int level) {
    if (hn == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452FB0);
        return;
    }
    if (trno > AIXP_TRNO_MAX) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452FD8);
        return;
    }
    hn->trackLevel[trno] = level;
    aixp_set_hardware_vol(hn, trno, hn->baseLevel + level);
}
