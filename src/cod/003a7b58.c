#include "godhand/globals.h"
#include "godhand/newlibStdlib.h"
#include "godhand/newlibStdio.h"
extern int func_003AE188(int, int, ...);

__attribute__((section(".text.__assert")))
void __assert(int a0, int a1, int a2)
{
    func_003AE188(
        *(int *)((char *)D_003FA62C + 0xC), (int)D_0045F5C0, a2, a0, a1);
    func_003A7B48();
}
