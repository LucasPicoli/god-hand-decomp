/* include/godhand/cCamManager.h - cCamManager, the owner of the game cameras.
 *
 * A cCamManager holds several cameras back to back (the motion camera starts
 * at 0x530), the camera that was current before the last switch (0xFF0), and
 * a mode word (0x1028) that says which camera is current. The setXxxCamera
 * methods in camera/cCamManager.c switch the mode and publish the new camera
 * in D_005CAFF0[0].
 *
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CCAMMANAGER_H
#define GODHAND_CCAMMANAGER_H

#include "godhand/cPlCamera.h"
#include "godhand/pathRec.h"

/* Values of cCamManager.mode. */
#define CAMMGR_MODE_PLAYER   0x01       /* player camera */
#define CAMMGR_MODE_MOTION   0x04       /* motion camera, at 0x530 */
#define CAMMGR_MODE_NO_MOVE  0x04       /* with this bit set, update does not call cCamera_move */
#define CAMMGR_MODE_SUBSCR   0x80       /* sub-screen camera */

typedef struct cCamManager {
    struct cPlCamera player;            /* 0x000 */
    char motionCam[0x920 - 0x530];      /* 0x530 the motion camera */
    char partsCam[0xC90 - 0x920];       /* 0x920 the parts camera; setPartsCamera makes it current */
    struct cCamera subScr;              /* 0xC90 the sub-screen camera; setSubScrCamera makes it current */
    void *prevCamera;                   /* 0xFF0 camera that was current before the switch */
    cAreaCamManager areaCam;            /* 0xFF4 the area camera; SetData__15cAreaCamManagerUi writes it */
    int mode;                           /* 0x1028 CAMMGR_MODE_* */
    int prevMode;                       /* 0x102C */
} cCamManager;

extern cCamManager D_00463050;         /* the game's camera manager */

struct cCamera;
/* The current camera. It is declared as a one-entry array (our guess at the declaration): retail
 * reads it again after each store through a pointer (0x13B9E4 after 0x13B9E0, 0x2F4178 after
 * 0x2F4170), which the compiler does for an array entry and not for a plain pointer variable. */
extern struct cCamera *D_005CAFF0[1];

/* a1 & mode (000000.c). */
int cCamManager_isCk_CamClass(cCamManager *self, int a1);

/* Make the player camera current, unless mode is 1 or 0x10 already. */
void cCamManager_setPlCamera(cCamManager *self, unsigned char a1);
/* Make the sub-screen camera current, unless mode is 0x80 or 0x10 already. */
void cCamManager_setSubScrCamera(cCamManager *self, unsigned char a1);

/* Give the area camera manager at a0 the data block a1, both as addresses (00137ae8.c). */
int cAreaCamManager_SetData(int a0, int a1);

/* Call through the vtable of the object at a0 (00102ee0.c). */
void ForwardVtableCall_138210(char *a0);

#endif
