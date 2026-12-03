/* include/godhand/cMotCamera.h - cMotCamera, the camera that plays camera
 * motion data (cScenario_startCamMotion hands it to the camera manager).
 *
 * It is a cCamera (include/godhand/cCamera.h) with motion state after the
 * base record. setMotion picks the motion, the parts it follows and an
 * offset, resets the play position and the roll triple, and switches the
 * camera to mode 3.
 *
 * Method names are the game's own, from the symbol table in the retail ELF
 * (setMotion__10cMotCameraUiP6cPartsP4cVecfib). Field names are ours, taken
 * from the methods that read and write them. Offsets are exact. A field we
 * can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CMOTCAMERA_H
#define GODHAND_CMOTCAMERA_H

#include "godhand/cVecType.h"

#define MOTCAM_MODE        3            /* cCamera_setMode mode setMotion selects */
#define MOTCAM_FLAG_LOOP   0x1          /* cMotCamera.flags: setMotion's last argument */

typedef struct cMotCamera {
    char unk000[0x27A];
    short unk27A;                       /* 0x27A setMotion's fifth argument */
    char unk27C[0x2B4 - 0x27C];
    float unk2B4;                       /* 0x2B4 1.0 after setMotion */
    char unk2B8[0x3A4 - 0x2B8];
    unsigned int motion;                /* 0x3A4 camera motion data */
    float frame;                        /* 0x3A8 play position, 0 at start */
    void *parts;                        /* 0x3AC cParts the motion follows */
    cVec offset;                        /* 0x3B0 xyz added to the motion */
    float unk3C0[3];                    /* 0x3C0 setMotion writes 0, its float argument, 0 */
    char unk3CC[0x3E4 - 0x3CC];
    unsigned int flags;                 /* 0x3E4 MOTCAM_FLAG_* */
} cMotCamera;

#endif
