/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"

__attribute__((section(".text.func_0033C520")))
int func_0033C520(void) {
    D_003E9D3C++;
    return 0;
}

__attribute__((section(".text.MWSFTAG_InitTagInf")))
void MWSFTAG_InitTagInf(MwsfdHn *mw) {
    SjTagRec *rec = &mw->ainf;

    rec->set = 0;
    rec->ck.data = 0;
    rec->ck.len = 0;
    mw->ainfNo = -1;
}
