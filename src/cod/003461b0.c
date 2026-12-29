/* cygnus-2.96: MWSFPLY_RecordFname, copy a file name into the handle's name buffer, truncating
 * (with an error) when it is longer than the buffer. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"

extern unsigned int strlen(const char *s);
extern void func_003A5DA0(char *dst, const char *src, int n);
extern char *func_003A57C4(char *dst, const char *src);

__attribute__((section(".text.MWSFPLY_RecordFname")))
void MWSFPLY_RecordFname(MwsfdHn *mw, const char *fname)
{
    if (mw->fnameSize < (int)strlen(fname)) {
        MWSFSVM_Error(&D_00458147[1]);
        func_003A5DA0(mw->fname, fname, mw->fnameSize);
    } else {
        func_003A57C4(mw->fname, fname);
    }
}
