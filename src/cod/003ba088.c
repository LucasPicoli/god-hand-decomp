/* cygnus-2.96 */
#include "godhand/CriServer.h"
#include "godhand/globals.h"
#include "godhand/ac3Hdr.h"

__attribute__((section(".text.AC3CNV_TermSupply")))
void AC3CNV_TermSupply(char *self)
{
    if (self == 0) {
        func_003B9DE0(D_00460928);
        return;
    }
    /* (Ac3CnvWork *): the prototype in CriServer.h takes a char * */
    ((Ac3CnvWork *)self)->termSupply = 1;
}
