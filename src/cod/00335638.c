/* cygnus-2.96 matched TU. */
#include "godhand/lsc.h"

extern void func_00335CD8(void);
extern void func_00335CE0(void);

/* LSC_EntryFileRange between the library's lock and unlock calls. */
__attribute__((section(".text.func_00335638")))
int func_00335638(LSC_OBJ *lsc, char *fname, void *dir, int ofst, int fsct)
{
    int sid;
    func_00335CD8();
    sid = LSC_EntryFileRange(lsc, fname, dir, ofst, fsct);
    func_00335CE0();
    return sid;
}
