#include "godhand/adxfObj.h"
#include "godhand/criSj.h"

extern void adxf_ExecOne(void *);

__attribute__((section(".text.func_003241F8")))
void func_003241F8(void)
{
    AdxfObj *entry;
    int remaining;
    Forward33B658_33E678();
    entry = D_003EAEC8;
    for (remaining = ADXFOBJ_NUM - 1; remaining >= 0; remaining--) {
        if (entry->used == ADXFOBJ_STATE_USED)
            adxf_ExecOne(entry);
        entry++;
    }
    Forward33B670_33E690();
}
