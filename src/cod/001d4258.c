/* sn-2.95.3-136 matched TU. */
#include "godhand/BlackJack.h"
#include "godhand/cSnd.h"
#include "godhand/cVecType.h"

extern void func_001D6D20(BlackJack *, int);
extern void SetLinkedObjField2B_1D6D68(BlackJack *, int);


/* Dealing-in state: slide both hands into place, then hand control to the next state. */
__attribute__((section(".text.BlackJack_UpdateClearTable")))
void BlackJack_UpdateClearTable(BlackJack *self)
{
    float r;
    float k;
    int i;

    switch (self->phase) {
    case 0:
        func_001D6D20(self, 0);
        SetLinkedObjField2B_1D6D68(self, 0);
        self->bet = 0;
        CustomIDWork_SetNumber_1D5760(self, 0);
        self->timer = 0x14;
        cSnd_SeCall_2CBA48(&D_005FEE00, 2, 0, (cObj *)self->handA[0]->obj, 0, 0, 0, 0);
        self->phase++;
    case 1:
        k = -1.0f;
        r = (20.0f - (float)self->timer) / 20.0f;
        i = 0;
        if (self->dealSlot != 0) {
            float s = -r;
            cVec *t = D_005680F0;
            BlackJackCard **q = &self->handA[0];
            do {
                BlackJackCard *card = *q;
                i++;
                q++;
                *card->obj->pos = s + t->x;
                t++;
            } while (i < self->dealSlot);
        }
        i = 0;
        if (self->dealSlotB != 0) {
            float s = r * k;
            cVec *t = D_00568080;
            BlackJackCard **q = &self->handB[0];
            do {
                BlackJackCard *card = *q;
                i++;
                q++;
                *card->obj->pos = s + t->x;
                t++;
            } while (i < self->dealSlotB);
        }
        if (self->timer != 0) {
            self->timer--;
            break;
        }
        PanelHost_slideSidePanel((struct PanelHost *)self, 3); /* cast: its panel host */
        BlackJack_slidePanel(self, 3);
        func_001D61C0(self, 3);
        self->timer = 0x1E;
        self->phase++;
        break;
    case 2:
        if (self->timer != 0) {
            self->timer--;
            break;
        }
        /* casts: the next four take the table as bytes */
        func_001D5C38((char *)self, 2);
        func_001D5D20((char *)self, 2);
        IdPanel_setSlideState((char *)self, 2);
        PanelWork_setMode((char *)self, 2);
        self->timer = 0x1E;
        self->phase++;
        break;
    case 3:
        if (self->timer == 0) {
            self->phase++;
        } else {
            self->timer--;
        }
        break;
    case 4:
        self->state = 0;
        self->phase = 0;
        break;
    }
}
