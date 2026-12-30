/* include/godhand/pl00Step.h - two calls in the player's per-frame action steps. */
#ifndef GODHAND_PL00STEP_H
#define GODHAND_PL00STEP_H

struct pl00;

/* Turn the player toward the object it holds (pl00.held) by at most maxTurn; nothing when it
 * holds none (00124e68.c). */
void InvokeVirtualAtField214AndForward_124E68(struct pl00 *self, float maxTurn);
/* Set up the player's attack volumes. */
void func_0010A438(struct pl00 *self);

#endif
