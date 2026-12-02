#include "godhand/cIDManager.h"
extern int cIDBase_release(void *);

__attribute__((section(".text.func_001D4F48")))
void func_001D4F48(char *self)
{
    cIDManager *mgr;
    cIDBase_release(self + 0x10);
    mgr = *D_003C2384;
    mgr->pair[0x13].tex = 0;
    mgr->pair[0x13].data = 0;
}
