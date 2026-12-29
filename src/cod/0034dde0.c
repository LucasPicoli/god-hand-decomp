/* cygnus-2.96 matched TU. */
#include "godhand/Sfd.h"

__attribute__((section(".text.sflib_SetErrSub")))
void sflib_SetErrSub(SfdErrSlot *slot, int code)
{
    if (slot->code == 0) {
        slot->code = code;
    }
    if (code != 0 && slot->fn != 0) {
        slot->fn(slot->obj, code);
    }
}
