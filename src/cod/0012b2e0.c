/* sn-2.95.3-136 matched TU. */

#include "godhand/cCoreSave.h"
#include "godhand/cRecordIndex.h"
#include "godhand/cMessage.h"
#include "godhand/cOmWeapon.h"
#include "godhand/heapList.h"
#include "godhand/ScenarioCursor.h"
#include "godhand/pl00.h"

extern int cOmWeapon_SetDamage(struct cOmWeapon *self, int dt);
extern void func_002B2400(cMessageWin *win);
extern void BufHolder_deletingDtor(void *entry, int mode);
extern void __builtin_delete(void *p);

/* True when the skill that slot i of the index points at is at level 1.
 * False while the index has no table. */
__attribute__((section(".text.cRecordIndex_isSlotSkillLevel1")))
int cRecordIndex_isSlotSkillLevel1(cRecordIndex *self, int i)
{
    if (self->table == 0)
        return 0;
    return cCoreSave_getSkill(&D_00569B70, self->index[i]) == 1;
}

/* Take damage off the carried weapon (sub698); when that wrecks it, break it and let go. */
__attribute__((section(".text.WeaponCarrier_damageHeldWeapon")))
void WeaponCarrier_damageHeldWeapon(pl00 *self, int damage)
{
    /* (cOmWeapon *): sub698 is typed cGameObj *; it holds weapons and partners */
    if (self->sub698 != 0 && cOmWeapon_SetDamage((cOmWeapon *)self->sub698, damage) != 0) {
        cOmWeapon_SetBreak((cOmWeapon *)self->sub698);
        self->sub698 = 0;
    }
}

#define CMESSAGEWIN_MESSNO_OFFSET 0x2C  /* byte: message number shown in the window */

/* Close every open window that shows message messNo. */
__attribute__((section(".text.cMessage_closeMessNo8")))
void cMessage_closeMessNo8(cMessage *self, int messNo)
{
    cMessageWin *win;
    unsigned char no = messNo;

    for (win = self->head; win != 0; win = win->next) {
        if (*(unsigned char *)((char *)win + CMESSAGEWIN_MESSNO_OFFSET) == no)
            func_002B2400(win);
    }
}

extern void func_002A9800(HeapList *list, void *entry);

/* Destroy entry (mode 2), count it, then hand it back to the list. */
__attribute__((section(".text.EntCounter_releaseEntry")))
void EntCounter_releaseEntry(HeapList *list, void *entry)
{
    if (entry != 0) {
        list->freeNum++;
        BufHolder_deletingDtor(entry, 2);
        func_002A9800(list, entry);
    }
}

#define SLOT_NUM 8

/* An owner of eight heap objects at 0x74. */
typedef struct SlotOwner {
    char unk00[0x74];
    void *slot[SLOT_NUM];               /* 0x74 */
} SlotOwner;

/* Free each of the eight objects and clear its handle. */
__attribute__((section(".text.SlotOwner_freeSlots")))
void SlotOwner_freeSlots(SlotOwner *self)
{
    unsigned int i;

    for (i = 0; i < SLOT_NUM; i++) {
        if (self->slot[i] != 0) {
            __builtin_delete(self->slot[i]);
            self->slot[i] = 0;
        }
    }
}

#define STEP_KIND_A 1
#define STEP_KIND_B 2

extern void ScenarioCursor_reinitStep2(ScenarioCursor *rec);
extern void func_002BF518(ScenarioCursor *rec);

/* Run the handler for the cursor's step; other steps do nothing. */
__attribute__((section(".text.StepRec_runKindHandler")))
void StepRec_runKindHandler(ScenarioCursor *rec)
{
    switch (rec->step) {
    case STEP_KIND_A:
        ScenarioCursor_reinitStep2(rec);
        break;
    case STEP_KIND_B:
        func_002BF518(rec);
        break;
    }
}
