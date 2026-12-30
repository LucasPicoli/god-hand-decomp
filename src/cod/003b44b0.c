/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceFs.h"
#include "godhand/eeKernel.h"

/* ee-2.9-991111 */

extern int SignalSema_3B3EF8(void);
extern int DeleteSema(int id);
extern int WaitSema(int id);

__attribute__((section(".text.sceClose")))
int sceClose(int fd)
{
    struct SemaParam sp;
    int result;
    sceFsIob *p;
    int sid;
    int r;
    int flag;
    int res;

    sceFsClosePkt *q = &D_0077FFC0.close;

    p = get_iob(fd);
    _sceFsWaitS(1);
    if (!D_003FAEDC || !p || !p->flags) {
        SignalSema_3B3EF8();
        return -9;
    }
    q->fd = p->fd;
    q->unit = p - D_007814C0;
    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = (unsigned int)D_00460138;
    sid = CreateSema(&sp);
    D_0077FFC0.close.sema = sid;
    q->dst = &result;
    q->size = 4;
    r = sceFsSifCallRpc(&D_007816C0, 1, 0, q, 0x14, D_00780C00, 4, 0, 0, 0);
    if (r < 0) {
        DeleteSema(sid);
        SignalSema_3B3EF8();
        return -11;
    }
    p->flags = 0;
    flag = *(int *)((unsigned int)D_00780C00 | 0x20000000);
    SignalSema_3B3EF8();
    if (flag == 0) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    res = result;
    if (res < 0)
        return res;
    return 0;
}
