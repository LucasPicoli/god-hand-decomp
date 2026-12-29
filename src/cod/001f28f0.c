/* sn-2.95.3-136 matched TU. */
#include "godhand/cIDBase.h"
#include "godhand/CustomIDPanel.h"

extern void func_001F2D60(void *a0);
extern void func_001F3118(void *a0);
extern void CustomIDWork_Main(void *a0);

/* One frame of the coliseum battle's id screen: its three animations, then the works and the
 * display of each half. */
__attribute__((section(".text.func_001F28F0")))
void func_001F28F0(IdUi *self)
{
    CustomIDWork *work;
    cIDBaseObj *id2;
    int i;
    int j;

    func_001F2D60(self);
    func_001F3118(self);
    func_001F32A0(self);

    work = self->work;
    for (i = 0x11; i >= 0; i--) {
        CustomIDWork_Main(work);
        work++;
    }
    cIDBase_move(&self->id);

    id2 = &self->id2;
    work = self->sub;
    for (j = 2; j >= 0; j--) {
        CustomIDWork_Main(work);
        work++;
    }
    cIDBase_move(id2);
}
