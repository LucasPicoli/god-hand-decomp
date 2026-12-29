/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceDir.h"
#include "godhand/sceFs.h"

/* ee-2.9-991111 */

extern void sceFsInit(void);
extern int SignalSema_3B3EF8(void);

extern int WaitSema(int semid);
extern int SignalSema(int semid);

__attribute__((section(".text.sceDopen")))
int sceDopen(const char *name)
{
    sceFsIob *p;
    int fd;

    _sceFsWaitS(9);
    if (D_003FAEDC == 0)
        sceFsInit();
    SignalSema_3B3EF8();
    p = new_iob();
    if (p == 0)
        return -19;
    fd = func_003B5120(name, 9);
    if (fd < 0) {
        WaitSema(D_003FAEE8);
        p->flags = 0;
        SignalSema(D_003FAEE8);
        return fd;
    }
    WaitSema(D_003FAEE8);
    p->fd = fd;
    fd = p - D_007814C0;
    SignalSema(D_003FAEE8);
    return fd;
}
