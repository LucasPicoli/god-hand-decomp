#include "godhand/SndEntry.h"
#include "godhand/cSnd.h"
#include "godhand/sndCmd.h"
#include "godhand/menuCtl.h"

extern void SdeSsqFadeSet(int a, int b, int c);
extern void func_0037A5F0(MenuActObj *self);
extern void func_0037A668(MenuActObj *self);

__attribute__((section(".text.func_0037A4C8")))
int func_0037A4C8(MenuActObj *self)
{
    if (self->press & 0x40) {
        switch (self->kind) {
        case 0:
            func_00375050(0, -1);
            break;
        case 1:
            SdeStrFadeSet2(-1, 0, -1, 0xF);
            break;
        case 2:
            SdeSsqFadeSet(0, 0, -1);
            break;
        }
        return 1;
    }
    if (self->press & 0x20) {
        switch (self->kind) {
        case 0:
            self->snd = BuildSoundNode_374DF8(&self->se, 0);
            break;
        case 1:
            func_0037A5F0(self);
            break;
        case 2:
            func_0037A668(self);
            break;
        }
        return 1;
    }
    return 0;
}
