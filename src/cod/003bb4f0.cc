/* sn-2.95.3-136 matched TU. */
/* 0x3BB4F0, 1164 bytes, libstdc++ of EGCS (SGI STL 3.11): vector<string>::_M_insert_aux
 * (stl_vector.h): insert x at position, growing the storage when full. The templates are in
 * stlString.h. */
#include "godhand/fileBrowser.h"

extern "C" {
__attribute__((section(".text.func_003BB4F0")))
void func_003BB4F0(Vector<BasicString> *self, BasicString *position, const BasicString &x)
{
    self->insert_aux(position, x);
}
}
