/* ee-2.9-991111 matched TU. */
#include "godhand/sif.h"

__attribute__((section(".text._search_svdata")))
sceSifServeData *_search_svdata(unsigned int sid, sceSifRpcState *s) {
    sceSifQueueData *q = s->activeQueue;
    while (q != 0) {
        sceSifServeData *sd = q->link;
        while (sd != 0) {
            if (sd->command == sid) return sd;
            sd = sd->link;
        }
        q = q->next;
    }
    return 0;
}
