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

__attribute__((section(".text.func_003B5520")))
int func_003B5520(int fd, sce_dirent *buf)
{
    struct SemaParam sp;
    int result;
    sceFsIob *p;
    int sid;
    int r;
    int flag;
    sceFsDirPkt *q = &D_0077FFC0;

    p = get_iob(fd);
    _sceFsWaitS(11);
    if (!D_003FAEDC || !p || !p->flags) {
        SignalSema_3B3EF8();
        return -9;
    }
    q->fd = p->fd;
    q->buf = buf;
    sp.maxCount = 1;
    sp.initCount = 0;
    sp.option = (unsigned int)D_00460240;
    sid = CreateSema(&sp);
    D_0077FFC0.sema = sid;
    q->dst = &result;
    q->size = 4;
    r = sceFsSifCallRpc(D_007816C0, 11, 0, q, 0x20, D_00780C00, 4, 0, 0, 0);
    if (r < 0) {
        WaitSema(sid);
        SignalSema_3B3EF8();
        return -11;
    }
    flag = *(int *)((unsigned int)D_00780C00 | 0x20000000);
    SignalSema_3B3EF8();
    if (flag == 0) {
        DeleteSema(sid);
        return -11;
    }
    WaitSema(sid);
    DeleteSema(sid);
    return result;
}
