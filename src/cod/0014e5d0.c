/* sn-2.95.3-136 matched TU. */

#include "godhand/eeKernel.h"
#include "godhand/cTaskWork.h"
#include "godhand/cObjBase.h"
#include "godhand/cDataManager.h"
#include "godhand/CustomIDWork.h"
#include "godhand/ColiseumBattle.h"
#include "godhand/cGameObj.h"
#include "godhand/scrollLayer.h"
#include "godhand/CustomIDPanel.h"
#include "godhand/Slot1.h"
#include "godhand/cModel.h"

extern void WakeupThread(int tid);
extern void cTaskWork_kill(cTaskWork *self);
extern char D_0041EAF0[];
extern void ColiseumBattle_DefeatAllEnemies(ColiseumBattle *self);

/* The sleep counter at 0xE sits in cTaskWork's unnamed span; the thread parameters start at 0x20. */
#define TASKWORK_COUNT(self)   (*(unsigned short *)((char *)(self) + 0xE))
#define TASKWORK_THREAD_ARGS(self) ((char *)(self) + 0x20)
#define TASKWORK_STATE_DONE    0x7F







/* cTaskWork_step: one step of the task, switched on its state (0xC). State 2 creates the thread, state 1
 * counts the sleep down and wakes the thread at zero, state 4 and the ends of the other two mark the task
 * done and wait on the manager's semaphore. Once the state is DONE the task is killed. */
__attribute__((section(".text.cTaskWork_step")))
void cTaskWork_step(cTaskWork *self)
{
    switch (self->running) {
    case 2:
        /* cast: the thread parameters sit in the task's unnamed span */
        self->tid = CreateThread((struct ThreadParam *)TASKWORK_THREAD_ARGS(self));
        StartThread_3B0BA8(self->tid, self);
        goto done;
    case 1:
        TASKWORK_COUNT(self) = TASKWORK_COUNT(self) - 1;
        if (TASKWORK_COUNT(self) != 0) {
            break;
        }
        WakeupThread(self->tid);
    case 4:
    done:
        self->running = TASKWORK_STATE_DONE;
        WaitSema(self->owner[TASKWORK_SEMA_WORD]);
        break;
    }
    if (self->running == TASKWORK_STATE_DONE) {
        cTaskWork_kill(self);
    }
}

/* cObj__dtor: the cObj part of the destructor. Put this class's vtable back, release the actor's data
 * kind from whichever manager holds it, then run the cModel part. */
__attribute__((section(".text.cObj__dtor")))
int cObj__dtor(cObjBase *self, int flag)
{
    self->vtable = (cVtEnt *)D_0041EAF0;
    if (self->actorId != 0) {
        if (cDataManager_isLoaded(&D_005864E0, self->actorId) == 1) {
            cDataManager_resetKind(&D_005864E0, self->actorId, 0);
        } else if (cDataManager_isLoaded(&D_00580D20, self->actorId) == 1) {
            cDataManager_resetKind(&D_00580D20, self->actorId, 0);
        }
    }
    return cModel_destroy(self, flag);
}

/* The element that slides in and out sits at 0xDC of the owner. */
#define OWNER_SLIDE_IDW(self) ((CustomIDWork *)((char *)(self) + 0xDC))
#define SLIDE_HIDDEN_Y  (-0x46)

/* CustomIDOwner_setSlideState: place or slide the element in (sel 2: down from hidden to shown over 10 frames; sel 3:
 * the way back; sel 1: shown at once; others: hidden). */
__attribute__((section(".text.CustomIDOwner_setSlideState")))
void CustomIDOwner_setSlideState(void *self, unsigned char sel)
{
    switch (sel) {
    case 0:
    default:
        CustomIDWork_SetOffsetPosY(OWNER_SLIDE_IDW(self), SLIDE_HIDDEN_Y);
        SetCustomIDDispOneOrAll_1DD258(self, 1, 0);
        break;
    case 1:
        CustomIDWork_SetOffsetPosY(OWNER_SLIDE_IDW(self), 0);
        SetCustomIDDispOneOrAll_1DD258(self, 1, 1);
        break;
    case 2:
        CustomIDWork_SetMoveOffsetPosY(OWNER_SLIDE_IDW(self), SLIDE_HIDDEN_Y, 0, 10);
        SetCustomIDDispOneOrAll_1DD258(self, 1, 1);
        break;
    case 3:
        CustomIDWork_SetMoveOffsetPosY(OWNER_SLIDE_IDW(self), 0, SLIDE_HIDDEN_Y, 10);
        SetCustomIDDispOneOrAll_1DD258(self, 1, 1);
        break;
    }
}

