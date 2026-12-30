#include "godhand/cScenario.h"

extern void ForwardEntityAndExit_2C2368(char *a0);

__attribute__((section(".text.func_002C2330")))
int func_002C2330(void *p)
{
    cScenario_taskExec(
        D_003C2F84, (void *)ForwardEntityAndExit_2C2368, p, 1);
    return 1;
}
