/* sn-2.95.3-136 matched TU. */

#include "godhand/bitWord.h"
#include "godhand/cCoreSave.h"
#include "godhand/cActionButton.h"
#include "godhand/vu0.h"
#include "godhand/cVec.h"
#include "godhand/cNode.h"
#include "godhand/scrollLayer.h"
#include "godhand/cCockBossBar.h"
#include "godhand/cIDBase.h"
#include "godhand/cGameObj.h"
#include "godhand/cOmBase.h"
#include "godhand/gameWork.h"
#include "godhand/rand.h"
#include "godhand/unkObj.h"
#include "godhand/ptrVec.h"

extern void func_001F7820(void *mgr, void *ent);
extern void cNode_clearActiveRecursive(void *self);

/* Draw the boss bar when it has its data and a boss whose hpMax is set, is ready, neither game
 * flag stops the displays and the save state's bit 0 is clear. */
__attribute__((section(".text.IdDrawObj_transIfShown")))
void IdDrawObj_transIfShown(cCockBossBar *self)
{
    if (self->data == 0) return;
    if (self->boss == 0) return;
    if (TestBitOf(GAMEWORK_AT(flags), GAMEWORK_HIDE_UI_BIT)) return;
    if (GAMEWORK_AT(unk58C) & GAMEWORK_58C_BIT31) return;
    if (self->boss->hpMax == 0) return;
    if ((self->flags & COCKBOSSBAR_F_READY) == 0) return;
    if (cCoreSave_getStateBit0(&D_00569B70) != 0) return;
    cIDBase_trans(&self->base);
}

#define LAYER_A  0x1E
#define LAYER_B  0x1F
#define MODE_START  0
#define MODE_END    0xD
#define SCALE_START 0.0f
#define SCALE_END   101.0f

/* Hide both scroll layers when the progress value reaches the end of mode 0 (0.0) or mode 13 (101.0). */
__attribute__((section(".text.ScrollLayer_hideAtEnd")))
void ScrollLayer_hideAtEnd(int mode, float value)
{
    switch (mode) {
    case MODE_START:
        if (value == SCALE_START) {
            displayScrollLayer(LAYER_A, 0);
            displayScrollLayer(LAYER_B, 0);
        }
        break;
    case MODE_END:
        if (value == SCALE_END) {
            displayScrollLayer(LAYER_A, 0);
            displayScrollLayer(LAYER_B, 0);
        }
        break;
    }
}

#define LEVEL_ALWAYS  3                 /* levels below this always succeed */

/* Chance roll: levels 0..2 always succeed, higher levels succeed one time in the level's divisor. */
__attribute__((section(".text.Level_rollChance")))
int Level_rollChance(int unused, int level)
{
    RndRateTbl tbl = D_00427CD8;

    if (level < LEVEL_ALWAYS) {
        return 1;
    }
    return Rnd() % tbl.rate[level] == 0;
}

/* Offsets of entry words the header does not name yet. */
#define ACTBTN_ENT_UNK0C  0xC
#define ACTBTN_ENT_INDEX  0x2C
#define ACTBTN_ENT_WORD(ent, off)  (*(int *)((char *)(ent) + (off)))

/* Reset an entry to an unused prompt: register it with the manager, drop the in-use bit and clear every field. */
__attribute__((section(".text.cActionButtonEnt_reset")))
void cActionButtonEnt_reset(cActionButtonEnt *self)
{
    func_001F7820(&D_00568288, self);
    self->flags &= ~ACTBTN_ENT_USED;
    ACTBTN_ENT_WORD(self, ACTBTN_ENT_UNK0C) = 1;
    self->life = ACTBTN_DEFAULT_LIFE - 1;
    ACTBTN_ENT_WORD(self, ACTBTN_ENT_INDEX) = 0x1F;
    self->unk10 = 0;
    self->unk14 = 0;
    self->priority = 0;
    self->kind = 0;
    self->unk20 = 0;
    self->matrix = 0;
    self->counter = 0;
    self->cmdNum = 0;
    self->step = 0;
    self->frames = 0;
    self->state = 0;
    self->cmdTbl = 0;
    self->idTbl = 0;
    self->argTbl = 0;
}

/* Set the node's translation to `pos` relative to its parent's position (zero when it has no parent). */
__attribute__((section(".text.cNode_setTranslationFromParent")))
void cNode_setTranslationFromParent(void *self, cVec *pos)
{
    cVec parentPos;
    CVEC_TEMPS;
    void *parent;

    cNode_clearActiveRecursive(self);
    CVEC_ZERO(parentPos);
    parent = func_002B5E50(self);
    if (parent != 0) {
        func_002B60D0(&ret_, parent);
        CVEC_FROM_RET(parentPos);
    }
    CVEC_SUB(pos, &parentPos);
    func_002B6230(self, &ret_);
}

#define ACTOR_ITEM_FIRST  0x300         /* item actor ids are 0x300..0x4FF */
#define ACTOR_ITEM_END    0x500

/* 1 when lo <= k < hi. k >= lo goes into an int of its own, tested with xori and beqz (0x2DDE38,
 * 0x2DDE3C); the inrange of 0012cf70.c and others tests it in place. The result is long: masked
 * with 0xFF where it is used (0x2DDE4C). */
static __inline__ long itemInRange(unsigned short k, int lo, int hi)
{
    long in = 0;
    int ok = k >= lo;

    if (ok) {
        int below = k < hi;

        in = below;
    }
    return in;
}

/* Count the item objects in the room for which func_001B8030 answers 1. */
__attribute__((section(".text.getItemNumInRoom")))
int getItemNumInRoom(void)
{
    int n = 0;
    char **p;
    unsigned short k;

    /* (char **): the list entries are objects, read here by raw offsets */
    for (p = (char **)D_00754C58.v->begin; p != (char **)D_00754C58.v->end; p++) {
        k = *(unsigned short *)(*p + 0x2FE);
        if (itemInRange(k, ACTOR_ITEM_FIRST, ACTOR_ITEM_END) & 0xFF) {
            if (func_001B8030((cGameObj *)*p) == 1) {   /* the entry as an object */
                n++;
            }
        }
    }
    return n;
}
