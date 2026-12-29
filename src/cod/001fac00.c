/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/gameWork.h"

__attribute__((section(".text.cCoreSave_useGodItem")))
/* Drop the first god item and shift the rest down (not with the 0x80000 cheat). */
void cCoreSave_useGodItem(cCoreSave *self) {
    unsigned int i;
    if ((D_00747A2C.unk00 & 0x80000) == 0) {
        i = 0;
        do {
            unsigned int j = i + 1;
            unsigned char item = self->data->godItem[j];
            self->data->godItem[i] = item;
            i = j;
        } while (i < 5);
        self->data->godItem[5] = 0;
    }
}
