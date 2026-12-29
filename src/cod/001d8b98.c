/* sn-2.95.3-136 matched TU. */

/* sn-2.95.3-136, as: sn. */
#include "godhand/cSnd.h"
#include "godhand/Poker.h"
#include "godhand/gameWork.h"

extern void func_001DD910(void *a0, int a1);
extern void SetBlendField4BCColor_1DDC60(void *a0, int a1);
extern void func_001DDAB0(void *a0, unsigned char a1, int a2);
extern void CustomIDWork_pulseSlot(char *self, unsigned char slot, int on);
extern void CustomIDPanel_pulseSlotColor(char *self, unsigned char slot, int on);
extern void func_001DDDB0(Poker *a0, unsigned char a1, unsigned char a2);
extern void CustomIDOwner_placeCardKind(void *self, unsigned char kind, int on);
extern void func_001DE050(char *self, int enabled);
extern void func_001DEBF0(char *a0, unsigned char a1, int a2, int a3);
extern void func_001DE858(char *self, unsigned char sel);

/* GameWork's pad words: 0x1B0 holds the buttons pressed this frame, 0x1A0 the repeat edges. */
static __inline__ long Pad_trig(char *gw) { return *(long *)(gw + 0x1B0); }
static __inline__ long Pad_down(char *gw) { return *(long *)(gw + 0x1A0); }
#define PAD_TRIG() Pad_trig((char *)&D_007474A0)
#define PAD_DOWN() Pad_down((char *)&D_007474A0)
#define POKER_HAND_F_HELD 0x2

/* The hold flag, read as retail does: the word zero-extended to 64 bits. */
static __inline__ long Poker_isHeld(BlackJackCard *c)
{
    long f = (unsigned int)c->flags;

    return f >> 1 & 1;
}

/* POKER_HAND_F_MARK, read the same way. */
static __inline__ long Poker_isMarked(BlackJackCard *c)
{
    long f = (unsigned int)c->flags;

    return f >> 2 & 1;
}

/* The state the draw goes to: 8 when the player holds all five cards. */
static __inline__ unsigned char Poker_drawState(Poker *self)
{
    if (Poker_isHeld(self->hand[0]) && Poker_isHeld(self->hand[1])
        && Poker_isHeld(self->hand[2]) && Poker_isHeld(self->hand[3])
        && Poker_isHeld(self->hand[4])) {
        return 8;
    }
    return 7;
}

/* Lift the cursor's card: every hand card back to its row height, the
 * selected one a little above it. */
static __inline__ void Poker_liftCursor(Poker *self)
{
    int i;

    func_001DEBF0((char *)self, self->unk303C, 0, -8);
    for (i = 0; i < POKER_HAND_NUM; i++) {
        cVec *row = &D_00568170[self->unk303C];

        self->hand[i]->obj->pos[1] = row->y;
    }
    {
        BlackJackCard *c = self->hand[self->unk303C];
        cVec *row = &D_00568170[self->unk303C];

        c->obj->pos[1] = row->y + 0.01f;
    }
}

static __inline__ void Poker_unmarkAll(Poker *self)
{
    int i;

    for (i = 0; i < POKER_HAND_NUM; i++) {
        if (Poker_isMarked(self->hand[i])) {
            func_001DEBF0((char *)self, i, 0, 0);
        }
    }
}

/* The hold step of the draw: the player moves the cursor over the hand with
 * left and right, toggles a card's hold flag, and confirms or backs out. */
