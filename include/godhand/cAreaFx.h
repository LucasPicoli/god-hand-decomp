/* include/godhand/cAreaFx.h - an object that starts and stops numbered effects as the player moves
 * through zones (func_00305C20, func_00305E88).
 *
 * The class name is ours, as are the field names; offsets are exact.
 */
#ifndef GODHAND_CAREAFX_H
#define GODHAND_CAREAFX_H

struct cAreaFxData;
struct cAreaZoneList;

typedef struct cAreaFx {
    char unk000[0x400];
    struct cAreaFxData *fx;             /* 0x400 */
    struct cAreaZoneList *zones;        /* 0x404 */
    unsigned int enable;                /* 0x408 one bit per effect number */
    unsigned int zoneMask;              /* 0x40C zone bits the effects may use */
    unsigned int inside;                /* 0x410 one bit per zone the player is in */
    unsigned int started;               /* 0x414 effects already started, see func_00305E88 */
    int triggered;                      /* 0x418 */
} cAreaFx;

#endif
