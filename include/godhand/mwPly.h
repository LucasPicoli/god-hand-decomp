/* include/godhand/mwPly.h - the planes of a movie frame, as the player reads them.
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_MWPLY_H
#define GODHAND_MWPLY_H

/* The Y and C planes of a frame as SFD_CalcYccPlane fills them. */
typedef struct SfdYccPlane {
    void *f0, *f4, *f8;         /* 0x00 plane pointers */
    short fC;                   /* 0x0C pitch of the player's planes 1 and 2 */
    short fE;                   /* 0x0E pitch of its plane 0 */
} SfdYccPlane;

/* The same planes in the player's layout. */
typedef struct YccPlane {
    void *ptr[3];               /* 0x00 */
    int pitch[3];               /* 0x0C */
} YccPlane;

extern void mwl_convYccPlaneFromSFD(SfdYccPlane *s, YccPlane *d);
extern void mwPlyCalcYccPlane(int buf, int width, int height, YccPlane *out);

#endif /* GODHAND_MWPLY_H */
