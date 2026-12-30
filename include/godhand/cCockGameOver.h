/* include/godhand/cCockGameOver.h - cCockGameOver, a cockpit cIDBase display
 * with 11 entries and a second display at 0xD0 driven by five CustomIDWorks.
 *
 * The class name is retail's: the vtable D_0041DF60 holds func_0013D400 and
 * func_0013D540, and its type-info function (func_0013DF20) registers
 * "13cCockGameOver" with base "9cCockBase". The constructor stores the
 * vtable pointer at 0x80 (0x1416D4). The method and field names are ours.
 */
#ifndef GODHAND_CCOCKGAMEOVER_H
#define GODHAND_CCOCKGAMEOVER_H

#include "godhand/cIDBase.h"
#include "godhand/CustomIDWork.h"

#define COCKGAMEOVER_ENT_NUM  11
#define COCKGAMEOVER_CW_NUM   5

typedef struct cCockGameOver {
    cIDBaseObj base;                        /* 0x000 */
    char unk048[0x80 - sizeof(cIDBaseObj)];
    void *vtable;                           /* 0x080 */
    char unk084[0x90 - 0x84];
    unsigned char on;                       /* 0x090 */
    char unk091;
    unsigned short step;                    /* 0x092 func_0013D540's step (lhu at 0x13D590): 0
                                             * IconScreen_stepGrow, 1 func_0013D7B0, 2
                                             * IconScreen_waitChildDone; each counts it up */
    cIDBaseEnt *ent[COCKGAMEOVER_ENT_NUM];  /* 0x094 */
    char unk0C0[0xD0 - 0xC0];
    cIDBaseObj base2;                       /* 0x0D0 */
    char unk118[0x120 - 0x118];
    CustomIDWork cw[COCKGAMEOVER_CW_NUM];   /* 0x120 */
    signed char flashStep;                  /* 0x38C step of the intro flash
                                             * (cCockGameOver_flashIntro), 7 when done
                                             * (lb at 0x13DB80) */
    char unk38D[0x390 - 0x38D];
    int flashTimer;                         /* 0x390 frames left in the flash step */
    char unk394[0x3A0 - 0x394];
} cCockGameOver;                            /* 0x3A0: func_00141678 builds the next display at
                                             * +0x3A0 (addiu $s0, $s5, 0x3A0 at 0x1416F4) */

typedef char cCockGameOver_vtable_check[((int)&((cCockGameOver *)0)->vtable == 0x80) ? 1 : -1];
typedef char cCockGameOver_cw_check[((int)&((cCockGameOver *)0)->cw == 0x120) ? 1 : -1];
typedef char cCockGameOver_flash_check[((int)&((cCockGameOver *)0)->flashTimer == 0x390) ? 1 : -1];
typedef char cCockGameOver_size_check[sizeof(cCockGameOver) == 0x3A0 ? 1 : -1];

/* Restart the panel: go to step 0 and set up both displays' entries (0013d400.c). */
void func_0013D400(cCockGameOver *self);
/* One frame of the panel: run its step and move it (0013d540.c). */
void func_0013D540(cCockGameOver *self);
/* Draw the panel: the second display only while the save flag 0x04000000 is set (0013dae0.c). */
void func_0013DAE0(void *self);
/* Load both displays from id resource 1 (items 3 and 0x20) and go to step 0.
 * Slot 0x14 of D_0041DF60 (0x41DF74). */
void SetupFields10And14_13D3C0(cCockGameOver *self);
/* Step 0 of the game-over panel: grow ent[4]'s scale and spin until the scale
 * reaches 1.0, then show ent[7], ent[1] and ent[2] and go to step 1. */
void IconScreen_stepGrow(cCockGameOver *self);
/* Step 2: go on once ent[0]'s animation has finished (its flag 0x400). */
void IconScreen_waitChildDone(cCockGameOver *self);
/* Step 1 of the game-over panel: move the continue/quit choice with left and
 * right, commit it on OK, and show ent[8] once ent[1] is drawn and its jit[4]
 * counter reaches 0x10. */
void func_0013D7B0(cCockGameOver *self);
/* The intro flash of the second display's five CustomIDWorks, one step per
 * call while the save flag is set: 0 sets an 8-frame wait; 1 after it shows
 * cw[4] at 0x80 grey; 2 shows cw[0] and cw[2] and squashes cw[2]'s width to 0
 * over 20 frames; 3 after it fades cw[4] out and cw[1] in and waits 6 frames;
 * 4 after that pulses cw[1];
 * 5 waits for step to reach 2; 6 fades cw[3] in; 7 is done. */
void cCockGameOver_flashIntro(cCockGameOver *self);

#endif /* GODHAND_CCOCKGAMEOVER_H */
