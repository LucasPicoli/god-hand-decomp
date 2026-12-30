/* include/godhand/pl00Step.h - two calls in the player's per-frame action steps.
 *
 * Many units still declare these themselves with other parameter types, so they aren't in
 * pl00.h. */
#ifndef GODHAND_PL00STEP_H
#define GODHAND_PL00STEP_H

struct pl00;

/* Calls the virtual at 0x214 of the player a0 and passes f12 on. */
void InvokeVirtualAtField214AndForward_124E68(char *a0, float f12);
/* Set up the player's attack volumes. */
void func_0010A438(struct pl00 *self);

#endif
