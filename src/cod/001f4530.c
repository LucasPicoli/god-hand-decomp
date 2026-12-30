/* sn-2.95.3-136 matched TU. */
#include "godhand/gameWork.h"
#include "godhand/cCoreSave.h"
#include "godhand/ColiseumEmSelect.h"

/* Whether ring ringNo can be picked: always once the game was cleared (ring 0x33 also needs
 * save flag 0x800000), else for rings below 0x29 whose stage is cleared. self is not read. */
__attribute__((section(".text.func_001F4530")))
int func_001F4530(ColiseumEmSelect *self, int ringNo, int stage)
{
    if (D_00747A2C.unk00 & 0x200)
        return 1;
    if (cCoreSave_getClearNum(&D_00569B70) != 0) {
        if (ringNo == 0x33) {
            int flag = D_00569B70.data->flags & 0x800000;

            return flag != 0;
        }
        return 1;
    } else {
        if (ringNo < 0x29)
            return cCoreSave_ckClearStage(&D_00569B70, (unsigned short)stage) != 0;
        return 0;
    }
}
