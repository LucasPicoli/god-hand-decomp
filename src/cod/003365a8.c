/* cygnus-2.96 matched TU. */
#include "godhand/MemFile.h"

__attribute__((section(".text.mfci_reset_hn")))
void mfci_reset_hn(MemFileReader *hn)
{
    int n;
    hn->sctSize = 0x800;
    n = mfCiGetFileSize(hn->fname);
    hn->fsize = n;
    hn->nsct = (n + hn->sctSize - 1) / hn->sctSize;
    hn->used = 1;
    hn->rdSct = 0;
    hn->rdBytes = 0;
    hn->stat = 0;
    hn->pos = 0;
}
