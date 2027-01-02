#include "godhand/cCoreSave.h"

extern int func_003069A8(int data, unsigned int index, int *out);

__attribute__((section(".text.func_00306A08")))
int func_00306A08(char *data, unsigned int index, int *out)
{
    *out = 0;
    data = data + *(int *)(data + 0xC);
    if (index >= *(unsigned int *)(data + 4))
        return 0;
    index = func_003069A8((int)data, index, out);
    return index;
}
