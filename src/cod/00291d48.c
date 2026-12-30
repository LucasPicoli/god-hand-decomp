/* sn-2.95.3-136 matched TU. */
#include "godhand/cEmManage.h"
#include "godhand/cObjBase.h"
#include "godhand/cWorldLight.h"
#include "godhand/cCoreSave.h"
#include "godhand/effectPos.h"
#include "godhand/gameWork.h"
#include "godhand/sideCounter.h"

/* Turn the side state on or off and set its two counters (our guess: retail writes these
 * three members in all four places). */
static __inline__ void side_set(int on, int n)
{
    D_00754C38.on = on;
    D_00754C38.cnt = n;
    D_00754C38.unkC = n;
}

/* The dark world check. Flag bit 31 of the core save turns the dark world on and bit 30 turns
 * it off. With neither set, bit 29 of D_00747A2C.unk58 clears the state; otherwise it ends when
 * no listed enemy has one of the numbers below (none count in rooms 0x40 to 0x45 and 0x4C to
 * 0x4F), and starts when one has. */
__attribute__((section(".text.func_00291D48")))
void func_00291D48(cEmManage *self)
{
    cEmSlot *slot;
    int found = 0;
    unsigned int flags;

    for (slot = self->list.top; slot != 0; slot = slot->next) {
        cEmActor *em = slot->em;
        int no;

        if (em == 0) {
            continue;
        }
        /* cast: an enemy begins with cGameObj's fields */
        no = ((cGameObj *)em)->emNo;
        if ((no >= 0x220 && no <= 0x223) || no == 0x209 || no == 0x260 || no == 0x263 ||
            no == 0x266) {
            found = 1;
            break;
        }
    }
    switch (D_007474A0.room) {
    case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45:
    case 0x4C: case 0x4D: case 0x4E: case 0x4F:
        found = 0;
        break;
    }
    flags = D_00569B70.data->flags;
    if (flags & 0x80000000) {
        if (self->darkWorld == 0) {
            SetEffect(0, 9, 0, 0, 1, EFFECT_FOLLOW_OWNER);
            side_set(1, 0);
            cWorldLight_loadPreset(&D_00604700, 1);
            self->darkWorld = 1;
        }
    } else if (flags & 0x40000000) {
        if (self->darkWorld != 0) {
            SetEffect(0, 10, 0, 0, -1, EFFECT_FOLLOW_OWNER);
            side_set(0, 0);
            cWorldLight_loadPreset(&D_00604700, 0);
            self->darkWorld = 0;
        }
    } else if (D_00747A2C.unk58 & 0x20000000) {
        self->darkWorld = 0;
    } else if (self->darkWorld != 0) {
        if (found == 0) {
            self->darkWorld = 0;
            KillEffect(0, 1, 2);
            SetEffect(0, 10, 0, 0, -1, EFFECT_FOLLOW_OWNER);
            side_set(0, 60);
            cWorldLight_startFade(&D_00604700, 0, 60);
        }
    } else if (found) {
        self->darkWorld = 1;
        SetEffect(0, 9, 0, 0, 1, EFFECT_FOLLOW_OWNER);
        side_set(1, 0);
        cWorldLight_Light_curent_set(&D_00604700, 1);
    }
}
