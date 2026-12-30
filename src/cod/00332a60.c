#include "godhand/criFs.h"
#include "godhand/globals.h"
#include "godhand/iopReq.h"
#include "godhand/libcdvd.h"
extern int dvci_get_fstate(char *file, sceCdlFILE *st);
extern int dvci_conv_fname(char *file, char *dst);
extern int sceCdSync(int a0);
extern int dvCiCdSearchFile(sceCdlFILE *st, char *dst);

__attribute__((section(".text.dvCiIsExistFile")))
int dvCiIsExistFile(char *file)
{
    sceCdlFILE st;

    if (file == 0)
        return 0;
    dvci_get_fstate(file, &st);
    if (st.size == 0) {
        dvci_conv_fname(file, D_003D9C90);
        SRD_SetHistory(0x8100);
        sceCdSync(0);
        SRD_SetHistory(0x8101);
        if (dvCiCdSearchFile(&st, D_003D9C90) == 0)
            return 0;
    }
    return 1;
}
