/* sn-2.95.3-136 matched TU. */
#include "godhand/cOmBase.h"
#include "godhand/cOmea.h"
#include "godhand/cModel.h"
#include "godhand/cGameObj.h"
#include "godhand/cEmManage.h"
#include "godhand/cSnd.h"
#include "godhand/DispMgr.h"
#include "godhand/cCoreSave.h"
#include "godhand/cMessage.h"
#include "godhand/cMessDrawFontCode.h"
#include "godhand/cRecordIndex.h"
#include "godhand/player.h"
#include "godhand/vecInline.h"
#include "godhand/gameWork.h"
#include "godhand/globals.h"

extern int irand(void);
/* Retail's CreateItem__9cEmManageRC4cVec6eObjIdUi; id is an eObjId, which has
 * no C type yet. */
extern cGameObj *cEmManage_CreateItem(cEmManage *self, const cVec *pos, int id, unsigned int arg);
extern void cOme9_setSwell(int a0);
extern int cMessage_deleteMessNo(cMessage *self, unsigned short messNo);
extern void func_002C9B78(int *p, int a, unsigned char b);
extern const int D_004295C0[9];

/* Counts the box timer down one frame; 1 once it has run out. unsigned char,
 * as retail masks the result (andi 0xFF at 0x1BF174, 0x1BF248, 0x1BF2A0);
 * returning int: 15 words off. */
static __inline__ unsigned char cOmea_tick(int *timer)
{
    if (*timer != 0) {
        *timer = *timer - 1;
        return 0;
    }
    return 1;
}

/* Treasure box opening: swing the lid (child 1) open by 10 degrees a frame
 * to -90, then draw a prize from the table: on a roll of 0..4 the first entry
 * the save allows (skills and god reels it lacks, item 6 while flag 0x4000000
 * of D_00747A28 is clear), else entry 8; on 5..9 entry 8, 4 or 5. Items below 0x900 drop at
 * once; an owned reel or skill drops item 0x3D7 instead; a new one is shown
 * over the box, granted after 30 frames and released 120 frames later.
 * Prize 0x3E9 is raised 0.3, scaled 2x, swollen through cOme9_setSwell and
 * waits 90 frames instead of 60.
 * Ends in mode 3. */