__attribute__((section(".text.Poker_updateHold")))
void Poker_updateHold(Poker *self)
{
    int i;
    int k;
    BlackJackCard **p;
    unsigned char n;

    switch (self->phase) {
    case 0:
        self->unk303C = 0;
        func_001DD910(self, 1);
        i = 0;
        SetBlendField4BCColor_1DDC60(self, 0);
        self->unk3048 = PartHolder_classify(self);
        for (;  i < POKER_HAND_NUM; i++) {
            BlackJackCard *c;

            /* The barrier raises the card pointer's reference count so the
             * hand walk takes s2 and the counter s3, as retail. */
            do { c = self->hand[i]; } while (0);
            if (Poker_isMarked(c)) {
                func_001DDAB0(self, i, 1);
                CustomIDWork_pulseSlot((char *)self, i, 1);
                CustomIDPanel_pulseSlotColor((char *)self, i, 1);
            }
        }
        for (k = 0; k < POKER_HAND_NUM; k++) {
            func_001DDDB0(self, k, 1);
        }
        CustomIDOwner_placeCardKind(self, self->unk303C, 1);
        func_001DE050((char *)self, 1);
        Poker_liftCursor(self);
        if (self->unk3048 < 8) {
            func_001DE858((char *)self, self->unk3048);
        }
        self->phase++;
        break;
    case 1:
        if (PAD_TRIG() & 0x8800004000000L) {
            if (++self->unk303C >= POKER_HAND_NUM) self->unk303C = 0;
            Poker_unmarkAll(self);
            Poker_liftCursor(self);
            CustomIDOwner_placeCardKind(self, self->unk303C, 1);
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, 0x15F, -1, -1, 0, 0);
        } else if (PAD_TRIG() & 0x4400008000000L) {
            if (--self->unk303C < 0) self->unk303C = 4;
            Poker_unmarkAll(self);
            Poker_liftCursor(self);
            CustomIDOwner_placeCardKind(self, self->unk303C, 1);
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, 0x15F, -1, -1, 0, 0);
        }
        if (PAD_TRIG() & 0x2200002000000L) {
            Poker_unmarkAll(self);
            {
                int j;

                for (j = 0; j < POKER_HAND_NUM; j++) {
                    cVec *row = &D_00568170[self->unk303C];

                    self->hand[j]->obj->pos[1] = row->y;
                }
            }
            CustomIDOwner_placeCardKind(self, self->unk303C, 0);
            func_001DD910(self, 0);
            SetBlendField4BCColor_1DDC60(self, 1);
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, 0x15F, -1, -1, 0, 0);
            self->phase++;
        } else if (PAD_DOWN() & 0x10000000) {
            BlackJackCard *c = self->hand[self->unk303C];
            if (Poker_isHeld(c)) {
                c->flags &= ~POKER_HAND_F_HELD;
                func_001DDDB0(self, self->unk303C, 1);
            } else {
                c->flags |= POKER_HAND_F_HELD;
                func_001DDDB0(self, self->unk303C, 2);
            }
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, 0x15E, -1, -1, 0, 0);
        }
        break;
    case 2:
        if (PAD_TRIG() & 0x1100001000000L) {
            CustomIDOwner_placeCardKind(self, self->unk303C, 1);
            Poker_unmarkAll(self);
            Poker_liftCursor(self);
            func_001DD910(self, 1);
            SetBlendField4BCColor_1DDC60(self, 0);
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, 0x15F, -1, -1, 0, 0);
            self->phase--;
        } else if (PAD_DOWN() & 0x10000000) {
            for (i = 0; i < POKER_HAND_NUM; i++) {
                func_001DDAB0(self, i, 0);
                CustomIDWork_pulseSlot((char *)self, i, 0);
                CustomIDPanel_pulseSlotColor((char *)self, i, 0);
                func_001DEBF0((char *)self, i, 0, 0);
                {
                    cVec *row = &D_00568170[i];

                    self->hand[i]->obj->pos[1] = row->y;
                }
            }
            func_001DE858((char *)self, 0xFF);
            SetBlendField4BCColor_1DDC60(self, 0);
            self->unk303C = 0;
            CustomIDOwner_placeCardKind(self, self->unk303C, 0);
            for (k = 0; k < POKER_HAND_NUM; k++) {
                func_001DDDB0(self, k, 0);
            }
            n = Poker_drawState(self);
            self->phase = 0;
            do { self->state = n; } while (0);
            cSnd_SeCall_2CB8A0(&D_005FEE00, 0, 0x15E, -1, -1, 0, 0);
        }
        break;
    }
}
