/* sn-2.95.3-136 matched TU. */
#include "godhand/DogRace.h"

__attribute__((section(".text.func_001ECBF0")))
void func_001ECBF0(DogRaceResult *self) {
    CustomIDWork *p;
    int i;

    p = self->elem;
    /* `i >= 0`: retail closes this loop with `bgez` (not `bne`). The loop
       body carries a call, so ee-as omits the R5900 short-loop pad (one nop
       before the closing branch) → needs --call-loop-pad. */
    for (i = DOGRACE_RESULT_ELEM_NUM - 1; i >= 0; i--) {
        CustomIDWork_Main(p);
        p++;
    }
    cIDBase_move(&self->id);
}
