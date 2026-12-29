/* include/godhand/cOmTwoVol.h - a thrown object with two damage-give volumes.
 *
 * cOmTwoVol extends cOmBase: cOmTwoVol_init (001b0de8.c) creates the two
 * volumes and sets the countdown at 0x630 to 150, func_001B1070 flies it
 * (velocity 0x640, spin 0x650, bounce and wall reflection) until the
 * countdown runs out, and cGiveOwner_destruct (001b0d30.c) stops its sound
 * and releases the volumes.
 */
#ifndef GODHAND_COMTWOVOL_H
#define GODHAND_COMTWOVOL_H

#include "godhand/cOmBase.h"
#include "godhand/cObjSimple.h"

typedef struct cOmTwoVol {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x20];
    int field600;                       /* 0x600 nonzero stops the flight */
    int field604;                       /* 0x604 */
    char unk608[0x28];
    float radius;                       /* 0x630 countdown: 150 at init; the flight ends at 0 */
    char unk634[0xC];
    cVec vel;                           /* 0x640 velocity per frame */
    cVec spin;                          /* 0x650 rotation per frame */
    char unk660[0x6];
    unsigned char bounced;              /* 0x666 the bounce sound was played */
    unsigned char field667;             /* 0x667 */
    int field668;                       /* 0x668 sound voice, 0 when none */
    struct cDamageGive *giveA;          /* 0x66C damage-give volume 0 */
    struct cDamageGive *giveB;          /* 0x670 damage-give volume 1 */
    int sphereA;                        /* 0x674 */
    int sphereB;                        /* 0x678 */
    char unk67C[4];
} cOmTwoVol;                            /* 0x680 */

typedef char cOmTwoVol_size_check[(sizeof(cOmTwoVol) == 0x680) ? 1 : -1];

/* m = the reflection in the plane with unit normal n (001b19e0.c). */
void func_001B19E0(void *self, float m[4][4], cObjSimpleVec3 *n);
/* Set up and switch on the two give volumes at self + 0x66C and 0x670 (0014fe08.c). */
void InitDamageCollPair_1B18B8(unsigned char *self);

#endif
