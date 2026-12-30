/* include/godhand/stepObj.h - the steps func_002B2438 runs on a message window (cMessageWin). */
#ifndef GODHAND_STEPOBJ_H
#define GODHAND_STEPOBJ_H

#include "godhand/cMessage.h"

extern int D_003C2550;                  /* calls counted by func_002B3D70 */

/* Add the command's ticks to *time and move *cmd to the next command; run isn't read. */
void func_002B4768(void *run, int *time, ScriptCmd **cmd);
/* The step that counts the timer down (002b3240.c). */
void StepObj_stepTimer(cMessageWin *self);
/* A wait step (002b3d70.c). */
void func_002B3D70(cMessageWin *self);

#endif
