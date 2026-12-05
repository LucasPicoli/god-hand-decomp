/* cOm71_SetMotionRun: start motion table entry 0x14 (mode 5), running through
 * entry 0x18 unless D_00747A50 is 0x305.  sn-2.95.3-136. */

extern unsigned short D_00747A50;
#include "godhand/motion.h"
#include "godhand/cOm71.h"

__attribute__((section(".text.cOm71_SetMotionRun")))
void cOm71_SetMotionRun(cOm71 *self) {
    char *v0;
    if (D_00747A50 == 0x305) {
        v0 = self->base.pack;
        func_002A8578(self, (char *)(*(int *)(v0 + 0x14) + (int)v0), 0, 0x5, 0.0f, 0, 0);
    } else {
        v0 = self->base.pack;
        func_002A8578(self, (char *)(*(int *)(v0 + 0x14) + (int)v0),
                      (char *)(*(int *)(v0 + 0x18) + (int)v0), 0x5, 0.0f, 0, 0);
    }
}
