/* func_00382850 / func_00383280: identical "any flag set" scans over a counted byte list. */

#include "godhand/menuCtl.h"

__attribute__((section(".text.func_00382850")))
int func_00382850(void *self, MenuSndInfo *list)
{
    int i;

    for (i = 0; i < list->track; i++) {
        if (list->mute[i + 1])
            return 1;
    }
    return 0;
}

__attribute__((section(".text.func_00383280")))
int func_00383280(void *self, MenuSndInfo *list)
{
    int i;

    for (i = 0; i < list->track; i++) {
        if (list->mute[i + 1])
            return 1;
    }
    return 0;
}
