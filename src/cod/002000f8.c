/* sn-2.95.3-136 matched TU. */
#include "godhand/cDoor.h"
#include "godhand/cGame.h"
#include "godhand/cGameObj.h"
#include "godhand/cScenario.h"
#include "godhand/cWorldTime.h"
#include "godhand/classFADE.h"
#include "godhand/gameWork.h"
#include "godhand/mtx.h"
#include "godhand/pl00Fn.h"
#include "godhand/player.h"

#define DOOR_ID_SAME_ROOM 0xFFFF /* the jump stays in this room */
#define DOOR_WAIT 5
#define DOOR_FADE_WHITE 0x1
#define DOOR_FADE_BLACK 0x2
#define DOOR_FADE_TIME 15
#define FADE_DONE_BIT 2 /* of classFADE.state */
#define GAME_STATE_ROOM_JUMP 5
#define SYSFLAG_DOOR_STEP 0x2000000 /* of flags5E4: the door step is running */

/* Fade back in, as the jump point asks. Retail has this code twice (0x200238 to 0x2002A8, 0x20042C
 * to 0x20049C); the helper is our guess. */
static __inline__ void cDoor_startFade(cDoor *self)
{
    int fade;

    if (D_00747470.state == 0) {
        return;
    }
    fade = self->point[0].arg2;
    if (fade < 0) {
        return;
    }
    if (fade & DOOR_FADE_WHITE) {
        classFADE_start(&D_00747470, 0, 8, 0, 0x80A0A0A0, 0xA0A0A0, DOOR_FADE_TIME);
    } else if (fade & DOOR_FADE_BLACK) {
        classFADE_start(&D_00747470, 0, 8, 0, 0xFF000000, 0, DOOR_FADE_TIME);
    }
}

/* Retail loads x, z and y before it stores them, y and z through the array's own address
 * (0x20031C, 0x200354 to 0x200374). The helper is our guess. */
static __inline__ void setStartPos(float *pos, float x, float y, float z)
{
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
}

/* Run the door's jump once any fade has finished. A jump inside the room puts the player and the
 * camera at the point, fades back in and, on the next call, clears the locks. A jump to another
 * room puts the game in state 5, stores the room and the start point, clears the stage clock for
 * rooms 0x100 to 0x700 in steps of 0x100, 0x802 and 0x806, and fades back in.
 * The flag words are read with GAMEWORK_AT, as retail forms the other addresses from
 * D_00747A78's (0x20014C, 0x200214, 0x20031C). */
__attribute__((section(".text.func_002000F8")))
void func_002000F8(cDoor *self)
{
    cGameObj *pl;

    if (D_00747470.state != 0 && ((D_00747470.state >> FADE_DONE_BIT) & 1) == 0) {
        return;
    }
    GAMEWORK_AT(flags5D8) |= 0x10000;
    if (func_002006B8(self) == 0) {
        return;
    }
    GAMEWORK_AT(flags5E4) &= ~0x20;
    func_00200638(self);
    if (self->point[0].id == DOOR_ID_SAME_ROOM) {
        pl = Getplayer();
        switch (self->step) {
        case 0:
            /* (char *): the prototype's type for an object */
            cScenario_moveObjPos(SCENARIO_REF.scenario, (char *)pl, self->point[0].pos[0],
                                 self->point[0].pos[1], self->point[0].pos[2],
                                 self->point[0].angle);
            MtxInitTransVec((float *)pl->mtx, (float *)pl->pos); /* casts: mtx.h takes floats */
            MtxMulRotVec((float *)pl->mtx, (float *)pl->mtx, &pl->rot, pl->rotOrder);
            pl00_reset(Getplayer());
            cScenario_resetCam(SCENARIO_REF.scenario);
            self->wait = DOOR_WAIT;
            D_007474A0.kindC = D_007474A0.kindA;
            D_007474A0.kindA = D_007474A0.kindB = self->point[0].kind;
            cScenario_runExitFunc(SCENARIO_REF.scenario);
            cDoor_startFade(self);
            self->step++;
            break;
        case 1:
            GAMEWORK_AT(flags5E4) &= ~SYSFLAG_DOOR_STEP;
            SCENARIO_REF.scenario->task.flags &= ~SCENARIO_F_SOFT_EVENT;
            InitSlotParams_200658(self);
            break;
        }
        return;
    }
    D_005CAC90.state = GAME_STATE_ROOM_JUMP;
    D_005CAC90.unk001[0] = 0;
    D_005CAC90.unk001[1] = 0;
    D_005CAC90.unk001[2] = 0;
    D_007474A0.nextRoom = Obj0000_Get_Low16_2006B0(self->point[0].id);
    D_007474A0.nextArg = self->point[0].arg;
    setStartPos(D_007474A0.startPos, self->point[0].pos[0], self->point[0].pos[1],
                self->point[0].pos[2]);
    D_007474A0.startAngle = self->point[0].angle;
    D_007474A0.kindB = self->point[0].kind;
    GAMEWORK_AT(flags5E4) |= 0x8000;
    GAMEWORK_AT(flags5D8) &= ~0x400000;
    GAMEWORK_AT(flags5D8) &= ~0x100000;
    /* (int): retail masks this word and flags5D8 with one constant (0x200324); flags5E0 is
     * unsigned */
    D_007474A0.flags5E0 = (int)D_007474A0.flags5E0 & ~0x100000;
    switch (D_007474A0.nextRoom) {
    case 0x100:
    case 0x200:
    case 0x300:
    case 0x400:
    case 0x500:
    case 0x600:
    case 0x700:
    case 0x802:
    case 0x806:
        func_002D9D48(&D_0061A990, 0);
        break;
    }
    cDoor_startFade(self);
}
