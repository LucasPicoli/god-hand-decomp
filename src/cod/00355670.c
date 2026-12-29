/* sn-2.95.3-136 matched TU. */
#include "godhand/sftim.h"

__attribute__((section(".text.SFMPVF_EndDrawFrm")))
void SFMPVF_EndDrawFrm(SfdFrm *frm) {
    if (frm != 0) {
        switch (frm->h.state) {
        case 4:
            frm->h.state = 3;
            break;
        default:
            frm->h.state = 0;
            break;
        }
        frm->id = -1;
    }
}
