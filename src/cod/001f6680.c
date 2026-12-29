/* sn-2.95.3-136 matched TU. */
#include "godhand/JukeBox.h"

/* Show ID entry i (0 to 3) if flag i is set and hide it if not; show entry i + 4 for the current
 * list only. */
__attribute__((section(".text.func_001F6680")))
void func_001F6680(JukeBoxObj *self)
{
    int i;

    for (i = 0; i < 4; i++) {
        int *flag = &self->unk10[i]; /* a pointer is our guess */

        if (*flag != 0) {
            cIDBase_getIDWork(&self->idBase, i)->flags &= ~IDENT_FLAG_HIDDEN;
        } else {
            cIDBase_getIDWork(&self->idBase, i)->flags |= IDENT_FLAG_HIDDEN;
        }
        if (i == self->unk0C) {
            cIDBase_getIDWork(&self->idBase, i + 4)->flags &= ~IDENT_FLAG_HIDDEN;
        } else {
            cIDBase_getIDWork(&self->idBase, i + 4)->flags |= IDENT_FLAG_HIDDEN;
        }
    }
}
