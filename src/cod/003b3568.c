/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/sif.h"

/* ee-2.9-991111 */

__attribute__((section(".text.sceSifRemoveRpcQueue")))
sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *q)
{
    sceSifQueueData *p;

    DIntr();
    {
        sceSifRpcState *rd = &D_0077FF40;
        p = rd->activeQueue;
        if (p == q) {
            rd->activeQueue = p->next;
        } else {
            while (p != 0) {
                if (p->next == q) {
                    p->next = q->next;
                    break;
                }
                p = p->next;
            }
        }
    }
    EIntr();
    return p;
}
