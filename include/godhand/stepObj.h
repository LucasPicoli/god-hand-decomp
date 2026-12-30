/* include/godhand/stepObj.h - ScriptStepObj, the object of one script step.
 *
 * func_002B2438 runs one of its step functions, picked by the byte at 0x0C, then counts hold
 * down. The names are ours.
 */
#ifndef GODHAND_STEPOBJ_H
#define GODHAND_STEPOBJ_H

#include "godhand/cMessCommon.h"

typedef struct ScriptStepObj {
    char unk00[0xC];
    unsigned char mode;                 /* 0x0C which step function runs */
    unsigned char state;                /* 0x0D */
    unsigned char sub;                  /* 0x0E */
    unsigned char unk0F;                /* 0x0F */
    char unk10[4];
    int flags;                          /* 0x14 */
    char unk18[0x16];
    unsigned short hold;                /* 0x2E frames left, counted down by func_002B2438 */
    char unk30[4];
    int wait;                           /* 0x34 */
    char unk38[0x68 - 0x38];
    int timer;                          /* 0x68 */
    float rate;                         /* 0x6C */
    char unk70[0x8C - 0x70];
    ScriptCmd *cmd;                     /* 0x8C the script command being run */
    int cmdTime;                        /* 0x90 */
    char unk94[0xB2 - 0x94];
    unsigned char count;                /* 0xB2 */
} ScriptStepObj;

extern int D_003C2550;                  /* calls counted by func_002B3D70 */

/* Add the command's ticks to *time and move *cmd to the next command; run isn't read. */
void func_002B4768(void *run, int *time, ScriptCmd **cmd);
/* The step that counts the timer down (002b3240.c). */
void StepObj_stepTimer(ScriptStepObj *self);
/* A wait step (002b3d70.c). */
void func_002B3D70(ScriptStepObj *self);

#endif
