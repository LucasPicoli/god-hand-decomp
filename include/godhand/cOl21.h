/* include/godhand/cOl21.h - a scripted moving collision object (cOl21).
 *
 * cOl21 owns eight collision bodies, kept in a handle array at 0x654, plus one extra handle at
 * 0x674. initMove sets up a straight run between two points. It begins with cOmBase.
 *
 * Field offsets are exact: every body that uses this header builds
 * byte-identical to retail. A field nobody has named yet is unkNNN padding.
 */
#ifndef GODHAND_COL21_H
#define GODHAND_COL21_H

#include "godhand/cOmBase.h"
#include "godhand/cCollisionScroll.h"

#define COL21_SHAPE_NUM 8

/* The two faces the shapes are built with: face[0] for the eight around the
 * body, face[1] for the extra one. */
typedef struct cOl21Faces {
    cCollFace face[2];
} cOl21Faces;

extern const cOl21Faces D_00421F00;

typedef struct cOl21 {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x604 - 0x5E0];
    float timer;                        /* 0x604 counts down to the next stop or start (0x17D7F8) */
    float collRadius;                   /* 0x608 */
    char unk60C[4];
    cVec start;                         /* 0x610 where the run starts */
    cVec goal;                          /* 0x620 */
    cVec end;                           /* 0x630 */
    cVec dir;                           /* 0x640 unit direction on the ground plane, x and z used */
    unsigned char pulled;               /* 0x650 set once the player has been moved (0x17D9A8) */
    char unk651[3];
    cCollisionScrollSolid *shape[COL21_SHAPE_NUM];  /* 0x654 collision bodies, 0 when free */
    cCollisionScrollSolid *shapeExtra;  /* 0x674 */
} cOl21;

typedef char cOl21_size_check[(sizeof(cOl21) == 0x678) ? 1 : -1];

#endif
