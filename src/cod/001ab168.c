/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cDamageUnit.h"
#include "godhand/cOmBase.h"
#include "godhand/motion.h"
#include "godhand/cOmOpenClose.h"

typedef struct cOmAttackLevels {
    int v[6];
} cOmAttackLevels;

extern cOmAttackLevels D_00427C90;
extern cOmAttackLevels D_00427CA8;

struct ChanceObj;

extern void cDamageUnit_SetDamageCollFlashActiveById(char *unit, int id, int on, short time);
extern void cObjBase_addNullSpeed(cObjBase *self, float scale);
extern void cObjBase_addNullSpeed_Rotation(cObjBase *self, float scale);
extern int Level_rollChance(int unused, int level);
extern int cOmBase_rollChance(struct ChanceObj *self, int level);
extern int func_001AE700(void *a0);

/* The attack (mode 1), by base.step. 0 starts attack stepArg's first motion
 * and a wind-up count (D_00427CA8 by game level, clamped to 5), which sets
 * OPENCLOSE_OPENING when it runs out. When the first motion ends, 1 rolls:
 * Level_rollChance goes on to the middle motion for D_00427C90's count of
 * frames (2, then 3), cOmBase_rollChance repeats the first motion (with a
 * new stepArg from func_001AE700 when unk9A0 is set), and otherwise the last
 * motion starts (4). The damage units are on from the middle or last motion;
 * 4 turns them off after 61 frames or when the motion ends, then sets timer
 * to 60 and goes back to mode 0. Step 1 also flashes the attack volume at
 * power 40 while seqFlags bit 0 is set, and the repeat path sets
 * OPENCLOSE_NO_CHANCE and clears OPENCLOSE_OPENING. */
__attribute__((section(".text.func_001AB168")))
void func_001AB168(cOmOpenClose *self)
{
    /* Each slot is read as retail does: the pack's offset word plus the pack
     * address (COBJ_PACK_ENTRY), at each of the 18 slots. */
    int mot0[3] = {
        COBJ_PACK_ENTRY(&self->base, 0x10),
        COBJ_PACK_ENTRY(&self->base, 0x1C),
        COBJ_PACK_ENTRY(&self->base, 0x28),
    };
    int mot1[3] = {
        COBJ_PACK_ENTRY(&self->base, 0x14),
        COBJ_PACK_ENTRY(&self->base, 0x20),
        COBJ_PACK_ENTRY(&self->base, 0x2C),
    };
    int mot2[3] = {
        COBJ_PACK_ENTRY(&self->base, 0x18),
        COBJ_PACK_ENTRY(&self->base, 0x24),
        COBJ_PACK_ENTRY(&self->base, 0x30),
    };
    int seq0[3] = {
        COBJ_PACK_ENTRY(&self->base, 0x44),
        COBJ_PACK_ENTRY(&self->base, 0x48),
        COBJ_PACK_ENTRY(&self->base, 0x4C),
    };
    int seq1[3] = {
        COBJ_PACK_ENTRY(&self->base, 0x5C),
        COBJ_PACK_ENTRY(&self->base, 0x60),
        COBJ_PACK_ENTRY(&self->base, 0x64),
    };
    int seq2[3] = {
        COBJ_PACK_ENTRY(&self->base, 0x50),
        COBJ_PACK_ENTRY(&self->base, 0x54),
        COBJ_PACK_ENTRY(&self->base, 0x58),
    };
    int lvl = cCoreSave_getGameLevel(&D_00569B70);
    cOmAttackLevels tbl1 = D_00427C90;
    cOmAttackLevels tbl2 = D_00427CA8;

    if (lvl > 5) {
        lvl = 5;
    }

    switch (self->base.step) {
    case 0:
        self->flags &= ~OPENCLOSE_NO_CHANCE;
        self->unk9DC = tbl2.v[lvl];
        func_002A8578(self, mot0[self->base.stepArg], seq0[self->base.stepArg], 10, 0.0f, 0, 0);
        self->base.step++;
        /* fallthrough */
    case 1:
        self->unk9DC--;
        if (self->unk9DC < 0) {
            self->unk9DC = 0;
            self->flags |= OPENCLOSE_OPENING;
        }
        if ((self->base.seqFlags & 1) && self->give != 0) {
            self->give->power = 40;
            /* (char *): the callee is declared on char *, as in 001ab730.c */
            cDamageUnit_SetDamageCollFlashActiveById((char *)self->give, self->attackGiveId, 1, 1);
        }
        if (moveMotion(self) != 0) {
            /* (int): Level_rollChance's first parameter is an unread int
             * (0013cf20.c); (struct ChanceObj *): cOmBase_rollChance takes
             * 00139910.c's local record */
            if (Level_rollChance((int)self, lvl) != 0) {
                self->base.step = 2;
                self->unk9D8 = tbl1.v[lvl];
            } else if (cOmBase_rollChance((struct ChanceObj *)self, lvl) != 0) {
                if (self->unk9A0 != 0) {
                    self->base.stepArg = func_001AE700(self->unk9A0);
                }
                self->flags = (self->flags | OPENCLOSE_NO_CHANCE) & ~OPENCLOSE_OPENING;
                self->unk9DC = tbl2.v[lvl];
                func_002A8578(self, mot0[self->base.stepArg], seq0[self->base.stepArg], 10, 0.0f, 0, 0);
            } else {
                cDamageUnit_SetDamageCollActive(self->unk604, 1);
                self->vol[self->base.stepArg]->flags |= 1;
                func_002A8578(self, mot2[self->base.stepArg], seq2[self->base.stepArg], 10, 0.0f, 0, 0);
                self->base.step = 4;
            }
        }
        /* (cObjBase *): an upcast */
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        break;

    case 2:
        cDamageUnit_SetDamageCollActive(self->unk604, 1);
        self->vol[self->base.stepArg]->flags |= 1;
        func_002A8578(self, mot1[self->base.stepArg], seq1[self->base.stepArg], 10, 0.0f, 0, 0);
        self->base.step++;
        /* fallthrough */
    case 3:
        moveMotion(self);
        cObjBase_addNullSpeed_Rotation((cObjBase *)self, 1.0f);
        cObjBase_addNullSpeed((cObjBase *)self, 1.0f);
        self->unk9D8--;
        if (self->unk9D8 < 0) {
            self->unk9D8 = 0;
            func_002A8578(self, mot2[self->base.stepArg], seq2[self->base.stepArg], 10, 0.0f, 0, 0);
            self->base.step++;
        }
        break;

    case 4:
        if (self->unk9E8++ >= 61) {
            cDamageUnit_SetDamageCollActive(self->unk604, 0);
            self->vol[self->base.stepArg]->flags &= ~1;
        }
        if (moveMotion(self) != 0) {
            self->unk9E8 = 0;
            cDamageUnit_SetDamageCollActive(self->unk604, 0);
            self->vol[self->base.stepArg]->flags &= ~1;
            self->timer = 60;
            self->base.mode = 0;
            self->base.phase = 0;
            self->base.step = 0;
            self->base.stepArg = 0;
        }
        break;
    }
}
