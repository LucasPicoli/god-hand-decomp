/* include/godhand/padWork.h - the controller work (classPAD_WORK). */
#ifndef GODHAND_PADWORK_H
#define GODHAND_PADWORK_H

#include "godhand/PadRec.h"

/* One port's part of the pad work. */
typedef struct PadPortWork {
    unsigned char dma[0x100];           /* 0x000 scePadPortOpen's buffer (0031a718.c) */
    unsigned char data[0x20];           /* 0x100 what scePadRead fills (0031a808.c) */
    char unk120[0x380 - 0x120];
} PadPortWork;

/* The start of the pad work (classPAD_WORK): the two ports. */
typedef struct PadWork {
    PadPortWork port[2];                /* 0x000 */
} PadWork;

/* The pad update of one controller: buttons and their edges, stick axes, pressures, stick angles
 * and repeat bits into st. mode 0 reads a neutral pad, 2 port 1, else port 0, after
 * func_0031BDC8 when mode is 1. */
void func_0031B560(PadWork *work, PadSample *st, int mode);
/* Nonzero when the word at 0x154 (mode 1) or 0x4AC (mode 2) of the pad work is set; 0 for
 * another mode. */
int func_0031AF40(void *a0, int a1);
/* A stick byte (0x80 at rest) as a signed offset, 0 inside the dead zone of -63 to 63. */
int func_0031AF70(signed char raw);
/* While bit 0x20 of D_00747A78 is set, overwrite port 0's data with the next recorded sample. */
void func_0031BDC8(char *a0);

/* Mask the button words of out and put its sticks at rest (0031b410.c); ctx is not used. */
void func_0031B410(void *ctx, void *out);

/* The pad work object. */
extern unsigned char D_005E8140[];

/* Read the pad when the disc queue is idle (002be200.c). */
void func_002BE200(void *self);

#define PAD_WORK_VIBRATION  0x4B8       /* byte: pad vibration on (the options setting, 1 by default) */

/* Stop key input: sets D_00747A78 bit 0x2000000 and clears the pad state (0028e580.c). */
void KeyStop(void);
/* Start an actuator entry of the pad work o (001d0090.c). */
void classPAD_WORK_Pad_act_set(char *o, unsigned int v, unsigned int w);
/* Stop every actuator entry (00156488.c). */
void classPAD_WORK_Pad_act_all_stop(void *self);

#endif
