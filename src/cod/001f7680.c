/* sn-2.95.3-136 matched TU. */
#include "godhand/DispMgr.h"
#include "godhand/cActionButton.h"

/* helper names are our guess */
static __inline__ void cCockActButton_setPos(cCockActButton *self, float x, float y)
{
    self->x = x;
    self->y = y;
}

static __inline__ void cCockActButton_on(cCockActButton *self)
{
    self->active |= 1;
}

/* Set up the action button display for one prompt entry: turn it on, pick its element group and
 * screen position (entries 0 to 3 and 16 to 18; any other as entry 0), and set its message
 * number. */
__attribute__((section(".text.func_001F7680")))
void func_001F7680(cActionButton *self, cActionButtonEnt *ent)
{
    cCockActButton_on(&Cockpit->actButton);
    switch (ent->unk20) {
    case 0:
    default:
        Cockpit->actButton.step = 1;
        cCockActButton_setPos(&Cockpit->actButton, 200.0f, 330.0f);
        break;
    case 1:
        Cockpit->actButton.step = 0;
        cCockActButton_setPos(&Cockpit->actButton, 200.0f, 330.0f);
        break;
    case 2:
        Cockpit->actButton.step = 3;
        cCockActButton_setPos(&Cockpit->actButton, 200.0f, 330.0f);
        break;
    case 3:
        Cockpit->actButton.step = 2;
        cCockActButton_setPos(&Cockpit->actButton, 200.0f, 330.0f);
        break;
    case 16:
        Cockpit->actButton.step = 4;
        cCockActButton_setPos(&Cockpit->actButton, 230.0f, 290.0f);
        break;
    case 17:
        Cockpit->actButton.step = 5;
        cCockActButton_setPos(&Cockpit->actButton, 230.0f, 290.0f);
        break;
    case 18:
        Cockpit->actButton.step = 6;
        cCockActButton_setPos(&Cockpit->actButton, 230.0f, 290.0f);
        break;
    }
    Cockpit->actButton.msg = ent->life + 0x3011;
}
