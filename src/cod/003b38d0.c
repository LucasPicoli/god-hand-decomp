/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceFs.h"

/* ee-2.9-991111 */

extern void _sceFsIobSemaMK(void);
extern int WaitSema(int semid);
extern int SignalSema(int semid);

__attribute__((section(".text.new_iob")))
sceFsIob *new_iob(void)
{
    sceFsIob *p;

    _sceFsIobSemaMK();
    WaitSema(D_003FAEE8);
    for (p = D_007814C0; p < D_007814C0 + 32; p++) {
        if (p->flags == 0) {
            p->flags = 0x10000000;
            SignalSema(D_003FAEE8);
            return p;
        }
    }
    SignalSema(D_003FAEE8);
    return 0;
}
