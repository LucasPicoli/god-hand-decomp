/* sn-2.95.3-136 matched TU. */
#include "godhand/cSubScrMenu.h"
#include "godhand/cCoreSave.h"
#include "godhand/cIDBase.h"
#include "godhand/cRecordIndex.h"
#include "godhand/cScrSpriteDraw.h"
#include "godhand/cWorldTime.h"

#define STATUS_REEL_NUM    0x1F
#define STATUS_MSG_OPTION  0x2000       /* message of option n is this + n */
#define STATUS_MSG_STAGE   0x2005       /* message of stage n is this + n */

/* The glow follows the picture's fade: the alpha of ent[23], scaled to 64, on top of the glow's
 * own alpha. A helper is our guess: cases 1 and 4 have the same code. */
static __inline__ void cSubScrMenu_setGlow(cSubScrMenu *self)
{
    cIDBaseEnt *glow = self->ent[29];

    /* (float), (unsigned char), (int): the alphas are bytes; retail converts them, scales, and
     * converts the sum back (cvt.s.w 0x165CF4, 0x165D14; cvt.w.s 0x165D20). */
    glow->colorBase.c[3] = (int)((float)self->ent[23]->colorBase.c[3] / 128.0f * 64.0f
                                 + (float)(unsigned char)(glow->src->colorBase >> 24));
}

/* Each frame of the status screen: the cursor, the gold, the play time (99:59:59 from 101 hours),
 * the God Reels owned less two, the kills at levels 1, 2, 3 and 5 with their average level times
 * ten, and the number of open photos; ent[30] shows while an open photo's event flag is off. Then
 * the change to the photo picked, on obj.step:
 * 0: starts ent[23] from alpha 0. 1: fades it in, with the glow. 2: waits for the page keys.
 * 3: reads the photo's file. 4: fades ent[23] out. 5: sets the photo's event flag and ends. */
