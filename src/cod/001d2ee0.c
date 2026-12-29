/* sn-2.95.3-136 matched TU. */

#include "godhand/BlackJack.h"
#include "godhand/cSnd.h"


#define DEAL_FRAMES 20
#define DEALER_HIT_MAX 0x10

/* Deal the dealer's hand B one card at a time while its total stays under 17. */
__attribute__((section(".text.BlackJack_UpdateDealDealerHandB")))
void BlackJack_UpdateDealDealerHandB(BlackJack *self)
{
    switch (self->phase) {
    case 0:
        self->timer = DEAL_FRAMES;
        self->phase += 1;
        break;
    case 1:
        if (self->timer == 0) {
            self->phase += 1;
            break;
        }
        self->timer -= 1;
        break;
    case 2:
        /* cast: func_001D0C98 takes the card as bytes */
        func_001D0C98((unsigned char *)self->handB[1], 1);
        self->phase += 1;
        break;
    case 3: {
        long f = (unsigned int)self->handB[1]->flags;

        if (((f >> 1) & 1) == 0)
            break;
        self->phase += 1;
        break;
    }
    case 4:
        if (func_001D47E8(self) <= DEALER_HIT_MAX) {
            if (self->dealSlotB < BLACKJACK_HAND_NUM) {
                self->handB[self->dealSlotB]->obj->flags &= ~BLACKJACK_CARD_FACE_DOWN;
                /* cast: as above */
                func_001D0C98((unsigned char *)self->handB[self->dealSlotB], 0);
                cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0, (cObj *)self->handB[self->dealSlotB]->obj, 0, 0, 0, 0);
                self->timer = DEAL_FRAMES;
                self->phase += 1;
                break;
            }
        }
        self->phase = 0;
        self->state = 0xD;
        break;
    case 5: {
        cVec *pos = &D_00568080[self->dealSlotB];
        float t = ((float)DEAL_FRAMES - (float)self->timer) / (float)DEAL_FRAMES;
        float start[4];

        start[0] = pos->x + 1.0f;
        start[1] = pos->y;
        start[2] = pos->z;
        start[3] = 1.0f;
        *self->handB[self->dealSlotB]->obj->pos =
            t * (D_00568080[self->dealSlotB].x - start[0]) + start[0];
        if (self->timer == 0) {
            self->dealSlotB += 1;
            self->phase -= 1;
        } else {
            self->timer -= 1;
        }
        break;
    }
    }
}
