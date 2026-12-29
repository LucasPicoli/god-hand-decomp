/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/globals.h"
#include "godhand/mwsfd.h"
#include "godhand/newlibString.h"
#include "godhand/newlibStdio.h"

extern void Forward33B790_348C98(void *buf);

__attribute__((section(".text.MWSFSVM_Error")))
void MWSFSVM_Error(const char *fmt, ...) {
    func_003A52F0(D_00760C80, 0, 0x100);
    vsprintf((char *)D_00760C80, fmt, (char*)__builtin_next_arg(fmt) - 0x38);
    Forward33B790_348C98(D_00760C80);
}
