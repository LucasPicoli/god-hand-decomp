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
int func_002740D8(cEm00 *self);
/* Set a phase-5 state on obj by mode. */
void func_0027DB20(cGameObj *obj, unsigned int mode);
void func_00271298(cEm00 *self);
/* Create an object of kind at self's position; 0 for a kind it doesn't make or on failure. */
char *func_0026AA30(cEm00 *self, int kind);
/* Hand obj, of kind id, to self (assembly). */
void func_0026B240(cEm00 *self, void *obj, int id, int arg);
/* Set keepPos to pos. */
void func_0026E7A8(cEm00 *self, const cVec *pos);

/* Pin the resource entries the enemy's number needs in the data manager. */
void func_00207EE0(void *self);
/* Load the enemy's data for its number; 0 when it fails. */
int func_00208268(void *self);
/* Make and set up the cloth pendulum records of the enemies that have cloth. */
void func_00271410(char *self);
/* Set the object's alpha mode. */
void cEm00_setAlphaMode(void *self, char mode);
void cEm00_setNoLost(cEm00 *self);
void func_0026EB00(char *self);
/* While in action 0x211, create the child object 0x3B8 and keep it at 0x730. */
void Spawner_spawnChild(char *self);
/* Each hands companion object obj to its parent enemy and attaches it to part idx. */
void cEm12_SetParent(char *obj, char *parent, int idx);
void cEm53_SetParent(char *obj, char *parent, int idx);
void cEm57_SetParent(char *obj, char *parent, int idx);
void func_00283BE8(char *obj, char *parent, int idx);
void func_002844C0(char *obj, char *parent, int idx);
/* As above, with the offset va and rotation vb. */
void func_0027D1D0(char *obj, char *parent, int idx, float *va, float *vb);
void func_0027E6B8(char *obj, char *parent, int idx, float *va, float *vb);
void func_00280BE0(char *obj, char *parent, int idx, float *va, float *vb);
void func_00282F40(char *obj, char *parent, int idx, float *va, float *vb);
/* Set the byte at 0x15B0 of obj to 1. */
void func_002831A0(void *obj);
/* Set the enemy's timing values for the game level; a1 goes to unk16DC (0026ee40.c). */
void func_0026EE40(cEm00 *self, int a1, int a2);

#endif /* GODHAND_CEM00FN_H */
