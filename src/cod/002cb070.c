/* Clears hit, hitSet and the word at 0x28 of the sound manager (store-rotation order). */
#include "godhand/cSnd.h"

__attribute__((section(".text.func_002CB070")))
void func_002CB070(cSnd *self) { self->hit = 0; self->hitSet = 0; self->unk28 = 0; }