/* ColiseumBattle_stepEntryWait5: phase 0 defeats every enemy and moves on; phase 1 clears each of the first five entry
 * handles whose entry reports active. */
__attribute__((section(".text.ColiseumBattle_stepEntryWait5")))
void ColiseumBattle_stepEntryWait5(ColiseumBattle *self)
{
    switch (self->phase) {
    case 0:
        ColiseumBattle_DefeatAllEnemies(self);
        self->phase = self->phase + 1;
        break;
    case 1:
        if (self->unkC64[0] != 0) {
            if (IsEntryActive_1C2490(self->unkC64[0]) != 0) {
                self->unkC64[0] = 0;
            }
        }
        if (self->unkC64[1] != 0) {
            if (IsEntryActive_1C2490(self->unkC64[1]) != 0) {
                self->unkC64[1] = 0;
            }
        }
        if (self->unkC64[2] != 0) {
            if (IsEntryActive_1C2490(self->unkC64[2]) != 0) {
                self->unkC64[2] = 0;
            }
        }
        if (self->unkC64[3] != 0) {
            if (IsEntryActive_1C2490(self->unkC64[3]) != 0) {
                self->unkC64[3] = 0;
            }
        }
        if (self->unkC64[4] != 0) {
            if (IsEntryActive_1C2490(self->unkC64[4]) != 0) {
                self->unkC64[4] = 0;
            }
        }
        break;
    }
}

extern void func_001F8A88(cBox *self, float minX, float maxX, float minY, float maxY, float minZ,
                          float maxZ);

/* Box_growToContain: grow the box to contain another box, by taking the lower and upper bound on each axis. */
__attribute__((section(".text.Box_growToContain")))
cBox *Box_growToContain(cBox *self, cBox *other)
{
    float minX, maxX, minY, maxY, minZ, maxZ;
    float t;

    t = self->center[0] - self->half[0];
    minX = other->center[0] - other->half[0];
    if (t < minX) minX = t;
    t = self->center[0] + self->half[0];
    maxX = other->center[0] + other->half[0];
    if (maxX < t) maxX = t;

    t = self->center[1] - self->half[1];
    minY = other->center[1] - other->half[1];
    if (t < minY) minY = t;
    t = self->center[1] + self->half[1];
    maxY = other->center[1] + other->half[1];
    if (maxY < t) maxY = t;

    t = self->center[2] - self->half[2];
    minZ = other->center[2] - other->half[2];
    if (t < minZ) minZ = t;
    t = self->center[2] + self->half[2];
    maxZ = other->center[2] + other->half[2];
    if (maxZ < t) maxZ = t;

    func_001F8A88(self, minX, maxX, minY, maxY, minZ, maxZ);
    return self;
}

/* LayerScreen_hideLayers: with both objects present, hide every layer and clear the shown flag; for sel 1 also
 * zero the objects' x positions and show the two main layers again. */
__attribute__((section(".text.LayerScreen_hideLayers")))
void LayerScreen_hideLayers(Slot1 *self, unsigned char sel)
{
    if (sel < 2) {
        if (self->objA == 0) return;
        if (self->objB == 0) return;
        displayScrollLayer(self->layer[0x15], 0);
        displayScrollLayer(self->layer[0x16], 0);
        displayScrollLayer(self->layer[0x17], 0);
        displayScrollLayer(self->layer[0x18], 0);
        displayScrollLayer(self->layer[0x21], 0);
        displayScrollLayer(self->layer[0x22], 0);
        self->endFlag &= ~0x200;
        if (sel == 0) return;
        if (sel == 1) {
            self->objA->pos->x = 0.0f;
            self->objB->pos->x = 0.0f;
            displayScrollLayer(self->layer[0x15], 1);
            displayScrollLayer(self->layer[0x21], 1);
            self->endFlag |= 0x200;
        }
    }
}
