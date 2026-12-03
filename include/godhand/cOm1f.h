/* include/godhand/cOm1f.h - cOm1f, a cOmBase object that patrols a home point.
 *
 * cOm1f builds on the cOmBase record (0x5E0 bytes) and adds a set type at
 * 0x600, a take and a give volume at 0x604 (func_00194080 builds them), a
 * move range at 0xAF8 and a home position at 0xB10. The set type is 0 or 1:
 * changeSetType flips the mesh layers and the model flag bits to match it,
 * setStart restarts the state bytes from it.
 * Offsets are exact; unknown spans stay unkNNN.
 */
#ifndef GODHAND_COM1F_H
#define GODHAND_COM1F_H

#include "godhand/cOmBase.h"

/* Bits of the mesh flag word at 0x154 of a child body that changeSetType
 * sets or clears together with the mesh layers. */
#define COM1F_CHILD_FLAG_A   0x08
#define COM1F_CHILD_FLAG_B   0x10

typedef struct cOm1fChild {
    char unk000[0x154];
    int meshFlags;                      /* 0x154 */
} cOm1fChild;

typedef struct cOm1f {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x20];
    int setType;                        /* 0x600 */
    struct cDamageTake *take;           /* 0x604 */
    struct cDamageGive *give;           /* 0x608 */
    int takeId;                         /* 0x60C take's box node, from func_001FD9D8 */
    int giveId;                         /* 0x610 give's box node, from func_001FD9D8 */
    char unk614[0xAF8 - 0x614];
    float moveRange[4];                 /* 0xAF8 */
    char unkB08[0xB10 - 0xB08];
    float homePos[3];                   /* 0xB10 */
} cOm1f;

typedef char cOm1f_size_check[(sizeof(cOm1f) == 0xB20) ? 1 : -1];

/* Switch between the two set types (changeSetType__5cOm1fQ25cOm1f8eSetType):
 * the mesh layer and the child's flag bits follow the type. */
void cOm1f_changeSetType(cOm1f *self, int type);

#endif
