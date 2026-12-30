/* sn-2.95.3-136 matched TU. */

#include "godhand/SlotUi.h"
#include "godhand/CustomIDWork.h"
#include "godhand/DispMgr.h"
#include "godhand/DogRace.h"
#include "godhand/globals.h"
#include "godhand/heapArena.h"
#include "godhand/gameWork.h"
#include "godhand/CustomIDPanel.h"

extern void func_001E7470(SlotUi *self, int mark, int show);
extern void func_001E7538(SlotUi *self, int mark, int show);
extern void __builtin_delete(void *p);
extern int FindFreeSlotIndex_140C58(DispMgr *mgr);

/* Show or hide marks: index SLOTUI_MARK_NUM (or SLOTUI_BET_NUM for the bet
 * group) means every entry of the group. */



/* Hides every mark and bet mark, then shows the first and last mark. */
__attribute__((section(".text.SlotUi_showEndMarks")))
void SlotUi_showEndMarks(SlotUi *self)
{
    func_001E7470(self, SLOTUI_MARK_NUM, 0);
    func_001E7538(self, SLOTUI_BET_NUM, 0);
    func_001E7470(self, 0, 1);
    func_001E7470(self, SLOTUI_MARK_NUM - 1, 1);
}

/* A part's size is the sum of two measurements asked of its child object
 * through the child's method table. */
typedef struct ChildVt {
    char unk00[0x10];
    cVtEnt first;                       /* 0x10 */
    char unk18[8];
    cVtEnt second;                      /* 0x20 */
} ChildVt;

typedef struct Part2BA7B8 {
    char unk000[0xE4];
    float size;                         /* 0x0E4 */
    char unk0E8[0x100 - 0xE8];
    ChildVt *child;                     /* 0x100 method table of the child */
} Part2BA7B8;

__attribute__((section(".text.func_002BA7B8")))
void func_002BA7B8(Part2BA7B8 *self)
{
    /* casts: cVtEnt's pfn is untyped; both methods return a float */
    float a = ((float (*)(void *))self->child->second.pfn)
        ((char *)self + self->child->second.delta);
    float b = ((float (*)(void *))self->child->first.pfn)((char *)self + self->child->first.delta);
    self->size = a + b;
}

typedef struct Obj2D5708 {
    char unk00[0x10];
    int *node;                          /* 0x10 heap node, 0 when none; word -8 is its heap */
    char unk14[0x54 - 0x14];
    void *vt;                           /* 0x54 */
} Obj2D5708;

/* Destructor: resets the method table, frees the heap node and, when the
 * low bit of `flags` is set, frees the object itself. */
__attribute__((section(".text.func_002D5708")))
void func_002D5708(Obj2D5708 *self, int flags)
{
    self->vt = D_0044D1E8;
    if (self->node != 0) {
        cHeap_free(cHeap_ownerOf(self->node), self->node);
    }
    if (flags & 1) {
        __builtin_delete(self);
    }
}

/* Hides the start panel's elements 0..3 and ends its intro. */
__attribute__((section(".text.Panel_hideIcons")))
void Panel_hideIcons(DogRaceUi *self)
{
    CustomIDWork_SetDisp(&self->elem[0], 0);
    CustomIDWork_SetDisp(&self->elem[1], 0);
    CustomIDWork_SetDisp(&self->elem[2], 0);
    CustomIDWork_SetDisp(&self->elem[3], 0);
    self->introStep = 0;
    self->flags &= ~DOGRACE_UI_F_INTRO;
}

/* Registers `sub` of the given kind in the first free slot. 1 if there was
 * one, 0 if the table is full. */
__attribute__((section(".text.DispMgr_registerSub")))
int DispMgr_registerSub(DispMgr *mgr, void *sub, int kind)
{
    int no = FindFreeSlotIndex_140C58(mgr);
    if (no < 0) {
        return 0;
    }
    mgr->slot[no].obj = sub;
    mgr->slot[no].kind = kind;
    return 1;
}

typedef struct Ui13E6E0 {
    cIDBaseObj base;                    /* 0x00 */
    char unk48[0x90 - sizeof(cIDBaseObj)];
    int hasSub;                         /* 0x90 nonzero when the sub id base at 0xB0 is in use */
    char unk94[0xB0 - 0x94];
    cIDBaseObj subBase;                 /* 0xB0 */
} Ui13E6E0;

/* Draws the ui's id bases, the first only when the room id's high byte isn't 0 and the second only
 * when it is in use. Draws nothing while either game flag stops the displays. */
__attribute__((section(".text.Ui_transIdBases")))
void Ui_transIdBases(Ui13E6E0 *self)
{
    if (TestBitOf(GAMEWORK_AT(flags), GAMEWORK_HIDE_UI_BIT)) {
        return;
    }
    if (GAMEWORK_AT(unk58C) & GAMEWORK_58C_BIT31) {
        return;
    }
    /* The high byte alone: retail loads it with lbu (0x13E714). */
    if (((unsigned char *)&GAMEWORK_AT(room))[1]) {
        cIDBase_trans(&self->base);
    }
    if (self->hasSub) {
        cIDBase_trans(&self->subBase);
    }
}
