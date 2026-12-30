/* SN ProDG ee-gcc 2.95.3 matched TU. */
#include "godhand/cIDManager.h"
#include "godhand/cObjBase.h"
#include "godhand/CustomIDPanel.h"

__attribute__((section(".text.Add_nullspeed")))
void Add_nullspeed(cObjBase *self)
{
    sceVu0ApplyMatrix(self->pos, self->mtx, &self->nullSpeed);
}

__attribute__((section(".text.cIDBase_release")))
int cIDBase_release(int *a0)
{
    int a1;
    a1 = a0[1];
    if (a1) {
        func_002ACF30(*D_003C2384, a1, a0[5], a0[4]);
        a0[0] = 0;
        a0[1] = 0;
        a0[2] = 0;
        return 1;
    }
    return 0;
}

__attribute__((section(".text.SetCustomIDDispOneOrAll_1EE1C0")))
void SetCustomIDDispOneOrAll_1EE1C0(char *a0, int a1, int a2)
{
    int i;
    if (a2) {
        if (a1 == 0x1D) {
            for (i = 0; i < 0x1D; i++) {
                if (i != 0)
                    /* (CustomIDWork *): the CustomIDWork at 0x60 + i * 0x7C */
                    CustomIDWork_SetDisp((CustomIDWork *)(a0 + 0x60 + i * 0x7C), 1);
            }
        } else if (a1 != 0) {
            /* (CustomIDWork *): the CustomIDWork at a1 * 0x7C + 0x60 */
            CustomIDWork_SetDisp((CustomIDWork *)(a0 + (a1 * 0x7C + 0x60)), 1);
        }
    } else {
        if (a1 == 0x1D) {
            for (i = 0; i < 0x1D; i++) {
                if (i != 0)
                    /* (CustomIDWork *): the CustomIDWork at 0x60 + i * 0x7C */
                    CustomIDWork_SetDisp((CustomIDWork *)(a0 + 0x60 + i * 0x7C), 0);
            }
        } else if (a1 != 0) {
            /* (CustomIDWork *): the CustomIDWork at a1 * 0x7C + 0x60 */
            CustomIDWork_SetDisp((CustomIDWork *)(a0 + (a1 * 0x7C + 0x60)), 0);
        }
    }
}
