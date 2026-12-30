/* include/godhand/turnObj.h - a controller that keeps an angle and steers a target object with it
 * (TurnObj_addAngleClamped 0x1E9028, cObj_setFloatAndVec 0x1E8F78).
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_TURNOBJ_H
#define GODHAND_TURNOBJ_H

#include "godhand/cVec.h"

/* The object a controller steers: a vector at 0x340. */
typedef struct SteerTarget {
    char unk000[0x340];
    cVec dir;                           /* 0x340 */
} SteerTarget;

typedef struct TurnObj {
    SteerTarget *target;                /* 0x00 */
    char unk04[0xB4];
    float angle;                        /* 0xB8 the last value stored, also the x of target->dir */
} TurnObj;

#endif
