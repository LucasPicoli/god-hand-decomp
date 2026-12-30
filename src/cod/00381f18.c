/* sn-2.95.3-136: MixChan_stepPad, applies one pad step to the selected slot of the sound settings:
 * a negative trg and its bit 30 move the slot's level down and up by the step, bits 15 and 13
 * move its volume index instead and reload the level from the table. */
#include "godhand/menuCtl.h"

extern short D_003F2060[];

extern void func_003820C0(void *mix, MenuSnd *chan);

__attribute__((section(".text.MixChan_stepPad")))
void MixChan_stepPad(MenuCtl *mix, MenuPad *pad)
{
    MenuSnd *c = &mix->snd;
    short step = 1;
    int btn;

    if ((pad->hold & 2) != 0)
        step = 10;
    btn = pad->trg;
    if (btn < 0) {
        if (c->level[c->slot] >= step - 0x3C0)
            c->level[c->slot] = c->level[c->slot] - step;
        else
            c->level[c->slot] = -0x3C0;
        goto reidx;
    }
    if ((btn & 0x40000000) != 0) {
        if (c->level[c->slot] <= -step)
            c->level[c->slot] = c->level[c->slot] + step;
        else
            c->level[c->slot] = 0;
reidx: /* shared by the negative-flag and bit-30 arms, as in the matched sibling func_003851C0 */
        c->index[c->slot] = func_003807E0(mix, c->level[c->slot]);
    } else if ((btn & 0x8000) != 0) {
        if (c->index[c->slot] >= step)
            c->index[c->slot] = c->index[c->slot] - step;
        else
            c->index[c->slot] = 0;
        c->level[c->slot] = D_003F2060[c->index[c->slot]];
    } else {
        if ((btn & 0x2000) == 0)
            return;
        if (c->index[c->slot] <= 0x7F - step)
            c->index[c->slot] = c->index[c->slot] + step;
        else
            c->index[c->slot] = 0x7F;
        c->level[c->slot] = D_003F2060[c->index[c->slot]];
    }
    func_003820C0(mix, c);
}