__attribute__((section(".text.func_00165638")))
void func_00165638(cSubScrMenu *self)
{
    unsigned short i;
    unsigned int n;
    unsigned int count;
    unsigned int h;
    unsigned int m;
    unsigned int s;
    unsigned int stageIdx;
    unsigned int rank;

    /* (float): the row height is a short converted to float (cvt.s.w 0x1656A8). */
    self->ent[5]->posY = (float)D_003BD9D8[self->obj.state];
    for (i = 0; i < SUBSCR_MENU_ROWS; i++) {
        self->ent[i]->flags |= IDENT_FLAG_NO_DRAW;
    }
    self->ent[self->obj.state]->flags &= ~IDENT_FLAG_NO_DRAW;
    self->ent[6]->number = cCoreSave_getGold(&D_00569B70);
    self->ent[16]->msg = self->obj.state + STATUS_MSG_OPTION;
    self->ent[17]->msg = self->obj.state + STATUS_MSG_OPTION;
    cWorldTime_getGlobalHMS(&D_0061A990, &self->ent[13]->number,
                            &self->ent[14]->number,
                            &self->ent[15]->number);
    /* (int): retail compares the hours as signed (slti, 0x165770). */
    if ((int)self->ent[13]->number > 100) {
        self->ent[13]->number = 99;
        self->ent[14]->number = 59;
        self->ent[15]->number = 59;
    }

    count = 0;
    for (n = 0; n < STATUS_REEL_NUM; n++) {
        if (cCoreSave_ckGodReel(&D_00569B70, n)) {
            count++;
        }
    }
    self->ent[11]->number = count - 2;
    self->ent[12]->number = 0x1D;
    self->ent[25]->number = cCoreSave_getKillEmNum(&D_00569B70, 1);
    self->ent[26]->number = cCoreSave_getKillEmNum(&D_00569B70, 2);
    self->ent[27]->number = cCoreSave_getKillEmNum(&D_00569B70, 3);
    self->ent[28]->number = cCoreSave_getKillEmNum(&D_00569B70, 5);
    /* The same counter: retail has both in $s5 (0x165778, 0x16587C). With a second variable, 4
     * words differ (of 531). */
    count = cCoreSave_getKillEmNum(&D_00569B70, 1) + cCoreSave_getKillEmNum(&D_00569B70, 2)
          + cCoreSave_getKillEmNum(&D_00569B70, 3) + cCoreSave_getKillEmNum(&D_00569B70, 5);
    /* (float): kill counts are ints converted to float (cvt.s.w 0x1658B8 to 0x165914). */
    rank = ((float)cCoreSave_getKillEmNum(&D_00569B70, 1)
            + (float)cCoreSave_getKillEmNum(&D_00569B70, 2) * 2.0f
            + (float)cCoreSave_getKillEmNum(&D_00569B70, 3) * 3.0f
            + (float)cCoreSave_getKillEmNum(&D_00569B70, 5) * 5.0f)
           / (float)count * 10.0f;
    self->ent[7]->number = rank;
    self->ent[9]->number = D_005FEC58.limit;
    self->ent[10]->number = 0x72;
    self->stageNum = 0;
    cWorldTime_getStageHMS(&D_0061A990, &h, &m, &s);

    self->ent[21]->flags &= ~IDENT_FLAG_NO_DRAW;
    self->ent[30]->flags |= IDENT_FLAG_NO_DRAW;
    for (stageIdx = 0; stageIdx < SUBSCR_MENU_PHOTO_NUM; stageIdx++) {
        /* Each photo's stage is read here and again after the call (0x1659F0, 0x165A08). */
        unsigned short stage = D_0041F718[stageIdx].stage;

        /* (unsigned short): retail masks the number (andi, 0x165A00). */
        if (cCoreSave_ckClearStage(&D_00569B70, (unsigned short)(stage - 1)) == 0 && stage != 1) {
            continue;
        }
        /* The count and the test are in both arms: retail's two arms each load stageNum (0x165A24,
         * 0x165A44) and then share the rest. Written once after them, 13 words differ (of 531). */
        if (cCoreSave_ckClearStage(&D_00569B70, D_0041F718[stageIdx].stage) != 0) {
            self->stageNum++;
            if (cCoreSave_ckEventFlag(&D_00569B70, stageIdx) != 0) {
                continue;
            }
        } else {
            if (m < D_0041F718[stageIdx].minutes && h == 0) {
                continue;
            }
            self->stageNum++;
            if (cCoreSave_ckEventFlag(&D_00569B70, stageIdx) != 0) {
                continue;
            }
        }
        self->ent[30]->flags &= ~IDENT_FLAG_NO_DRAW;
    }
    if (self->stageNum == 0) {
        self->ent[21]->flags |= IDENT_FLAG_NO_DRAW;
    }
    if (self->stageSel == 0 || self->stageShown == 0) {
        self->ent[18]->flags |= IDENT_FLAG_NO_DRAW;
    } else {
        self->ent[18]->flags &= ~IDENT_FLAG_NO_DRAW;
    }

    if (self->stageSel != self->stageShown || self->obj.step != 0) {
        switch (self->obj.step) {
        case 0:
            self->flags |= 1;
            self->ent[23]->colorBase.c[3] = 0;
            self->obj.step++;
        case 1:
            self->ent[23]->colorBase.c[3] += 0x30;
            self->ent[23]->flags &= ~IDENT_FLAG_NO_DRAW;
            if (self->stageSel == 0) {
                self->ent[18]->flags &= ~IDENT_FLAG_NO_DRAW;
            }
            if (self->ent[23]->colorBase.c[3] > 0x80) {
                self->ent[23]->colorBase.c[3] = 0x80;
                self->obj.step++;
            }
            cSubScrMenu_setGlow(self);
            break;
        case 2:
            self->ent[18]->flags |= IDENT_FLAG_NO_DRAW;
            if (self->stageSel == 0) {
                self->ent[18]->flags &= ~IDENT_FLAG_NO_DRAW;
            }
            if (self->wait == 0) {
                self->obj.step++;
            }
            break;
        case 3:
            self->flags |= 2;
            func_002AC9B8(&self->obj.base, self->ent[21], 0);
            if (self->stageSel != 0) {
                if (self->stageShown == 0) {
                    self->ent[18]->flags &= ~IDENT_FLAG_NO_DRAW;
                }
                FileHolder_reload(self, D_0041F718[self->stageSel - 1].file);
                self->ent[18]->tex = self->data;
            }
            self->obj.step++;
        case 4:
            self->ent[23]->flags &= ~IDENT_FLAG_NO_DRAW;
            if (self->stageShown == 0) {
                self->ent[18]->flags &= ~IDENT_FLAG_NO_DRAW;
            }
            if (self->ent[23]->colorBase.c[3] - 0x20 < 0) {
                self->ent[23]->colorBase.c[3] = 0;
                self->obj.step++;
            } else {
                self->ent[23]->colorBase.c[3] -= 0x20;
            }
            cSubScrMenu_setGlow(self);
            break;
        case 5:
            if (self->stageShown == 0) {
                self->ent[18]->flags &= ~IDENT_FLAG_NO_DRAW;
            }
            self->ent[23]->flags |= IDENT_FLAG_NO_DRAW;
            cCoreSave_setEventFlag(&D_00569B70, self->stageSel);
            self->ent[23]->colorBase.c[3] = 0;
            self->obj.step = 0;
            self->stageShown = self->stageSel;
            self->flags &= ~3;
            break;
        }
        if (self->stageSel == self->stageShown && self->stageSel == 0) {
            self->ent[18]->flags |= IDENT_FLAG_NO_DRAW;
        }
    }

    if (--self->wait < 0) {
        self->wait = 0;
    }
    self->ent[19]->number = self->stageSel;
    self->ent[22]->msg = self->stageSel + STATUS_MSG_STAGE;
    /* (float): stageSel and stageNum are chars converted to float (0x165E24, 0x165E34). */
    self->ent[20]->rotSpeed = (float)self->stageSel / ((float)self->stageNum + 1.0f) * 6.2870002f;
    func_001661A0(self);
    cIDBase_move(&self->obj.base);
}
