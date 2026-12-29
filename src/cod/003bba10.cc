/* sn-2.95.3-136 matched TU. */
/* 0x3BBA10, 1200 bytes, libstdc++ of EGCS (SGI STL 3.11): vector<FileEntry>::_M_insert_aux
 * (stl_vector.h) for the file browser's rows: insert x at position, growing the storage when full.
 * The templates are in stlString.h. */
#include "godhand/fileBrowser.h"

extern "C" {
__attribute__((section(".text.func_003BBA10")))
void func_003BBA10(Vector<FileEntry> *self, FileEntry *position, const FileEntry &x)
{
    self->insert_aux(position, x);
}
}
