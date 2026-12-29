/* include/godhand/cEm00Fn.h - functions the enemy (cEm00) moves call.
 *
 * cEm00.h holds the record. Some units that include cEm00.h still declare several of these
 * themselves as taking void *, so the prototypes are not in it. */
#ifndef GODHAND_CEM00FN_H
#define GODHAND_CEM00FN_H

#include "godhand/cEm00.h"

/* Nonzero makes func_00274FE8 and func_0024F638 leave the next state alone. */
int cEm00_startHitUnitAim(cEm00 *self);
/* Nonzero sends func_00274FE8 to the counter phase (assembly). */
int func_00274150(cEm00 *self);
/* 1 while the enemy's unk17CC is above 0. */
int func_0026F1D8(void *self);
/* Choose the enemy's next state. */
void func_00274FE8(cEm00 *self);
/* Wall check for an enemy on the move: 0 no hit, 1 or 2 when it changed the state. */
unsigned int func_00271EB0(cEm00 *self);
/* Start effect 0xB at the point func_00271518 gives for the object. */
void func_002717D0(void *self);
/* func_0024F638 rolls unk17C3 when this is nonzero. */
int func_002740D8(char *self);
/* Set a phase-5 state on obj by mode. */
void func_0027DB20(cGameObj *obj, unsigned int mode);
void func_00271298(char *self);
/* Create an object of kind at self's position; 0 for a kind it doesn't make or on failure. */
char *func_0026AA30(char *self, int kind);
/* Hand obj, of kind id, to self (assembly). */
void func_0026B240(cEm00 *self, void *obj, int id, int arg);
/* Copy pos into the vector at self + 0x1660. */
void func_0026E7A8(char *self, float *pos);

/* Set the enemy's timing values for the game level; a1 goes to unk16DC (0026ee40.c). */
void func_0026EE40(cEm00 *self, int a1, int a2);

#endif /* GODHAND_CEM00FN_H */
