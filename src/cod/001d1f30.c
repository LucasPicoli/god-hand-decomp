/* sn-2.95.3-136 matched TU. */
#include "godhand/BlackJack.h"
#include "godhand/Poker.h"      /* Poker_placeCard: the card's virtual set-position call */
#include "godhand/cCoreSave.h"
#include "godhand/cSnd.h"
#include "godhand/vecInline.h"

#define DEAL_FRAMES 20
#define CARD_DEPTH_STEP 0.001f          /* z step between the card slots of a row */

/* The four helpers below are our guess. Where a card starts: 1.0 to the right of its slot. */
static __inline__ void setStartPos(cVec *pos, const cVec *slot)
{
    vec4_set_point(&pos->x, slot->x + 1.0f, slot->y, slot->z);
}

/* Where card i of a hand is laid out: at x 1.0, beside its slot. Retail loads 0.001f and then
 * 1.0f for hand A (0x1D1F98, 0x1D1FA8) but 1.0f first for hand B (0x1D2140, 0x1D214C), so the two
 * hands were written differently; x as a parameter for hand B is our guess at how. */
static __inline__ void setRowPosA(cVec *pos, const cVec *slot, int i)
{
    /* (float): the row index, to step z */
    vec4_set_point(&pos->x, 1.0f, slot->y, slot->z + (float)i * CARD_DEPTH_STEP);
}

static __inline__ void setRowPosB(cVec *pos, float x, const cVec *slot, int i)
{
    /* (float): as above */
    vec4_set_point(&pos->x, x, slot->y, slot->z + (float)i * CARD_DEPTH_STEP);
}

/* Go to phase 0 of another state. */
static __inline__ void BlackJack_setState(BlackJack *self, int state)
{
    self->phase = 0;
    self->state = state;
}

/* Opening deal. Phase 0 puts the preset cards (cardIdA/B) and then random ones for the empty
 * presets at x 1.0 beside their slots, hand A and hand B's first card face up, the rest of hand B
 * face down. Phases 1 and 2 slide the panels and set or clear BLACKJACK_FLAG_CAN_BET. Phases 3 to 7
 * slide two cards of each hand to their slots, alternating A and B. Phase 8 goes to state 0x11 on a
 * blackjack, else to state 6.
 * BLACKJACK_CARD_FACE_DOWN is BlackJack.h's name for bit 0x2 of the card model's objFlags, which
 * cModel_isClip tests to skip the view test (0x14B490). */