__attribute__((section(".text.func_001BEBA0")))
void func_001BEBA0(cOmea *self)
{
    /* retail's dead count store at sp+0, as in 001b4528.c */
    int frame[3];
    int table[9];

    switch (self->base.phase) {
    case 0:
        if (cOmBase_childAt(&self->base, frame, 1) != 0) {
            cOmBase_childAt(&self->base, frame, 1)->rot.x += -0.17453292f;
            if (cOmBase_childAt(&self->base, frame, 1)->rot.x < -1.5707964f) {
                cOmBase_childAt(&self->base, frame, 1)->rot.x = -1.5707964f;
                self->base.phase++;
            }
        }
        break;
    case 1: {
        unsigned int roll;

        cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xFA, (cObj *)self, 0, 0, 0, 0);
        __builtin_memcpy(table, D_004295C0, sizeof table);
        /* unsigned: retail divides with divu (0x1BED64); an int roll:
         * 2 words off. */
        roll = (unsigned int)irand() % 10;
        if (roll < 5) {
            int skill7 = table[7] - 0xA00;
            int skill0 = table[0] - 0xA00;
            int reel1 = table[1] - 0x900;
            int reel2 = table[2] - 0x900;
            int reel3 = table[3] - 0x900;

            if (cCoreSave_getClearNum(&D_00569B70) == 0 && cCoreSave_getSkill(&D_00569B70, skill7) < 0) {
                self->prize = table[7];
            } else if (cCoreSave_getClearNum(&D_00569B70) == 0 && cCoreSave_ckClearStage(&D_00569B70, 3)
                       && cCoreSave_getSkill(&D_00569B70, skill0) < 0) {
                self->prize = table[0];
            } else if ((cCoreSave_getClearNum(&D_00569B70) != 0 && (D_00747A28 & 0x4000000) == 0)
                       || (cCoreSave_ckClearStage(&D_00569B70, 3) && cCoreSave_getClearNum(&D_00569B70) == 0
                           && (D_00747A28 & 0x4000000) == 0)) {
                self->prize = table[6];
            } else if (cCoreSave_getClearNum(&D_00569B70) == 0 && cCoreSave_ckClearStage(&D_00569B70, 3)
                       && cCoreSave_ckGodReel(&D_00569B70, reel1) == 0) {
                self->prize = table[1];
            } else if (cCoreSave_getClearNum(&D_00569B70) == 0 && cCoreSave_ckClearStage(&D_00569B70, 3)
                       && cCoreSave_ckGodReel(&D_00569B70, reel2) == 0) {
                self->prize = table[2];
            } else if (cCoreSave_getClearNum(&D_00569B70) == 0 && cCoreSave_ckClearStage(&D_00569B70, 3)
                       && cCoreSave_ckGodReel(&D_00569B70, reel3) == 0) {
                self->prize = table[3];
            } else {
                self->prize = table[8];
            }
        } else if (roll >= 5 && roll <= 6) {
            /* roll >= 5 is redundant but retail tests the range (addiu -5,
             * sltiu 2 at 0x1BEF40): without it, 17 words off. */
            self->prize = table[8];
        } else if (roll >= 7 && roll <= 8) {
            /* the same for 7 and 8 (addiu -7 at 0x1BEF50): without roll >= 7,
             * 18 words off. */
            self->prize = table[4];
        } else {
            self->prize = table[5];
        }

        if (self->prize < 0x900) {
            cGameObj *item = cEmManage_CreateItem(&D_005864F0, self->base.pos, self->prize, 0);

            if (self->prize == 0x3E9) {
                item->pos->y += 0.3f;
                item->rot.y = self->base.rot.y;
                vec3_set(&item->scale.x, 2.0f, 2.0f, 2.0f);
                /* (int): main defines cOme9_setSwell on an int (0013c618.c);
                 * retail's setSwell__5cOme9 takes the cOme9 */
                cOme9_setSwell((int)item);
                self->timer = 90;
            } else {
                self->timer = 60;
            }
            self->base.phase = 10;
        } else if (self->prize < 0x940) {
            if (cCoreSave_ckGodReel(&D_00569B70, self->prize - 0x900) != 0) {
                cEmManage_CreateItem(&D_005864F0, self->base.pos, 0x3D7, 0);
                self->timer = 60;
                self->base.phase = 10;
            } else {
                self->base.phase++;
            }
        } else if (self->prize < 0xB00) {
            if (cCoreSave_getSkill(&D_00569B70, self->prize - 0xA00) >= 0) {
                cEmManage_CreateItem(&D_005864F0, self->base.pos, 0x3D7, 0);
                self->timer = 60;
                self->base.phase = 10;
            } else {
                self->base.phase++;
            }
        }
        break;
    }
    case 2: {
        cVtEnt *drop;

        self->item = 0;
        /* (cOmBase *): CreateObj returns cGameObj *; kinds 0x3C7 and 0x3C6
         * are cOmBase objects */
        if (self->prize < 0x940) {
            self->item = (cOmBase *)CreateObj(0x3C7, 0xFFFF);
        } else {
            self->item = (cOmBase *)CreateObj(0x3C6, 0xFFFF);
        }
        if (self->item != 0) {
            ((int (*)(void *))self->item->vtable[8].pfn)(CVCALL_THIS(self->item, 8));
            self->item->flags2 &= ~COMBASE_FLAG_HIDDEN;
            /* slot 14 through the drop local, not CVCALL_THIS like slot 8:
             * 21 words off. */
            drop = &self->item->vtable[14];
            ((void (*)(void *, cVec *))drop->pfn)(
                (char *)self->item + drop->delta,
                ((cVec *(*)(void *))self->base.vtable[16].pfn)(CVCALL_THIS(&self->base, 16)));
            if (self->prize < 0x940) {
                self->item->rot.x = 0.7853982f;
                self->item->rot.y = -0.7853982f;
            } else {
                self->item->rot.x = 1.3962634f;
            }
        }
        self->timer = 30;
        self->base.phase++;
        break;
    }
    case 3:
        if (cOmea_tick(&self->timer)) {
            int no = self->prize;

            if (no < 0x940) {
                no -= 0x900;
                cCoreSave_setGodReel(&D_00569B70, no);
                cCockScroll_OnScroll(&Cockpit->scroll, no, 0);
            } else {
                no -= 0xA00;
                /* (int *): 002c9b78.c defines func_002C9B78 on int *, as
                 * its two neighbours */
                func_002C9B78((int *)&D_005FEC58, no, 1);
                cCockScroll_OnScroll(&Cockpit->scroll, no, 1);
            }
            self->timer = 120;
            self->base.phase++;
        }
        if (self->item != 0) {
            self->item->pos->y += 0.18f;
        }
        /* fall through */
    case 4:
        if (cOmea_tick(&self->timer)) {
            if (self->item != 0) {
                /* (char *): player.h declares ReleaseObj on char * (retail's
                 * ReleaseObj__FP4cObj); (cMessage *): cMessDrawFontCode.h
                 * declares D_003C23A4 int */
                ReleaseObj((char *)self->item);
                cMessage_deleteMessNo((cMessage *)D_003C23A4, 0x30F0);
            }
            self->base.phase = 10;
        }
        break;
    case 10:
        if (cOmea_tick(&self->timer)) {
            self->base.phase = 0;
            self->base.mode = 3;
        }
        break;
    }
}
