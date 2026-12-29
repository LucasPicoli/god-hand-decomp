/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceDir.h"
#include "godhand/sceFs.h"
#include "godhand/eeKernel.h"

/* ee-2.9-991111 */

extern int SignalSema_3B3EF8(void);
extern int CreateSema(struct SemaParam *p);
extern int DeleteSema(int id);
extern int WaitSema(int id);

extern sceFsDirPkt D_0077FFC0;

__attribute__((section(".text.func_003B53B8")))
int func_003B53B8(int fd)
{
    struct SemaParam sp;
    int result;
    sceFsIob *p;
    int sid;
    int r;
    int flag;
    int res;

    sceFsDirPkt *q = &D_0077FFC0;

    p = get_iob(fd);
    _sceFsWaitS(10);
    if (!D_003FAEDC || !p || !p->flags) {
        SignalSema_3B3EF8();
        return -9;
    }
    q->fd = p->fd;
    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = (unsigned int)D_00460228;
    sid = CreateSema(&sp);
    D_0077FFC0.sema = sid;
    q->dst = &result;
    q->size = 4;
    r = sceFsSifCallRpc(D_007816C0, 10, 0, q, 0x14, D_00780C00, 4, 0, 0, 0);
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
