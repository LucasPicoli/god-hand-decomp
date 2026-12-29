/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceFs.h"

extern void _sceFsIobSemaMK(void);
extern int WaitSema(int sema);
extern int SignalSema(int sema);

__attribute__((section(".text.get_iob")))
sceFsIob *get_iob(int fd) {
    sceFsIob *r;
    _sceFsIobSemaMK();
    WaitSema(D_003FAEE8);
    if ((unsigned int)fd >= 32) {
        SignalSema(D_003FAEE8);
        return 0;
    }
    r = &D_007814C0[fd];
    SignalSema(D_003FAEE8);
    return r;
}
