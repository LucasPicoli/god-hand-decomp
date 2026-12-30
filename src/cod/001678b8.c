/* sn-2.95.3-136 matched TU. */

#include "godhand/cSnd.h"
#include "godhand/vu0.h"
#include "godhand/cOmDoor.h"
#include "godhand/cSceAtManager.h"
#include "godhand/cCollisionScroll.h"
#include "godhand/globals.h"
#include "godhand/gameWork.h"
#include "godhand/cGame.h"
#include "godhand/cSaveManager.h"
#include "godhand/cIDBase.h"

extern void cSaveManager_stageClear(void *self);
extern void func_002CABE0(void *bus);

static __inline__ void door_vec(cVec *v, float x, float y, float z, float w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

/* Register the door's solid box with the collision list: the box centre
 * is the door size plus a margin, the half extents are half the width and
 * height, and the six faces are copied from the shared table. */
__attribute__((section(".text.cOmDoor_setObjCollision")))
void cOmDoor_setObjCollision(cOmDoor *self) {
    cVec center;
    cVec half;
    cVec zero;
    float *mtx;
    cCollBoxFaces faces;
    float sx = self->size[0];
    float sy = self->size[1];

    door_vec(&center, sx, sy, self->size[2], 1.0f);
    VU0_VADDX_XYZ_MEM(&center, 0, 0.1f);
    door_vec(&half, sx * -0.5f, sy * 0.5f, 0, 1.0f);
    door_vec(&zero, 0, 0, 0, 1.0f);
    /* cast: D_00429290 is declared as bytes (globals.h) */
    faces = *(const cCollBoxFaces *)D_00429290;
    mtx = self->base.mtx;
    self->collision = func_0012EAD8(&D_005CAE50, self, mtx, &half, &zero,
                                    &center, &faces.face[0], &faces.face[1], &faces.face[2],
                                        &faces.face[3],
                                    &faces.face[4], &faces.face[5]);
}

/* Game-loop state 2 handler: clear the checkpoint, silence the effect bus, go to state 3. */





__attribute__((section(".text.GameLoop_stageClearToState3")))
void GameLoop_stageClearToState3(cGame *self) {
    cSaveManager_stageClear(D_003C264C);
    func_002CABE0(&D_005FEE00);
    self->state = 3;
}

/* cSceAtManager: clear what the type 5, 7 and 8 handlers left while the lock bit is clear. */


#define SCEAT_LOCK_CURSOR  0x100000    /* D_00747A78 bit: cursor frozen */

__attribute__((section(".text.cSceAtManager_clearCursor")))
void cSceAtManager_clearCursor(cSceAtManager *self) {
    if ((D_00747A78 & SCEAT_LOCK_CURSOR) == 0) {
        self->type5Unit = 0;
        self->type7Pos = 0;
        self->type7Data = 0;
        self->type8Pos = 0;
        self->hitKind = 0;
        func_002C1618(self);
    }
}

/* Draw the object: its second display block comes first while mode is 2 or 3. */
typedef struct IdDrawObj {
    char unk00[0x5A];
    signed char mode;                   /* 0x5A */
    char unk5B[0x65];
    char sub[0x20];                     /* 0xC0 second cIDBase block */
} IdDrawObj;



__attribute__((section(".text.IdDrawObj_transDual")))
void IdDrawObj_transDual(IdDrawObj *self) {
    int mode = self->mode;
    if (mode >= 0) {
        if (mode >= 2) {
            if (mode < 4) {
                cIDBase_trans((cIDBaseObj *)self->sub);
            }
        }
    }
    cIDBase_trans((cIDBaseObj *)self);
}
