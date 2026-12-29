/* include/godhand/pl00Fn.h - player (pl00) functions more than one unit calls.
 *
 * Many units still declare these themselves, some with another return or parameter type, so
 * they aren't in pl00.h. */
#ifndef GODHAND_PL00FN_H
#define GODHAND_PL00FN_H

/* Reset the camera for the player a0. With a2 bit 0 clear, only when unk15F4 bit 1 is set, which
 * it clears. a1 isn't read. */
void pl00_clearMotionCam(void *a0, int a1, int a2);
/* Make the weapon at 0x698 of the player a0 fall, if there is one, and clear the pointer. */
void CallWithAndClearField698_12AC28(void *a0);
/* Make the object at 0x6A0 of the player a0 fall, if there is one, and clear the pointer. */
void func_0012B928(void *a0);
/* Set up the parts camera for the player a0. The definition takes a type local to its unit. */
void func_00124EC0(void *a0);
/* Take a1, scaled by game level and difficulty, off the hp of the player a0; returns the hp. */
short func_0012C0F8(void *a0, int a1);
/* Pad vibration of kind a1. a0 isn't read. */
void func_0012C348(void *a0, unsigned int a1);
/* End the player a0's action button unit and stop its two sounds. */
void func_00126770(void *a0);

#endif
