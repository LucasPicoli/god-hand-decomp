/* sn-2.95.3-136 matched TU. */

#include "godhand/cEmManage.h"
#include "godhand/cCamera.h"
#include "godhand/cCoreSave.h"
#include "godhand/cGameObj.h"
#include "godhand/cModel.h"
#include "godhand/cModelFn.h"
#include "godhand/cSnd.h"
#include "godhand/cVec.h"
#include "godhand/globals.h"
#include "godhand/player.h"
#include "godhand/rand.h"


/* Nonzero on the hard difficulty. With the compare in the two ifs instead, 4 words differ. */
static __inline__ int isHard(void)
{
    return cCoreSave_getGameDifficulty(&D_00569B70) == 2;
}

/* Creates the item for request kind half a unit above pos, with the player's rotation (0x3BC half a
 * turn further), plays sound 0xFA and returns the item. func_00292048 turns the request into a
 * kind first; from game level 3, ITEM_HP_FULL becomes ITEM_HP_50 half the time.
 * ITEM_STANDIN_EM enters a stand-in enemy, if one is loaded, and returns 0.
 * ITEM_RANDOM drops when a roll below limit is at most 10 times the misses so far, scaled by the
 * game level: 1 time in limit after a drop. mode 2 always drops. A miss returns 0 three times in
 * four; the fourth gives 200 gold and clears the misses, as a drop does.
 * A drop, ITEM_DRAW and a kind that CreateObj returned 0 for all draw a kind at random. When
 * CreateObj returns 0 for that one too, so does this. */
