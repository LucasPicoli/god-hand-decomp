/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/cloth.h"
#include "godhand/globals.h"
#include "godhand/pl00.h"

extern int D_0041DCC8[];
extern void __builtin_delete(void);
extern void pl00_reset(void);

__attribute__((section(".text.InitPtrField80AndForward_144AD0")))
void InitPtrField80AndForward_144AD0(void *a0, int a1) {
    *(int **)((char *)a0 + 0x80) = D_0041DCC8;
    if (a1 & 1) {
        __builtin_delete();
    }
}

__attribute__((section(".text.ResetGlobalStateFields_107DE0")))
void ResetGlobalStateFields_107DE0(int a0, int a1) {
    if (a1 == 0xFFFF) {
        if (a0 != 0) {
            /* cVec_set4 here: 15 for 14 instructions */
            D_004615F0.x = 0.0f;
            D_004615F0.y = 0.0f;
            D_004615F0.z = 0.0f;
            D_004615F0.w = 1.0f;
        }
    }
}

__attribute__((section(".text.StoreVec3Field_12CDF0")))
void StoreVec3Field_12CDF0(pl00 *self, const cVec *carry) {
    cVec_copy3(&self->clothCarry, carry);
}
