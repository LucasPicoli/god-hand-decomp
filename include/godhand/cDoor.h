/* include/godhand/cDoor.h - cDoor, the room jump a door or entrance triggers.
 *
 * A cDoor holds where the player lands after a jump (a position and a
 * heading), which jump point it came from, and a cRoomJump table cursor at
 * 0x34 that finds the point in the room's jump table. setCasinoJumpPoint
 * looks one point up and stores it; getJumpData collects the point for a
 * door of a given kind and setDoorJump starts the jump.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CDOOR_H
#define GODHAND_CDOOR_H

#define CDOOR_NO_KIND   0xFF            /* kind byte of a jump with no door */

/* Angles in the jump table are in radians when they fit -PI..PI, else in degrees. */
#define CDOOR_PI        3.1415927f
#define CDOOR_DEG2RAD   0.017453292f

/* Bits of cDoorPoint.arg2: the fade a jump goes out and comes back with. */
#define DOOR_FADE_WHITE 0x1
#define DOOR_FADE_BLACK 0x2

/* The cursor into the room's jump table (function cRoomJump). */
typedef struct cRoomJump {
    int tbl;                            /* 0x00 table address, from D_00747A44 */
} cRoomJump;

/* A record of the room jump table, as cRoomJump_findRecord returns it. */
typedef struct RoomJumpRec {
    unsigned short id;                  /* 0x00 jump point id */
    unsigned char count;                /* 0x02 records in the group */
    unsigned char first;                /* 0x03 index of the group's first record */
} RoomJumpRec;                          /* 0x04 */

/* Where a jump lands: a position, a heading and the jump point it came from. */
typedef struct cDoorPoint {
    float pos[3];                       /* 0x00 */
    float angle;                        /* 0x0C heading in radians */
    unsigned short id;                  /* 0x10 jump point id */
    unsigned char kind;                 /* 0x12 CDOOR_NO_KIND when unset */
    unsigned char arg;                  /* 0x13 */
    int arg2;                           /* 0x14 */
} cDoorPoint;                           /* 0x18 */

typedef struct cDoor {
    short wait;                         /* 0x00 frames counted down to 0; the jump step sets it to 5 */
    short unk02;
    cDoorPoint point[2];                /* 0x04 the door's point, 0x1C the casino point */
    cRoomJump roomJump;                 /* 0x34 */
    signed char step;                   /* 0x38 0 start the jump, 1 finish it */
    signed char phase;                  /* 0x39 step of the jump: 0 enter, 1 wait */
    unsigned char unk3A;                /* 0x3A set by getJumpData */
} cDoor;

/* One jump point record in the room data (0x14 bytes). Positions are in
 * 1/100 units and the heading in degrees. */
typedef struct cDoorRec {
    short pos[3];                       /* 0x00 */
    short angle;                        /* 0x06 */
    short id;                           /* 0x08 */
    unsigned char kind;                 /* 0x0A */
    char unk0B[9];
} cDoorRec;                             /* 0x14 */

typedef struct cDoorTbl {
    unsigned int num;                   /* 0x00 */
    cDoorRec rec[1];                    /* 0x04 */
} cDoorTbl;

typedef char cDoorPoint_size_check[(sizeof(cDoorPoint) == 0x18) ? 1 : -1];

/* Run the door's jump once any fade has finished (002000f8.c), and its parts: 0 while the sub
 * screen that picks the point is open (002006b8.c), stop the keys (001b5160.c), clear the locks
 * again (001ff540.c). The last two don't use self. */
void func_002000F8(cDoor *self);
int func_002006B8(cDoor *self);
void func_00200638(cDoor *self);
void InitSlotParams_200658(cDoor *self);
/* The low 16 bits of a jump point id (000000.c). */
int Obj0000_Get_Low16_2006B0(int a0);

extern void cRoomJump_setTblAddr(cRoomJump *self, int tbl);

/* Set up a cRoomJump from the room's jump table (002af638.c). */
void *func_002BE980(void *self, int tbl);
/* Make record `id` of the jump table the next start position (cRoomJump.c). */
void cRoomJump_setNextPos(void *self, unsigned short id, unsigned char kind, float *out);

#endif
