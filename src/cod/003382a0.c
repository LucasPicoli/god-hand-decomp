/* cygnus-2.96: PS2RNA_SetTransSw, sets the transfer group's pause request; any request other than 1
 * stops every transfer in the group. */
#include "godhand/ps2rna.h"

__attribute__((section(".text.PS2RNA_SetTransSw")))
void PS2RNA_SetTransSw(RnaObj *rna, int sw)
{
    signed char n = rna->nch;
    int i;

    if (D_003E0710 != 1 || D_003E0708 > 0) {
        rna->unk58 = sw;
        if (sw != 1) {
            for (i = 0; i < n; i++) {
                DTR_Stop(rna->dtr[i]);
                rna->unk59 = 1;
                rna->unk58 = 0;
            }
        }
    }
}
