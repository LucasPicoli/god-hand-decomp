#include "godhand/globals.h"
#include "godhand/gameWork.h"
extern void MoveEmitter(void);
extern void MoveEsp(void);

__attribute__((section(".text.MoveEffect")))
void MoveEffect(void)
{
    D_00752D00 = *(volatile int *)0x10000800;
    D_003C3BB8 = 0;
    if (!(D_00747A78 & GAMEFLAG_EFFECT_OFF)) {
        MoveEmitter();
        MoveEsp();
        D_00741DC0 = 1.0f;
    }
    D_00752D00 -= *(volatile int *)0x10000800;
}
