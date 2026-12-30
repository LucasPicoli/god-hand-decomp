/* sn-2.95.3-136 matched TU. */

#include "godhand/cEvent.h"

extern void func_0();

/* Number of the current cut. */
__attribute__((section(".text.cEvent_getCutNo")))
int cEvent_getCutNo(void) {
    return cEvent_work.cutNo;
}

/* Clear the first byte of the current cut's entry. */
__attribute__((section(".text.cEvent_clearCutEntry")))
void cEvent_clearCutEntry(cEvent *self) {
    cEvent_work.cutTable[cEvent_work.cutNo * 16] = 0;
}

/* Look up an object for the cutscene by id: forward to the stripped finder. */
__attribute__((section(".text.cEvent_getObjPtr")))
struct cObj *cEvent_getObjPtr(cEvent *self, unsigned short kind, unsigned char no) {
    /* the cast: the stripped hooks are declared as returning int */
    return (struct cObj *)cEvent_nullHookI(cEvent_nullStr00, kind, no);
}

/* Free the cutscene work: run the three stripped release hooks, but only
 * when the record says it owns a work area (flags byte 1, bit 0). */
__attribute__((section(".text.cEvent_releaseWork")))
void cEvent_releaseWork(cEvent *self) {
    if (CEVENT_FLAG_BYTE(self, 1) & 1) {
        func_0(cEvent_nullStr00);
        func_0(cEvent_nullStr00);
        func_0(cEvent_nullStr01);
    }
}
