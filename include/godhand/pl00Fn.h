/* include/godhand/pl00Fn.h - player (pl00) functions more than one unit calls.
 *
 * Many units still declare some of these themselves, some with another return or
 * parameter type, so they aren't in pl00.h. */
#ifndef GODHAND_PL00FN_H
#define GODHAND_PL00FN_H

#include "godhand/cGameObj.h"
#include "godhand/cVecType.h"

struct pl00;
struct cEm00;
struct EmSlotObj;
struct cActionButtonEnt;

/* Put the player back to its first state (pl00_reset.c). */
void pl00_reset(void *pl);
/* Offer the player's random command list; returns the action button entry, or 0 when none is
 * free. */
struct cActionButtonEnt *func_00125048(struct pl00 *self);
/* The per-frame steps func_00108AB0 calls. */
void cEm00_updateSlotCooldown(struct EmSlotObj *self);
void func_00123460(void *arg);
void func_00109928(struct pl00 *self);
void DmgObj_stopDamageVolumes(struct pl00 *self);
void FxObj_updateStateEffect(struct pl00 *self);
void func_001236E8(void *arg);
void func_00123908(struct pl00 *self);
void func_00123160(struct pl00 *self);
/* Runs the grab move chosen at the catch prompt (0x125F38). */
void pl00_runPromptCommand(struct pl00 *self);
/* Switch volume id of the damage unit a0, and drop the link of a0 (the player here). */
void cDamageUnit_SetDamageCollActive_1FD610(char *a0, int id, int on);
void ClearLinkedTarget_12CC00(char *a0);
/* Reset the camera for the player a0. With a2 bit 0 clear, only when unk15F4 bit 1 is set, which
 * it clears. a1 isn't read. */
void pl00_clearMotionCam(void *a0, int a1, int a2);
/* Make the weapon at 0x698 of the player a0 fall, if there is one, and clear the pointer. */
void CallWithAndClearField698_12AC28(void *a0);
/* Make the object at 0x6A0 of the player a0 fall, if there is one, and clear the pointer. */
void func_0012B928(void *a0);
/* Set up the parts camera for the player a0. The definition takes a type local to its unit. */
void func_00124EC0(void *a0);
/* Show the action button prompt of command 0xB, called each frame while the player can press
 * it (001347e8.c). */
void func_002DB7A8(void);
/* Take a1, scaled by game level and difficulty, off the hp of the player a0; returns the hp. */
short func_0012C0F8(void *a0, int a1);
/* Pad vibration of kind a1. a0 isn't read. */
void func_0012C348(void *a0, unsigned int a1);
/* End the player a0's action button unit and stop its two sounds. */
void func_00126770(void *a0);
/* Put held at offset from self, turned by self's rot.y, and face them (001299f0.c). */
void func_001299F0(cGameObj *self, struct cEm00 *held, cVec *offset, int how, float turn);

#endif
