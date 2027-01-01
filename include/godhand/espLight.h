/* include/godhand/espLight.h - the light effect (vtable D_0044E640). */
#ifndef GODHAND_ESPLIGHT_H
#define GODHAND_ESPLIGHT_H

#include "godhand/cNode.h"
#include "godhand/cWorldLight.h"
#include "godhand/espSys.h"

/* The light effect (methods at D_0044E640): it moves and turns with its parent and keeps a record
 * of its light. Field names are ours, from func_002E7E10 and func_002E7750, which fills most of
 * them from the spawn record. */
typedef struct EspLight {
    EspAnim anim;                       /* 0x000 */
    char unk254[0x2B0 - 0x254];
    unsigned short state;               /* 0x2B0 */
    unsigned short lightId;             /* 0x2B2 */
    int lightKey;                       /* 0x2B4 */
    float unk2B8;                       /* 0x2B8 */
    char unk2BC[0x2C4 - 0x2BC];
    unsigned char unk2C4;               /* 0x2C4 each sets a bit of the record's flags */
    unsigned char unk2C5;
    unsigned char unk2C6;
    unsigned char unk2C7;
    unsigned char unk2C8;
    unsigned char unk2C9;
    unsigned char follow;               /* 0x2CA move the light already set, by the parent */
    unsigned char unk2CB;
    unsigned char turnY;                /* 0x2CC degrees added to rot.y each frame */
    unsigned char renew;                /* 0x2CD delete and set the light again, at its own place */
    unsigned char unk2CE;               /* 0x2CE level is not negative */
    signed char level;                  /* 0x2CF */
    float unk2D0;                       /* 0x2D0 */
    float unk2D4;                       /* 0x2D4 */
    float unk2D8;                       /* 0x2D8 */
    float unk2DC;                       /* 0x2DC */
    int recOwner[2];                    /* 0x2E0 for the record's owner */
    char unk2E8[0x2F0 - 0x2E8];
    cVec ofs;                           /* 0x2F0 place seen from the parent */
    cVec rot;                           /* 0x300 */
    float mtx[4][4];                    /* 0x310 rot as a matrix */
    cParts *parent;                     /* 0x350 the owner's first part */
    char unk354[0x360 - 0x354];
    cWorldLightRec rec;                 /* 0x360 */
} EspLight;
typedef char EspLight_chk_rec[(int)&((EspLight *)0)->rec == 0x360 ? 1 : -1];
typedef char EspLight_chk_id[(int)&((EspLight *)0)->lightId == 0x2B2 ? 1 : -1];
typedef char EspLight_chk_state[(int)&((EspLight *)0)->state == 0x2B0 ? 1 : -1];
typedef char EspLight_chk_recOwner[(int)&((EspLight *)0)->recOwner == 0x2E0 ? 1 : -1];
typedef char EspLight_chk_parent[(int)&((EspLight *)0)->parent == 0x350 ? 1 : -1];

/* Retail's messages for a light that can't be set up. */
extern char D_0044E5D0[];               /* "esp05: flag invalid." */
extern char D_0044E5E8[];               /* "esp05: DelCode is invalid." */
extern char D_0044E608[];               /* "esp05: Parent is NULL." */
extern char D_0044E620[];               /* "esp05: parts(0) ptr is NULL." */

/* Set the light up from its spawn record and add it to the world light; 0 when it can't
 * (002e7750.cc). */
int func_002E7750(EspLight *self);
/* The effect's per-frame move (002e7e10.c). */
void func_002E7E10(EspLight *p);

#endif
