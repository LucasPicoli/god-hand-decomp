/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceFs.h"
#include "godhand/eeKernel.h"

/* Ask the IOP to move descriptor fd's position and return the new position. -9 when the service
 * isn't up or fd isn't open, -11 when the call fails. With SCEFS_NOWAIT the semaphore goes into a
 * free slot of D_003FAE58, its negative goes to the IOP, and the call returns 0 without waiting. */
__attribute__((section(".text.sceLseek")))
int sceLseek(int fd, int offset, int whence)
{
    struct SemaParam sp;
    int result;
    sceFsIob *p;
    int sid;
    int r;
    int i;
    int flags;
    sceFsLseekPkt *q = &D_0077FFC0.lseek;

    p = get_iob(fd);
    _sceFsWaitS(4);
    if (!D_003FAEDC || !p || !p->flags) {
        SignalSema_3B3EF8();
        return -9;
    }
    flags = p->flags;
    q->fd = p->fd;
    q->offset = offset;
    q->whence = whence;
    q->unit = p - D_007814C0;
    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = (unsigned int)D_00460150;    /* cast: the kernel takes the name as a number */
    sid = CreateSema(&sp);
    q->dst = &result;
    q->size = sizeof(result);
    q->sema = sid;
    if (flags & SCEFS_NOWAIT) {
        WaitSema(D_003FAEEC);
        for (i = 0; i < 32; i++) {
            if (D_003FAE58[i] == -1) {
                D_003FAE58[i] = q->sema;
                q->sema = -q->sema;
                break;
            }
        }
        SignalSema(D_003FAEEC);
    }
    r = sceFsSifCallRpc(&D_007816C0, 4, 0, &D_0077FFC0, sizeof(*q), D_00780C00, 4, 0, 0,
                        flags & SCEFS_NOWAIT);
    if (r < 0) {
        DeleteSema(sid);
        SignalSema_3B3EF8();
        return -11;
    }
    r = *(int *)UNCACHED(D_00780C00);   /* cast: the reply is one int */
    SignalSema_3B3EF8();
    if (r == 0) {
        DeleteSema(sid);
        return -11;
    }
    if (flags & SCEFS_NOWAIT) {
        DeleteSema(sid);
        return 0;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}
