/* include/godhand/cEmLinked.h - an enemy that can be pushed along by a linked object. */
#ifndef GODHAND_CEMLINKED_H
#define GODHAND_CEMLINKED_H

#include "godhand/cEm00.h"
#include "godhand/cGameObj.h"

#define EMLINK_MODE_FREE  0x100         /* no usable link */
#define EMLINK_MODE_HELD  0x500         /* pushed along by the link */

typedef struct cEmLinked {
    cEm00 base;                         /* 0x0000 */
    char unk1980[0x2130 - 0x1980];
    char work[0x5C];                    /* 0x2130 step work */
    int mode;                           /* 0x218C EMLINK_MODE_* */
    cVec push;                          /* 0x2190 */
    char unk21A0[0x10];
    cGameObj *link;                     /* 0x21B0 */
} cEmLinked;
typedef char cEmLinked_chk_work[((int)&((cEmLinked *)0)->work == 0x2130) ? 1 : -1];
typedef char cEmLinked_chk_link[((int)&((cEmLinked *)0)->link == 0x21B0) ? 1 : -1];

/* One sphere the push step keeps a point out of: a 0xC0-byte record with its
 * centre at 0x90 and its radius at 0xB0. */
typedef struct PushSphere {
    char unk00[0x90];
    float center[3];                    /* 0x90 */
    char unk9C[0xB0 - 0x9C];
    float radius;                       /* 0xB0 */
    char unkB4[0xC0 - 0xB4];
} PushSphere;                           /* 0xC0 */
typedef char PushSphere_size_check[sizeof(PushSphere) == 0xC0 ? 1 : -1];

/* The spheres: a count, then the records (0x10593C and 0x105DC8 pass it).
 * 0x08 bytes as far as PushStep_keepOutOfSpheres reads. */
typedef struct PushSphereList {
    unsigned int num;                   /* 0x00 */
    PushSphere *sphere;                 /* 0x04 */
} PushSphereList;

/* Runs the push step: the step work and the model it moves. */
void func_00104010(void *self, void *work, void *model);
/* Push pos out of every sphere in list that it is inside: when the turn is
 * between 0.01 and pi - 0.01, put it at the same distance from center, turned
 * by that angle from the line to the sphere's centre; else put it on the line
 * from center through the sphere's centre, radius + 1 past the sphere's
 * centre. Returns 1 if pos moved, 0 if not or when there is no list. */
int PushStep_keepOutOfSpheres(cVec *pos, cVec *center, PushSphereList *list);
/* Set up the push step: its work and the pendulum record it moves (EmClothInit
 * passes its PEN_INFO). */
void func_001038E0(void *self, void *work, void *pen, float a3, float a4);

#endif
