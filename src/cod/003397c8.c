/* cygnus-2.96: stream reset; reports a null handle or a closed stream, else rewinds and clears counters. */
#include "godhand/globals.h"
#include "godhand/criSj.h"
extern int D_00455A80;
extern int D_00455AB0;
extern int func_00339458(void *a0, void *a1);

__attribute__((section(".text.sjrbf_Reset")))
void sjrbf_Reset(SjRbf *a0) {
    if (a0 == 0) {
        func_00339458(&D_00455AD0, &D_00455A80);
        return;
    }
    if (a0->used == 0) {
        func_00339458(&D_00455AE0, &D_00455AB0);
        return;
    }
    a0->free = a0->size;
    a0->data = 0;
    a0->freePos = 0;
    a0->dataPos = 0;
    a0->flow[0][0] = 0;
    a0->flow[0][1] = 0;
    a0->flow[1][0] = 0;
    a0->flow[1][1] = 0;
}
