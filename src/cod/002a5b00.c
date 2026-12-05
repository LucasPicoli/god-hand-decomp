#include "godhand/cGame.h"

/* Clear the game state and the three bytes after it (store-rotation order). */

__attribute__((section(".text.func_002A5B00")))
void func_002A5B00(cGame *self) { self->state = 0; self->unk001[0] = 0; self->unk001[1] = 0; self->unk001[2] = 0; }
