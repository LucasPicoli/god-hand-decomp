/* ee-2.9-991111 matched TU. */
#include "godhand/eeKernel.h"
#include "godhand/sif.h"

/* ee-2.9-991111 */

__attribute__((section(".text.sceSifSetRpcQueue")))
void sceSifSetRpcQueue(sceSifQueueData *q, int thread)
{
    DIntr();
    q->key = thread;
    q->active = 0;
    q->link = 0;
    q->start = 0;
    q->end = 0;
    q->next = 0;
    {
        sceSifRpcState *rd = &D_0077FF40;
        sceSifQueueData *p;
        if (rd->activeQueue == 0) {
            rd->activeQueue = q;
        } else {
            p = rd->activeQueue;
            while (p->next != 0)
                p = p->next;
            p->next = q;
        }
    }
    EIntr();
}
