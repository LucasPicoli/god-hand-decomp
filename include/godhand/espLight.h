/* include/godhand/espLight.h - the light effect (vtable D_0044E640). */
#ifndef GODHAND_ESPLIGHT_H
#define GODHAND_ESPLIGHT_H

#include "godhand/cNode.h"
#include "godhand/cWorldLight.h"

/* The light effect (methods at D_0044E640): it moves and turns with its parent and keeps a record
 * of its light. Field names are ours, from func_002E7E10. */
typedef struct EspLight {
    cNode node;                         /* 0x000 its record starts with a node */
    char unkNode[0x2B2 - sizeof(cNode)];
    unsigned short lightId;             /* 0x2B2 */
    int lightKey;                       /* 0x2B4 */
    char unk2B8[0x2CA - 0x2B8];
    unsigned char follow;               /* 0x2CA move the light already set, by the parent */
    char unk2CB;
    unsigned char turnY;                /* 0x2CC degrees added to rot.y each frame */
    unsigned char renew;                /* 0x2CD delete and set the light again, at its own place */
    char unk2CE[0x2F0 - 0x2CE];
    cVec ofs;                           /* 0x2F0 place seen from the parent */
    cVec rot;                           /* 0x300 */
    float mtx[4][4];                    /* 0x310 rot as a matrix */
    struct cModelPart *parent;          /* 0x350 */
    char unk354[0x360 - 0x354];
    cWorldLightRec rec;                 /* 0x360 */
} EspLight;
typedef char EspLight_chk_rec[(int)&((EspLight *)0)->rec == 0x360 ? 1 : -1];
typedef char EspLight_chk_id[(int)&((EspLight *)0)->lightId == 0x2B2 ? 1 : -1];
typedef char EspLight_chk_parent[(int)&((EspLight *)0)->parent == 0x350 ? 1 : -1];

/* The effect's per-frame move (002e7e10.c). */
void func_002E7E10(EspLight *p);

#endif
