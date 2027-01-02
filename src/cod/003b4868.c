/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceFs.h"
#include "godhand/eeKernel.h"

/* Ask the IOP to read size bytes from descriptor fd into buf and return the count. The buffer's
 * cache lines are written back first unless the descriptor has SCEFS_NOWRITEBACK, the packet's
 * always. -9 when the service isn't up or fd isn't open, -11 when the call fails. With SCEFS_NOWAIT
 * the semaphore goes into a free slot of D_003FAE58, its negative goes to the IOP, and the call
 * returns 0 without waiting. */
__attribute__((section(".text.sceRead")))
int sceRead(int fd, void *buf, int size)
{
    struct SemaParam sp;
    int result;
    sceFsIob *p;
    int sid;
    int r;
    int i;
    int flags;
    sceFsReadPkt *q = &D_0077FFC0.read;

    p = get_iob(fd);
    _sceFsWaitS(2);
    if (!D_003FAEDC || !p || !p->flags) {
        SignalSema_3B3EF8();
        return -9;
    }
    flags = p->flags;
    q->fd = p->fd;
    q->buf = buf;
    q->nbyte = size;
    q->unit = p - D_007814C0;
    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = (unsigned int)D_00460168;    /* cast: the kernel takes the name as a number */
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
    if (!(flags & SCEFS_NOWRITEBACK))
        func_003B2850(buf, size);
    func_003B2850(q, sizeof(*q));
    r = sceFsSifCallRpc(&D_007816C0, 2, 0, &D_0077FFC0, sizeof(*q), D_00780C00, 4, 0, 0,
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
