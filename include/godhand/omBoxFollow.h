/* include/godhand/omBoxFollow.h - an object whose part follows the player inside a box.
 *
 * Type and field names are ours, from func_001947C8 (001947c8.c). */
#ifndef GODHAND_OMBOXFOLLOW_H
#define GODHAND_OMBOXFOLLOW_H

#include "godhand/cOmBase.h"

/* A cOm object whose part 1 slides after the player on x and z inside a box. */
typedef struct OmBoxFollow {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0xAF0 - sizeof(cOmBase)];
    short timer;                        /* 0xAF0 frames left in the step */
    unsigned char prevPhase;            /* 0xAF2 phase before the follow ended */
    char unkAF3[5];
    float xMin;                         /* 0xAF8 */
    float xMax;                         /* 0xAFC */
    float zMin;                         /* 0xB00 */
    float zMax;                         /* 0xB04 */
    char unkB08[8];
    cVec home;                          /* 0xB10 where the part heads while the player is outside */
    int se;                             /* 0xB20 the follow sound's handle; started while 0 */
} OmBoxFollow;

#endif /* GODHAND_OMBOXFOLLOW_H */
