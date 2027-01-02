/* include/godhand/cOmFadeProp.h - a breakable prop that fades between its
 * layer-1 and layer-2 meshes.
 *
 * cOmFadeProp is our name; retail's class name isn't known. D_003BDC18 holds
 * its mode functions: func_001AC980 takes the damage and calls func_001AC370
 * for the meshes, func_001AD0D0 opens the prop once it is triggered and
 * func_001AD5C8 closes it again. The record's size isn't checked here.
 */
#ifndef GODHAND_COMFADEPROP_H
#define GODHAND_COMFADEPROP_H

#include "godhand/cOmBase.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cOmSub.h"

typedef struct cOmFadeProp {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x600 - 0x5E0];
    int slide;                          /* 0x600 0: func_001AD5C8 rises, otherwise it slides */
    float alpha;                        /* 0x604 */
    int state;                          /* 0x608 0 shown, 1 fading in, 2 fading back */
    unsigned char active;               /* 0x60C */
    unsigned char triggered;            /* 0x60D 1 once opened, cleared when func_001AD5C8 ends */
    unsigned char moving;               /* 0x60E 1 while a move runs */
    char unk60F[0x610 - 0x60F];
    short unk610;                       /* 0x610 set to 8 by a hit that leaves HP (0x1ACAE4) */
    float unk614;                       /* 0x614 pos->y at that hit (0x1ACAEC) */
    int damageTaken;                    /* 0x618 func_001AC980 adds each hit's power */
    short timer;                        /* 0x61C frames left in a phase of func_001AD0D0 */
    char unk61E[0x621 - 0x61E];
    signed char regenWait;              /* 0x621 frames until 1 HP comes back (0x1ACA14) */
    char unk622[0x624 - 0x622];
    cDamageTake *take;                  /* 0x624 the take func_001AC980 reads hits from */
    char unk628[0x630 - 0x628];
    cOmSub move;                        /* 0x630 */
    float dist;                         /* 0x790 how far it rises or slides */
    char unk794[0x798 - 0x794];
    float turnSpeed;                    /* 0x798 radians a frame parts 1 and 2 turn */
} cOmFadeProp;

typedef char cOmFadeProp_take_check[(int)&((cOmFadeProp *)0)->take == 0x624 ? 1 : -1];
typedef char cOmFadeProp_turnSpeed_check[(int)&((cOmFadeProp *)0)->turnSpeed == 0x798 ? 1 : -1];

/* The meshes: layers by state, damage taken and HP, and the HP tint. */
void func_001AC370(cOmFadeProp *self);

#endif
