/* include/godhand/player.h - the player object, its restart point and the
 * functions the player code calls.
 *
 * The player is a pl00 (pl00.h), which derives from cGameObj (cGameObj.h);
 * its method table is cGameObjVt. Field names are ours; offsets are exact.
 */
#ifndef GODHAND_PLAYER_H
#define GODHAND_PLAYER_H

#include "godhand/cGameObj.h"
#include "godhand/pl00.h"
#include "godhand/cHeatSys.h"

/* The player's saved position, rotation and heat gauge (restart point). */
typedef struct PlayerSave {
    float pos[3];               /* 0x00 */
    float rot[3];               /* 0x0C */
    float heat;                 /* 0x18 */
    float heatMax;              /* 0x1C */
} PlayerSave;

extern PlayerSave D_00755880;
extern cHeatSys D_005CB000;     /* the player's heat gauge */

/* Whether the sub screen is up: 1 when base.mode (0x2F4) is 0 and base.phase
 * (0x2F5) is 0 to 3. */
extern int pl00_CkSubScreen(pl00 *pl);
/* The same test, but 1 at once when unk15F4 bit 0x400 is set. */
extern int func_0012BAF0(pl00 *pl);

/* The player, 0 when there is none. It is always a pl00, which starts with a cGameObj:
 * func_0031C4E0 sets it to a new pl00 (0x31C560, 0x31C598), whose initial, func_00107F58, stores
 * itself again (0x108024). func_002A5EC0 clears it (0x2A6188). */
extern cGameObj *Getplayer(void);
/* The jacket object (D_00747A98), 0 when there is none. */
extern cGameObj *GetJacket(void);
extern cGameObj *CreateObj(int kind, int dataId);
extern void cHeatSys_UpdateHeatMax(cHeatSys *self, float max);
extern void cHeatSys_SetHeatGage(cHeatSys *self, float heat);

struct cEm00;
struct cOmWeapon;
int cEm00_startRoomHitAim(struct cEm00 *self);
void cEm00_startJumpSetup(struct cEm00 *self);
int cGameObj_isDownedEnemy(cGameObj *self, cGameObj *target);
void func_00129CC8(pl00 *self);
void func_0012A108(pl00 *self);
struct cOmWeapon *func_0012A610(cGameObj *self);
cGameObj *func_0012B328(cGameObj *self);
int IsSpecialConditionMet_12C758(char *a0);

/* Put the player at the start point and reset the camera (0031c5c0.c). */
void func_0031C5C0(void);

/* Load the player model objid (0030d8e0.c). */
void func_0030D8E0(int objid);

#endif
