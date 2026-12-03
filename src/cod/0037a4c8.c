#include "godhand/SndEntry.h"

typedef struct MenuSndItem {
    char pad00[7];
    signed char kind;
    char pad08[4];
    int node;
    char pad10[0x34 - 0x10];
    int flags;
    char pad38[0x9C - 0x38];
    SndEntryParam nodeDesc;             /* 0x9C what BuildSoundNode_374DF8 copies into its node */
} MenuSndItem;

extern int func_00375050(int a, int b);
extern void SdeSsqFadeSet(int a, int b, int c);
extern void SdeStrFadeSet2(int a, int b, int c, int d);
extern void func_0037A5F0(MenuSndItem *self);
extern void func_0037A668(MenuSndItem *self);

__attribute__((section(".text.func_0037A4C8")))
int func_0037A4C8(MenuSndItem *self)
{
    if (self->flags & 0x40) {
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
    if (self->flags & 0x20) {
        switch (self->kind) {
        case 0:
            self->node = BuildSoundNode_374DF8(&self->nodeDesc, 0);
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
