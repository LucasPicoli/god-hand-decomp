/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136: starts an extra-game room jump (0x2C45A8). Remembers where the player stands and
 * faces so the jump can come back (pending flag, room, position, heading), sets a checkpoint and
 * the extra-game flag, then jumps to room `no` at `pos`. The entry room of the jump picks its own
 * arrival room, position and heading. */
#include "godhand/gameWork.h"
#include "godhand/cModel.h"
#include "godhand/player.h"
#include "godhand/vu0.h"
#include "godhand/cSaveManager.h"
#include "godhand/cEmManage.h"
#include "godhand/cScenario.h"

/* A room-jump return record: the position and heading to come back to, and the room. */
typedef struct RoomJumpTarget {
    cVec pos;                   /* 0x00 */
    float angle;                /* 0x10 */
    unsigned char pending;      /* 0x14 */
    char unk15;
    unsigned short roomNo;      /* 0x16 */
} RoomJumpTarget;

#define GAMEWORK_F_EXTRA_GAME   0x8000000   /* flags: an extra game is running */

extern void cSaveManager_setCheckPoint(cSaveSlot *dst, int a1, int a2, int a3);
extern void cScenario_beginRoomJump_2C4548(RoomJumpTarget *self, int room, float angle, void *pos,
                                           int a3, unsigned int t0, int t1);

typedef cVec *(*PosFn)(void *);

/* The player's position and rotation through its method table (entries 16 and 17). */
static __inline__ cVec *objPos(cGameObj *o) { return CVCALL_FN(o, 16, PosFn)(CVCALL_THIS(o, 16)); }
static __inline__ cVec *objRot(cGameObj *o) { return CVCALL_FN(o, 17, PosFn)(CVCALL_THIS(o, 17)); }

__attribute__((section(".text.cScenario_beginExtraGame")))
void cScenario_beginExtraGame(RoomJumpTarget *self, unsigned short no, cVec *pos, float angle)
{
    float v[4];
    GameWork *g;

    if (self->pending != 0) return;
    cEmManage_ReleaseEmAll(&D_005864F0);
    self->pending = 1;
    g = &D_007474A0;
    self->roomNo = g->room;
    /* The do-while(0) block gives the room number one more reference so it takes $s0 ahead of self,
     * as in retail. */
    do {
        cVec_copy3(&self->pos, objPos(Getplayer()));
        self->angle = objRot(Getplayer())->y;
        /* (cScenario *): RoomJumpTarget is this file's own type for the cScenario */
        cScenario_runRoomExitFunc((cScenario *)self);
        cSaveManager_setCheckPoint(D_003C264C, 0, 0, 0);
        g->flags |= GAMEWORK_F_EXTRA_GAME;
        VU0_LQC2(4, pos, 0);
        VU0_SQC2(4, v, 0);
        switch (g->room) {
        case 0x105:
            no = 0x42; v[0] = 0.0f; v[1] = 1.05f; v[2] = 5.5f; angle = 3.1415927f;
            break;
        case 0x102:
            no = 0x44; v[0] = 4.8f; v[1] = 1.6f; v[2] = 0.0f; angle = -1.5707964f;
            break;
        case 0x300:
            no = 0x41; v[0] = 0.0f; v[1] = 0.0f; v[2] = 2.0f; angle = 3.1415927f;
            break;
        case 0x404:
            no = 0x4C; v[0] = 4.8f; v[1] = 1.6f; v[2] = 0.0f; angle = -1.5707964f;
            break;
        case 0x503:
            no = 0x43; v[0] = 0.0f; v[1] = 1.6f; v[2] = 5.5f; angle = 3.1415927f;
            break;
        case 0x607:
            no = 0x40; v[0] = 0.0f; v[1] = 1.05f; v[2] = 5.5f; angle = 3.1415927f;
            break;
        case 0x701:
            no = 0x4D; v[0] = 4.8f; v[1] = 1.6f; v[2] = 0.0f; angle = -1.5707964f;
            break;
        case 0x204:
        case 0x802:
            no = 0x45; v[0] = 0.0f; v[1] = 41.66f; v[2] = 5.0f; angle = 3.1415927f;
            break;
        default:
            break;
        }
    } while (0);
    cScenario_beginRoomJump_2C4548(self, no, angle, v, 0, 0, 1);
}
