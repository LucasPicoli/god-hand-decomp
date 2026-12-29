/* include/godhand/padWork.h - the controller work (classPAD_WORK). */
#ifndef GODHAND_PADWORK_H
#define GODHAND_PADWORK_H

/* The pad work object. */
extern unsigned char D_005E8140[];

#define PAD_WORK_VIBRATION  0x4B8       /* byte: pad vibration on (the options setting, 1 by default) */

/* Stop key input: sets D_00747A78 bit 0x2000000 and clears the pad state (0028e580.c). */
void KeyStop(void);
/* Stop every actuator entry (00156488.c). */
void classPAD_WORK_Pad_act_all_stop(void *self);

#endif