__attribute__((section(".text.cEmManage_CreateItem")))
cGameObj *cEmManage_CreateItem(cEmManage *self, const cVec *pos, int kind, unsigned int mode)
{
    cGameObj *obj = 0;
    int request = kind; /* with request as the parameter and kind the local, 447 words differ */
    int chance;
    unsigned int limit;
    int pick;
    float r;
    cVec at;

    kind = func_00292048(self, request);
    if (kind == ITEM_STANDIN_EM) {
        func_00292C28(self, pos);
        return 0;
    }
    if (kind == ITEM_HP_FULL && cCoreSave_getGameLevel(&D_00569B70) >= 3 && (irand() & 1)) {
        kind = ITEM_HP_50;
    }
    if (kind == ITEM_RANDOM) {
        chance = self->dropMiss * 10;
        switch (cCoreSave_getGameLevel(&D_00569B70)) {
        case 1: /* without this label cc1 emits no jump table: 456 for 450 instructions */
        default:
            /* retail converts to float and back here too: without this line, 446 for 450
             * instructions */
            chance = chance * 1.0f;
            break;
        case 2:
            chance = chance * 0.9f;
            break;
        case 3:
            /* the same as case 4, but retail has both (0x29250C, 0x29252C): with one body, 442 for
             * 450 instructions */
            chance = chance * 0.8f;
            break;
        case 4:
            chance = chance * 0.8f;
            break;
        case 5:
            chance = chance * 0.65f;
            break;
        }
        /* 40 after four continues in the room (D_005CAC94, cGame's unk004: 0x13D968, cleared at
         * 0x2A5F70) or on difficulty 0, but not on hard */
        limit = 50;
        if (!isHard() && (D_005CAC94 >= 4 || cCoreSave_getGameDifficulty(&D_00569B70) == 0)) {
            limit = 40;
        }
        if (mode != 2 && chance < irand() % limit) {
            self->dropMiss++;
            if (irand() & 3) {
                return 0;
            }
            /* through pick: with the expression in the call, 2 words differ */
            pick = mode != 0 ? ITEM_GOLD_200 : ITEM_GOLD_200_B;
            obj = CreateObj(pick, 0xFFFF);
        }
        self->dropMiss = 0;
    } else if (kind != ITEM_DRAW) {
        obj = CreateObj(kind, 0xFFFF);
        switch (kind) {
        case ITEM_GOD_REEL:
        case ITEM_SKILL:
        case ITEM_GOLD_BOX:
            /* what it holds; retail stores it before it tests obj for 0 (0x292644) */
            obj->dropItem = request;
            break;
        }
    }

    if (obj == 0) {
        /* 50% health, 35% god items, 5% heat, 10% the player timer */
        pick = ITEM_HP_20;
        r = fRand0_1();
        if (r >= 0.5f) {
            pick = ITEM_GOD_1;
        }
        if (r >= 0.85f) {
            pick = ITEM_HEAT;
        }
        if (r >= 0.9f) {
            pick = ITEM_PL_TIMER;
        }
        if (pick == ITEM_HP_20) {
            /* 55% ITEM_HP_20, 30% ITEM_HP_30, 10% ITEM_HP_50, 5% ITEM_HP_FULL; from game level 3,
             * half of the last are ITEM_HP_50 */
            r = fRand0_1();
            if (r >= 0.55f) {
                pick = ITEM_HP_30;
            }
            if (r >= 0.85f) {
                pick = ITEM_HP_50;
            }
            if (r >= 0.95f) {
                pick = ITEM_HP_FULL;
            }
            if (pick == ITEM_HP_FULL && cCoreSave_getGameLevel(&D_00569B70) >= 3 &&
                (irand() & 1)) {
                pick = ITEM_HP_50;
            }
        }
        if (pick == ITEM_GOD_1) {
            /* 75% one, 20% two, 5% three */
            r = fRand0_1();
            if (r >= 0.75f) {
                pick = ITEM_GOD_2;
            }
            if (r >= 0.95f) {
                pick = ITEM_GOD_3;
            }
        }
        if (pick == ITEM_PL_TIMER) {
            /* only when func_00291010, given range 25, finds a target (an enemy, or an object 0x300
             * to 0x4FF); otherwise ITEM_GOD_1 or ITEM_HP_30, half each */
            CVEC_COPY(at, (cVec *)pos); /* the macro's pointer isn't const; it only reads pos */
            if (func_00291010(self, &at, 0.0f, 25.0f, 3.1415927f, 0, 1, 0) == 0) {
                pick = irand() & 1 ? ITEM_GOD_1 : ITEM_HP_30;
            }
        }
        if (D_005CAC94 >= 4 && !isHard()) {
            /* after four continues, but not on hard: one in five is drawn again, 55% ITEM_HP_20,
             * 30% ITEM_HP_30, 10% ITEM_HP_50 and 5% ITEM_HP_FULL, at any game level */
            if (fRand0_1() >= 0.8f) {
                r = fRand0_1();
                pick = ITEM_HP_20;
                if (r >= 0.55f) {
                    pick = ITEM_HP_30;
                }
                if (r >= 0.85f) {
                    pick = ITEM_HP_50;
                }
                if (r >= 0.95f) {
                    pick = ITEM_HP_FULL;
                }
            }
        } else if (mode != 0) {
            /* one in four becomes gold; with one test of r, 440 for 450 instructions */
            r = fRand0_1();
            if (kind == ITEM_DRAW) {
                if (r >= 0.75f) {
                    pick = ITEM_GOLD_500;
                }
            } else {
                if (r >= 0.75f) {
                    pick = ITEM_GOLD_200;
                }
            }
        } else {
            /* 15% become 1000 gold and 5% 2000 */
            r = fRand0_1();
            if (r >= 0.8f) {
                pick = ITEM_GOLD_1000;
            }
            if (r >= 0.95f) {
                pick = ITEM_GOLD_2000;
            }
        }
        /* the kind drawn last time gives way to one of these two */
        if (self->lastItem == pick) {
            pick = irand() & 1 ? ITEM_HP_20 : ITEM_HP_30;
        }
        obj = CreateObj(pick, 0xFFFF);
        self->lastItem = pick;
    }
    if (obj == 0) {
        return 0;
    }

    /* (char *): the table's deltas are in bytes */
    cGameObj_vt(obj)->initial((char *)obj + cGameObj_vt(obj)->initialDelta);
    CVEC_COPY(at, (cVec *)pos); /* the cast as above */
    at.y += 0.5f;
    /* (char *): the same */
    cGameObj_vt(obj)->setPos((char *)obj + cGameObj_vt(obj)->setPosDelta, &at);
    if (obj->actorId == 0x3BC) {
        cVec_copy3(&obj->rot, &Getplayer()->rot);
        obj->rot.y += 3.1415927f;
        obj->rot.y = Adjust_theta(obj->rot.y);
    } else {
        /* in both arms, as in retail: with one copy before the test, 438 for 450 instructions */
        cVec_copy3(&obj->rot, &Getplayer()->rot);
    }
    cModel_calcParts((cModel *)obj); /* a cGameObj starts with cModel's fields */
    /* a cGameObj starts with cObj's fields */
    cSnd_SeCall_2CBA48(&D_005FEE00, 0, 0xFA, (struct cObj *)obj, 0, 0, 0, 0);
    return obj;
}
