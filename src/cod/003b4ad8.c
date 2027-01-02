/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceFs.h"
#include "godhand/eeKernel.h"

/* Ask the IOP to write size bytes from buf to descriptor fd and return the count. The bytes before
 * buf's first 16-byte boundary (at most size) travel in the packet, read uncached; the buffer's
 * cache lines are written back first unless the descriptor has SCEFS_NOWRITEBACK. -9 when the
 * service isn't up or fd isn't open, -11 when the call fails. With SCEFS_NOWAIT the semaphore goes
 * into a free slot of D_003FAE58, its negative goes to the IOP, and the call returns 0 without
 * waiting. */
__attribute__((section(".text.sceWrite")))
int sceWrite(int fd, void *buf, int size)
{
    struct SemaParam sp;
    int result;
    sceFsIob *p;
    int sid;
    int r;
    int i;
    int flags;
    int head;
    int j;
    sceFsWritePkt *q = &D_0077FFC0.write;

    p = get_iob(fd);
    _sceFsWaitS(3);
    if (!D_003FAEDC || !p || !p->flags) {
        SignalSema_3B3EF8();
        return -9;
    }
    flags = p->flags;
    q->fd = p->fd;
    q->nbyte = size;
    q->buf = buf;
    q->unit = p - D_007814C0;
    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = (unsigned int)D_00460180;    /* cast: the kernel takes the name as a number */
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
    /* casts: buf as a number, to round it up */
    if (((unsigned int)buf & 0xF) == 0)
        head = 0;
    else
        head = ((unsigned int)buf >> 4 << 4) + 16 - (unsigned int)buf;  /* casts: as above */
    if (size < head)
        head = size;
    if (!(flags & SCEFS_NOWRITEBACK))
        func_003B2850(buf, size);
    /* Into buf itself: retail puts the uncached address in buf's register (0x3B4C88). In a local of
     * its own, 7 words differ (of 176). */
    buf = UNCACHED(buf);
    q->head = head;
    for (j = 0; j < head; j++)
        q->data[j] = ((unsigned char *)buf)[j];     /* cast: buf is a void * */
    r = sceFsSifCallRpc(&D_007816C0, 3, 0, &D_0077FFC0, sizeof(*q), D_00780C00, 4, 0, 0,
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
