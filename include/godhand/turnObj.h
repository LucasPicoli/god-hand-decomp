/* include/godhand/turnObj.h - a controller that keeps an angle and steers a target object with it
 * (TurnObj_addAngleClamped 0x1E9028, cObj_setFloatAndVec 0x1E8F78).
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_TURNOBJ_H
#define GODHAND_TURNOBJ_H

#include "godhand/objScroll.h"

typedef struct TurnObj {
    objScroll *target;                  /* 0x00 the type is our guess: cObj_setFloatAndVec sets
                                         * 0x340, then bit 3 at 0x350 (0x1E8FB0, 0x1E8FC8), as
                                         * objScroll_init does (003187d8.c) */
    char unk04[0xB4];
    float angle;                        /* 0xB8 the last value stored, also the x of
                                         * target->startRot */
} TurnObj;

/* The target's rot.x (0x1E9080) in degrees, 0 to 360, plus 0.01; 0 without a target. */
float func_001E9078(TurnObj *self);
/* Store x as the angle and as the target's turn about X; nothing without a target. */
void cObj_setFloatAndVec(TurnObj *self, float x);
/* Add step to the angle, up to limit, and apply it. */
void TurnObj_addAngleClamped(TurnObj *self, float step, float limit);

#endif
