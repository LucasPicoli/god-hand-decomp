/* include/godhand/cOmDoor.h - cOmDoor, a hinged door map object.
 *
 * cOmDoor builds on the cGameObj record (0x5AC bytes). Its own flag word
 * at 0x620 holds bit 0 (open or opening), bit 1 (locked); the door keeps
 * the heading it was closed at (0x638) and the heading it swings to
 * (0x640), and a collision object at 0x644 while it is solid.
 * setOpen swings the door open in the direction `kind` names, setClose
 * back, setLock locks it.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_COMDOOR_H
#define GODHAND_COMDOOR_H

#include "godhand/cGameObj.h"
#include "godhand/cOmBase.h"

#define DOOR_FLAG_OPEN    0x1           /* flags620 */
#define DOOR_FLAG_LOCKED  0x2

/* eDoorOpenKind: which way a door swings. */
#define DOOR_OPEN_NEAR     0
#define DOOR_OPEN_FAR      1

/* Actor ids of the doors that open 90 degrees; every other door opens 100. */
#define DOOR_ACTOR_A   0x314
#define DOOR_ACTOR_B   0x354
#define DOOR_ACTOR_C   0x420
#define DOOR_ANGLE_90  1.5707964f
#define DOOR_ANGLE_100 1.7453293f

struct cCollisionScrollSolid;

typedef struct cOmDoor {
    cGameObj base;                      /* 0x000 */
    char unk5B0[0x610 - 0x5B0];
    float size[3];                      /* 0x610 width, height, depth of the collision box */
    char unk61C[4];
    unsigned int flags620;              /* 0x620 */
    char unk624[0x630 - 0x624];
    short touchTime;                    /* 0x630 frames an actor (kind 0x100..0x1FE or 0x200..0x2FF) has touched it */
    char unk632[2];
    cGameObj *toucher;                  /* 0x634 that actor; both are cleared when the collision is gone or touches nothing */
    float closedHeading;                /* 0x638 heading while closed */
    char unk63C[4];
    float openHeading;                  /* 0x640 heading when swung open */
    struct cCollisionScrollSolid *collision;                 /* 0x644 solid collision object, 0
                                                              * once released */
} cOmDoor;

#define DOOR_FLAG_BOX  0x2              /* DoorObj.flags: set by the DoorObj_construct* functions */

/* A door object: the fields the DoorObj_construct* functions set. */
typedef struct DoorObj {
    char unk000[0x548];
    short life;                         /* 0x548 */
    short lifeMax;                      /* 0x54A */
    char unk54C[0x6C];
    unsigned int flags;                 /* 0x5B8 */
    char unk5BC[0x54];
    float size[3];                      /* 0x610 */
    char unk61C[8];
    signed char hasBody;                /* 0x624 */
    char unk625[3];
    void *body;                         /* 0x628 */
    char unk62C[0x24];
    char bodyRec[1];                    /* 0x650 */
} DoorObj;

/* A door-like object: damage unit, collision box, solid byte and second body. */
typedef struct DoorBoxObj {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x20];
    void *damage;                       /* 0x600 */
    char unk604[0xC];
    float size[3];                      /* 0x610 */
    char unk61C[8];
    signed char hasBody;                /* 0x624 */
    char unk625[3];
    void *body;                         /* 0x628 */
} DoorBoxObj;

/* The object past cOmBase: damage unit, collision box, solid byte and hit record. */
typedef struct DoorLikeObj {
    cOmBase base;                       /* 0x000 */
    char unk5E0[0x20];
    void *damage;                       /* 0x600 */
    char unk604[0xC];
    cVec box;                           /* 0x610 collision box size, xyz */
    char unk620[4];
    signed char solid;                  /* 0x624 */
    char unk625[3];
    void *hitRec;                       /* 0x628 */
    char unk62C[0x24];
    char hitRecData[0x20];              /* 0x650 */
} DoorLikeObj;

/* Start the door swinging open, the way kind (DOOR_OPEN_*) names; nothing
 * happens when it is open, locked or busy. */
void cOmDoor_setOpen(cOmDoor *self, long kind, int instant);
/* Swing the door shut, only while it is open and not already closing.
 * arg1 is retail's unread bool (setClose__7cOmDoorb); func_001BC300 passes 0. */
void cOmDoor_setClose(cOmDoor *self, int arg1);

/* Count the frames an actor has touched the door and keep that actor (001bd430.c). */
void func_001BD430(cOmDoor *self);

#endif