__attribute__((section(".text.BlackJack_UpdateOpeningDeal")))
void BlackJack_UpdateOpeningDeal(BlackJack *self)
{
    cVec pos;

    /* casts: BlackJack.h's prototypes take the table, a card slot's address and a card with the
       types their definitions give them */
    switch (self->phase) {
    case 0:
        {
            int i;

            for (i = 0; i < BLACKJACK_HAND_NUM; i++) {
                if (self->cardIdA[i] != BLACKJACK_CARD_NONE) {
                    /* (char *), (int *), (unsigned char *): the definitions' parameter types */
                    func_001D45A0((char *)self, (int *)&self->handA[i], self->cardIdA[i]);
                    func_001D0C98((unsigned char *)self->handA[i], 0);
                    self->handA[i]->obj->flags |= BLACKJACK_CARD_FACE_DOWN;
                    setRowPosA(&pos, &D_005680F0[i], i);
                    Poker_placeCard(self->handA[i]->obj, &pos);
                }
            }
        }
        {
            int i;

            for (i = 0; i < BLACKJACK_HAND_NUM; i++) {
                if (self->cardIdA[i] == BLACKJACK_CARD_NONE) {
                    /* (char *), (int *), (unsigned char *): the definitions' parameter types */
                    func_001D45A0((char *)self, (int *)&self->handA[i], 0xFFFF);
                    func_001D0C98((unsigned char *)self->handA[i], 0);
                    self->handA[i]->obj->flags |= BLACKJACK_CARD_FACE_DOWN;
                    setRowPosA(&pos, &D_005680F0[i], i);
                    Poker_placeCard(self->handA[i]->obj, &pos);
                }
            }
        }
        {
            int i;

            for (i = 0; i < BLACKJACK_HAND_NUM; i++) {
                if (self->cardIdB[i] != BLACKJACK_CARD_NONE) {
                    /* (char *), (int *), (unsigned char *): the definitions' parameter types */
                    func_001D45A0((char *)self, (int *)&self->handB[i], self->cardIdB[i]);
                    if (i == 0) {
                        /* (unsigned char *): the definition's parameter type */
                        func_001D0C98((unsigned char *)self->handB[i], 0);
                    } else {
                        /* (int): the definition's parameter type */
                        func_001D0D90((int)self->handB[i], 0);
                    }
                    self->handB[i]->obj->flags |= BLACKJACK_CARD_FACE_DOWN;
                    setRowPosB(&pos, 1.0f, &D_00568080[i], i);
                    Poker_placeCard(self->handB[i]->obj, &pos);
                }
            }
        }
        {
            int i;

            for (i = 0; i < BLACKJACK_HAND_NUM; i++) {
                if (self->cardIdB[i] == BLACKJACK_CARD_NONE) {
                    /* (char *), (int *), (unsigned char *): the definitions' parameter types */
                    func_001D45A0((char *)self, (int *)&self->handB[i], 0xFFFF);
                    if (i == 0) {
                        /* (unsigned char *): the definition's parameter type */
                        func_001D0C98((unsigned char *)self->handB[i], 0);
                    } else {
                        /* (int): the definition's parameter type */
                        func_001D0D90((int)self->handB[i], 0);
                    }
                    self->handB[i]->obj->flags |= BLACKJACK_CARD_FACE_DOWN;
                    setRowPosB(&pos, 1.0f, &D_00568080[i], i);
                    Poker_placeCard(self->handB[i]->obj, &pos);
                }
            }
        }
        self->timer = DEAL_FRAMES;
        self->phase++;
        break;
    case 1:
        if (self->timer != 0) {
            self->timer--;
            break;
        }
        /* (char *), (struct PanelHost *): the definitions' parameter types */
        func_001D5C38((char *)self, 3);
        func_001D5D20((char *)self, 3);
        IdPanel_setSlideState((char *)self, 3);
        PanelWork_setMode((char *)self, 3);
        PanelHost_slideSidePanel((struct PanelHost *)self, 0);
        BlackJack_slidePanel(self, 0);
        func_001D61C0(self, 0);
        self->timer = DEAL_FRAMES;
        self->phase++;
        break;
    case 2:
        if (self->timer != 0) {
            self->timer--;
            break;
        }
        /* (struct PanelHost *): as above */
        PanelHost_slideSidePanel((struct PanelHost *)self, 2);
        BlackJack_slidePanel(self, 2);
        if (cCoreSave_getGold(&D_00569B70) >= self->bet) {
            self->flags |= BLACKJACK_FLAG_CAN_BET;
            func_001D61C0(self, 2);
        } else {
            self->flags &= ~BLACKJACK_FLAG_CAN_BET;
            func_001D61C0(self, 4);
        }
        self->timer = DEAL_FRAMES;
        self->phase++;
        break;
    case 3:
        if (self->timer != 0) {
            self->timer--;
            break;
        }
        self->handA[self->dealSlot]->obj->flags &= ~BLACKJACK_CARD_FACE_DOWN;
        /* (cObj *) at these sound calls: the card object is a cOmTrump (a cOmBase), and
           BlackJackCardObj is only BlackJack's view of it */
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0, (cObj *)self->handA[self->dealSlot]->obj,
                           0, 0, 0, 0);
        self->timer = DEAL_FRAMES;
        self->phase++;
        break;
    case 4: {
        setStartPos(&pos, &D_005680F0[self->dealSlot]);
        *self->handA[self->dealSlot]->obj->pos =
            ((float)DEAL_FRAMES - (float)self->timer) / (float)DEAL_FRAMES *
                (D_005680F0[self->dealSlot].x - pos.x) + pos.x;
        if (self->timer == 0) {
            self->dealSlot++;
            self->handB[self->dealSlotB]->obj->flags &= ~BLACKJACK_CARD_FACE_DOWN;
            /* (cObj *): as above */
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0, (cObj *)self->handB[self->dealSlotB]->obj,
                               0, 0, 0, 0);
            self->timer = DEAL_FRAMES;
            self->phase++;
        } else {
            self->timer--;
        }
        break;
    }
    case 5: {
        setStartPos(&pos, &D_00568080[self->dealSlotB]);
        *self->handB[self->dealSlotB]->obj->pos =
            ((float)DEAL_FRAMES - (float)self->timer) / (float)DEAL_FRAMES *
                (D_00568080[self->dealSlotB].x - pos.x) + pos.x;
        if (self->timer == 0) {
            self->dealSlotB++;
            self->handA[self->dealSlot]->obj->flags &= ~BLACKJACK_CARD_FACE_DOWN;
            /* (cObj *): as above */
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0, (cObj *)self->handA[self->dealSlot]->obj,
                               0, 0, 0, 0);
            self->timer = DEAL_FRAMES;
            self->phase++;
        } else {
            self->timer--;
        }
        break;
    }
    case 6: {
        setStartPos(&pos, &D_005680F0[self->dealSlot]);
        *self->handA[self->dealSlot]->obj->pos =
            ((float)DEAL_FRAMES - (float)self->timer) / (float)DEAL_FRAMES *
                (D_005680F0[self->dealSlot].x - pos.x) + pos.x;
        if (self->timer == 0) {
            self->dealSlot++;
            self->handB[self->dealSlotB]->obj->flags &= ~BLACKJACK_CARD_FACE_DOWN;
            /* (cObj *): as above */
            cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0, (cObj *)self->handB[self->dealSlotB]->obj,
                               0, 0, 0, 0);
            self->timer = DEAL_FRAMES;
            self->phase++;
        } else {
            self->timer--;
        }
        break;
    }
    case 7: {
        setStartPos(&pos, &D_00568080[self->dealSlotB]);
        *self->handB[self->dealSlotB]->obj->pos =
            ((float)DEAL_FRAMES - (float)self->timer) / (float)DEAL_FRAMES *
                (D_00568080[self->dealSlotB].x - pos.x) + pos.x;
        if (self->timer == 0) {
            self->timer = DEAL_FRAMES;
            self->dealSlotB++;
            self->phase++;
        } else {
            self->timer--;
        }
        break;
    }
    case 8:
        if (func_001D48B0((char *)self) != 0) /* cast: it takes the table as bytes */
            BlackJack_setState(self, 0x11);
        else
            BlackJack_setState(self, 6);
        break;
    }
}
