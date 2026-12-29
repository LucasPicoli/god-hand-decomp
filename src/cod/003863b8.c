/* sn-2.95.3-136 matched TU. */
/* 0x3863B8, 360 bytes, file browser: go to the parent folder: cut the path at its last '/' and
 * again after the one before. */
#include "godhand/fileBrowser.h"
#include "godhand/StdStringInl.h"

__attribute__((section(".text.func_003863B8")))
void func_003863B8(FileBrowser *self)
{
    unsigned int pos = func_003BBEC0(&self->path, '/', 0xFFFFFFFFU);

    if (pos != 0xFFFFFFFFU) {
        StdString_assign(&self->prevPath, &self->path);
        func_003BB178(&self->path, pos, 0xFFFFFFFFU, D_0045D010, strlen(D_0045D010));
        pos = func_003BBEC0(&self->path, '/', 0xFFFFFFFFU);
        if (pos != 0xFFFFFFFFU)
            func_003BB178(&self->path, pos + 1, 0xFFFFFFFFU, D_0045D010,
                          strlen(D_0045D010));
    }
}
