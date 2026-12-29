/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/sif.h"

__attribute__((section(".text.sceSifRemoveRpc")))
sceSifServeData *sceSifRemoveRpc(sceSifServeData *sd, sceSifQueueData *qd)
{
    sceSifServeData *s;

    DIntr();
    s = qd->link;
    if (s == sd) {
        qd->link = sd->link;
    } else {
        while (s != 0) {
            if (s->link == sd) {
                s->link = sd->link;
                break;
            }
            s = s->link;
        }
    }
    EIntr();
    return s;
}
