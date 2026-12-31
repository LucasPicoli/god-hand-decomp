/* sn-2.95.3-136 matched TU. */
/* 0x00141678, 1104 bytes, UI: constructor of DispMgr, the cockpit's set of on-screen displays. */
#include "godhand/DispMgr.h"
#include "godhand/cVec.h"
#include "godhand/vu0.h"

/* The method tables, one per class; the class's type string follows each (D_0041DF60
 * cCockGameOver, and so on). */
extern char D_0041DCC8[];               /* cCockBase */
extern char D_0041DF60[];               /* cCockGameOver */
extern char D_0041E0F0[];               /* cCockLoading */
extern char D_0041E620[];               /* cCockPlBar */
extern char D_0041E6C8[];               /* cCockRader */
extern char D_0041DE90[];               /* cCockEmBar */
extern char D_0041E7F8[];               /* cCockRoulette */
extern char D_0041DC20[];               /* cCockActButton */
extern char D_0041DC80[];               /* cCockAlert */
extern char D_0041E138[];               /* cCockMess */
extern char D_0041DFB0[];               /* cCockGetPoint */
extern char D_0041E038[];               /* cCockItem */
extern char D_0041E9B8[];               /* cCockTutorial */
extern char D_0041E668[];               /* cCockPrintData */
extern char D_0041E8C0[];               /* cCockScroll */
extern char D_0041DE48[];               /* cCockBossBar */
extern char D_0041E548[];               /* cCockMiddleBoss */
extern char D_0041E0A0[];               /* cCockLastBossBar */

/* Store the vtable, which every display keeps at 0x80. */
static __inline__ void cCock__setVt(void *self, char *vtable)
{
    /* casts: DispMgrSub is the head the registered displays share */
    ((DispMgrSub *)self)->vt = (DispMgrSubMethod *)vtable;
}

static __inline__ void cCockBase__ctor(void *self)
{
    cCock__setVt(self, D_0041DCC8);
    cIDBase((cIDBaseObj *)self);        /* cast: every display starts with its cIDBase */
}

/* A cVec member's constructor: (0, 0, 0, 1), stored from $vf0. The helper is our guess. */
static __inline__ void cVec__ctor(cVec *self)
{
    CVEC_ZERO(*self);
}

/* The member-array loops below count down from n - 1 to -1, as retail does (0x1416E8, 0x141888,
 * 0x141940, 0x141A40, 0x141A68): the loop the C++ compiler makes to construct a member array. */
static __inline__ void cCockGameOver__ctor(cCockGameOver *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041DF60);
    cIDBase(&self->base2);
    {
        CustomIDWork *part = self->cw;
        int i;

        for (i = COCKGAMEOVER_CW_NUM - 1; i != -1; i--) {
            CustomIDWork__ctor(part);
            part++;
        }
    }
}

static __inline__ void cCockLoading__ctor(cCockLoading *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041E0F0);
}

static __inline__ void cCockPlBar__ctor(cCockPlBar *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041E620);
    cIDBase(&self->gauge);
    cIDBase(&self->frame);
    cIDBase(&self->extra);
}

static __inline__ void cCockRader__ctor(cCockRader *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041E6C8);
    cIDBase(&self->unk4B0);
    cIDBase(&self->unk500);
    cIDBase(&self->unk550);
}

static __inline__ void cCockEmBar__ctor(cCockEmBar *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041DE90);
    cIDBase(&self->part[0].base);
    cIDBase(&self->part[1].base);
    cIDBase(&self->part[2].base);
    cIDBase(&self->part[3].base);
}

/* cIDBaseScreen (a project name) is retail's cCockRoulette: its table D_0041E7F8 is stored here. */
static __inline__ void cCockRoulette__ctor(cIDBaseScreen *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041E7F8);
    {
        cIDBaseScreenRow *part = self->row;
        int i;

        for (i = SCR_ROW_NUM - 1; i != -1; i--) {
            cIDBase(&part->id);
            part++;
        }
    }
    /* cast: the screen origin is a cVec here, its constructor writes all four words */
    cVec__ctor((cVec *)&self->pos);
    cIDBase(&self->extraA.id);
    cIDBase(&self->extraB.id);
}

static __inline__ void cCockActButton__ctor(cCockActButton *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041DC20);
    /* cast: x, y and the 8 bytes after them are one cVec */
    cVec__ctor((cVec *)&self->x);
}

static __inline__ void cCockAlert__ctor(cCockAlert *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041DC80);
}

static __inline__ void cCockMess__ctor(cCockMess *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041E138);
}

static __inline__ void cCockGetPoint__ctor(cCockGetPoint *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041DFB0);
    {
        cCockGetPointMark *part = self->rec;
        int i;

        for (i = MARKER_NUM - 1; i != -1; i--) {
            cIDBase(&part->id);
            part++;
        }
    }
}

static __inline__ void cCockItem__ctor(cCockItem *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041E038);
    cIDBase(&self->ticketBase);
}

static __inline__ void cCockTutorial__ctor(cCockTutorial *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041E9B8);
}

static __inline__ void cCockPrintData__ctor(cCockPrintData *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041E668);
    cIDBase(&self->base2);
}

static __inline__ void cCockScroll__ctor(cCockScroll *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041E8C0);
    cIDBase(&self->part2);
}

static __inline__ void cCockBossBar__ctor(cCockBossBar *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041DE48);
}

static __inline__ void cCockMiddleBoss__ctor(TrackSet *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041E548);
    {
        TrackSlot *part = self->slot;
        int i;

        for (i = TRACK_SLOT_NUM - 1; i != -1; i--) {
            cIDBase(&part->base);
            part++;
        }
    }
    {
        TrackRow *part = self->unk270;
        int i;

        for (i = TRACK_SLOT_NUM - 1; i != -1; i--) {
            cVec__ctor(&part->pos);
            part++;
        }
    }
}

static __inline__ void cCockLastBossBar__ctor(cCockLastBossBar *self)
{
    cCockBase__ctor(self);
    cCock__setVt(self, D_0041E0A0);
}

/* Construct every display of the DispMgr and return it. */
__attribute__((section(".text.func_00141678")))
DispMgr *func_00141678(DispMgr *self)
{
    cCockGameOver__ctor(&self->gameOver);
    cCockLoading__ctor(&self->nowLoading);
    cCockPlBar__ctor(&self->plBar);
    cCockRader__ctor(&self->rader);
    cCockEmBar__ctor(&self->emBar);
    cCockRoulette__ctor(&self->screen);
    cCockActButton__ctor(&self->actButton);
    cCockAlert__ctor(&self->alert);
    cCockMess__ctor(&self->mess);
    cCockGetPoint__ctor(&self->getPoint);
    cCockItem__ctor(&self->item);
    cCockTutorial__ctor(&self->tutorial);
    cCockPrintData__ctor(&self->gold);
    cCockScroll__ctor(&self->scroll);
    cCockBossBar__ctor(&self->bossBar);
    cCockMiddleBoss__ctor(&self->track);
    cCockLastBossBar__ctor(&self->lastBossBar);
    return self;
}
