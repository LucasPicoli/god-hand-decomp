#include "godhand/IopXfer.h"

extern void Forward33B658_3389F8(void);
extern void DTX_ExecHndl(IopXfer *x);
extern void Forward33B670_338A10(void);

__attribute__((section(".text.func_00332778")))
void func_00332778(void)
{
    IopXfer *entry;
    int remaining;
    Forward33B658_3389F8();
    entry = D_003D84C0;
    for (remaining = 15; remaining >= 0; remaining--) {
        if (entry->used == 1)
            DTX_ExecHndl(entry);
        entry++;
    }
    Forward33B670_338A10();
}
