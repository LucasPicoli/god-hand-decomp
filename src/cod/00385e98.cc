/* sn-2.95.3-136 matched TU. */
/* 0x385E98, 1312 bytes, file browser: rebuilds the list of entries for the current path (".." when
 * the path has a parent, then what func_00386700 adds: the folders, then the files of each
 * extension). Returns 1 as soon as one of those reads fails. */
#include "godhand/fileBrowser.h"

extern "C" {
__attribute__((section(".text.func_00385E98")))
int func_00385E98(FileBrowser *self)
{
    FileEntry entry;

    if (self->entries.size() != 0)
        self->entries.clear();
    if (StdString_pathDepth(&self->path) != 0) {
        entry.name = D_0045D000;
        entry.isDir = 1;
        self->entries.push_back(entry);
    }
    if (func_00386700(self, self->path.c_str(), 0))
        return 1;
    for (unsigned char i = 0; i < self->exts.size(); i++) {
        if (func_00386700(self, self->path.c_str(), self->exts[i].c_str()))
            return 1;
    }
    return 0;
}
}
