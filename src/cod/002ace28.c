/* sn-2.95.3-136 matched TU. */
#include "godhand/eh.h"
#include "godhand/cIDManager.h"
#include "godhand/heapArena.h"

/* __get_eh_info: the address of the current thread's exception info. */
__attribute__((section(".text.__get_eh_info")))
cp_eh_info **__get_eh_info(void) {
    return &(*get_eh_context)()->info;
}

__attribute__((section(".text.cIDManager_getTexAddr_2ACE28")))
void *cIDManager_getTexAddr_2ACE28(cIDManager *self, unsigned int idx) {
    return cIDManager_getTexAddr(self, 1, idx);
}

__attribute__((section(".text.func_0030F550")))
void *func_0030F550(unsigned int size) {
    return _MemoryAlloc(size, 0x10, D_003C3CF0);
}
