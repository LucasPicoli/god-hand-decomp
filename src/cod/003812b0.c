#include "godhand/menuCtl.h"

extern void func_0032A6D0(int handle, int ch, int vol);

__attribute__((section(".text.func_003812B0")))
void func_003812B0(MenuCtl *self, MenuPad *pad, unsigned char right)
{
    MenuSlot *e = &self->slot[self->slotNo];
    MenuInfo *info = &e->info;
    short *v;
    int ch;

    if (right) {
        v = &e->unk0A;
        ch = 1;
    } else {
        v = &e->unk08;
        ch = 0;
    }
    if (pad->trg & 0x8000) {
        if (*v == -0x80)
            *v = 0xF;
        else if (*v >= -0xE)
            *v = *v - 1;
        else
            *v = -0x80;
        if (info->handle != 0)
            func_0032A6D0(info->handle, ch, *v);
    }
    if (pad->trg & 0x2000) {
        if (*v == -0x80)
            *v = -0xF;
        else if (*v < 0xF)
            *v = *v + 1;
        else
            *v = -0x80;
        if (info->handle != 0)
            func_0032A6D0(info->handle, ch, *v);
    }
}
