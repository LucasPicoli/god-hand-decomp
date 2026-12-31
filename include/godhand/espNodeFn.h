/* include/godhand/espNodeFn.h - effect node functions that many units still declare for
 * themselves with their own node types. */
#ifndef GODHAND_ESPNODEFN_H
#define GODHAND_ESPNODEFN_H

/* A new effect node of kind espNo, 0 when none is free. */
void *func_002FAB88(int espNo);
/* A free particle of kind a0, 0 when none is free (0x2FAA88). Retail is
 * PullEsp(eEspId); eEspId is not declared in include/, so the prototype keeps int. */
void *PullEsp(int a0);
/* The update every effect node runs first. */
void func_002FBED0(void *self);
/* Release the node. */
void UpdateObjByIndexedOp_2FBE50(void *self);

#endif
