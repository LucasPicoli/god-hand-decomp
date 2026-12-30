/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/criFs.h"
#include "godhand/MemFile.h"

extern void mfci_reset_hn(MemFileReader *hn);

__attribute__((section(".text.mfCiOpen")))
MemFileReader *mfCiOpen(const char *fname, int a1, int a2)
{
    MemFileReader *hn;
    if (fname == 0) {
        func_00336330((void *)fname, D_00455090);
        return 0;
    }
    if (a2 != 0) {
        func_00336330(0, D_004550B8);
        return 0;
    }
    hn = mfci_alloc();
    if (hn == 0) {
        func_00336330(0, D_004550E0);
        return 0;
    }
    func_003A57C4(hn->fname, fname);
    mfci_reset_hn(hn);
    return hn;
}
