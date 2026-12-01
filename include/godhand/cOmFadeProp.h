/* include/godhand/cOmFadeProp.h - a breakable prop that fades between its
 * layer-1 and layer-2 meshes.
 *
 * cOmFadeProp is our name; retail's class name isn't known. Its phase
 * update is func_001AC980 (D_003BDC18), which takes the damage and calls
 * func_001AC370 for the meshes. Only the fields func_001AC370 reads are
 * named; the record's size isn't checked here.
 */
#ifndef GODHAND_COMFADEPROP_H
#define GODHAND_COMFADEPROP_H

#include "godhand/cOmBase.h"
#include "godhand/cDamageUnit.h"

typedef struct cOmFadeProp {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x604 - 0x5E0];
    float alpha;                        /* 0x604 */
    int state;                          /* 0x608 0 shown, 1 fading in, 2 fading back */
    unsigned char active;               /* 0x60C */
    char unk60D[0x618 - 0x60D];
    int damageTaken;                    /* 0x618 func_001AC980 adds each hit's power */
    char unk61C[0x624 - 0x61C];
    cDamageTake *take;                  /* 0x624 the take func_001AC980 reads hits from */
} cOmFadeProp;

/* The meshes: layers by state, damage taken and HP, and the HP tint. */
void func_001AC370(cOmFadeProp *self);

#endif
