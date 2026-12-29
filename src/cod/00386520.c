/* sn-2.95.3-136 matched TU. */
/* 0x386520, file browser: go into a folder of the current path. */
#include "godhand/fileBrowser.h"
#include "godhand/StdStringInl.h"

__attribute__((section(".text.func_00386520")))
void func_00386520(FileBrowser *self, const char *name)
{
    StdString_assign(&self->prevPath, &self->path);
    StdString_append(&self->path, name);
    StdString_append(&self->path, D_0045D018);
}
