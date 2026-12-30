/* TU: pl00_reset [player] - recovered method extracted to its own TU
   (sn-2.95.3-136 cc1 ICEs on this body inside the full pl00.c). */
/* pl00_reset — sn-2.95.3-136. Player reset: clears state bytes, rebuilds the
 * model (move/calcParts/IK/calcWorldParts), refreshes the held-object model,
 * fixes the 0x15F4 flag word, resets heat mode and clears 0x640. */

#include "godhand/motion.h"
#include "godhand/pl00.h"
#include "godhand/pl00Fn.h"
#include "godhand/cModelFn.h"
#include "godhand/player.h"
extern void func_001CF3A8(void *a0);
extern void cHeatSys_SetHeatMode(void *a0, int a1);

__attribute__((section(".text.pl00_reset")))
void pl00_reset(void *a0)
{
    pl00 *s0 = a0;
    int v0;

    pl00_clearMotionCam(s0, 0, 0);
    func_00126770(s0);
    v0 = *(int *)((char *)s0 + 0x304);
    s0->base.mode = 0;
    s0->base.phase = 0;
    s0->base.step = 0;
    s0->base.stepArg = 0;
    func_002A8578(s0, *(int *)(v0 + 0x28) + v0, *(int *)(v0 + 0x2C) + v0, 0, 0.0f, 0, 0);
    moveMotion(s0);
    cModel_calcParts((cModel *)s0); /* (cModel *): pl00 starts with cModel's fields */
    IK_InverseKinematics((char *)s0 + 0x448, s0);
    cModel_calcWorldParts((cModel *)s0); /* (cModel *): pl00 starts with cModel's fields */
    if (*(int *)((char *)s0 + 0x6A8) != 0) {
        func_001CF3A8(*(void **)((char *)s0 + 0x6A8));
        cModel_calcParts(*(void **)((char *)s0 + 0x6A8));
    }
    s0->unk15F4 = (s0->unk15F4 & ~0x10) | 0x20;
    cHeatSys_SetHeatMode(&D_005CB000, 0);
    *(int *)((char *)s0 + 0x640) = 0;
}
