/* sn-2.95.3-136 matched TU. */

#include "godhand/fileBrowser.h"

__attribute__((section(".text.func_003BB980")))
FileEntry *func_003BB980(FileEntry *first, FileEntry *last, FileEntry *result, int falseType)
{
    FileEntry *cur = result;

    for (; first != last; ++first, ++cur) {
        if (cur != 0) {
            char *dat = first->name.dat;
            /* the header sits right before the characters */
            StdStringRep *r = (StdStringRep *)dat - 1;
            if (r->selfish) {
                dat = func_003BB058(r);
            } else {
                r->ref = r->ref + 1;
            }
            cur->name.dat = dat;
            cur->isDir = first->isDir;
        }
    }
    return cur;
}
