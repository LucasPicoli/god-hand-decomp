/* Trivial field setter (store-rotation order). */
#include "godhand/cWorldTime.h"

__attribute__((section(".text.func_002D9D48")))
void func_002D9D48(cWorldTime *self, int ticks) { self->stageTime = ticks; }
