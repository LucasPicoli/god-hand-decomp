/* cygnus-2.96 matched TU. */
#include "godhand/iopReq.h"
#include "godhand/globals.h"

extern void srd_wait_hst(IopReq *hst);
extern void PushGlobalD8478History_331C78(int code);
extern long long func_00331DB8(int fd, long long pos, int whence);
extern long long func_00331FA8(int fd, void *buf, int size);
extern int func_00331E70(int fd, int mode, int *res);

/* Step the SRD host read state machine: cancel, seek and read, then poll for
 * completion. A failed seek still issues the read, and the read's result then
 * overwrites state. */
__attribute__((section(".text.srd_exec_hst")))
void srd_exec_hst(IopReq *hst)
{
    int res;

    if (hst->break_flg == 1) {
        switch (hst->state) {
        case SRD_STAT_IDLE:
            break;
        case SRD_STAT_READ:
            srd_wait_hst(hst);
            hst->state = SRD_STAT_IDLE;
            D_003D846C++;
            /* falls through */
        case SRD_STAT_REQ:
        case SRD_STAT_DONE:
        case SRD_STAT_ERR:
            hst->state = SRD_STAT_IDLE;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            break;
        }
        hst->break_flg = 0;
    }

    if (hst->state == SRD_STAT_REQ) {
        long long ret;
        PushGlobalD8478History_331C78(0x2000);
        ret = func_00331DB8(hst->handle, hst->h_skpos << 11, 0);
        PushGlobalD8478History_331C78(0x2001);
        if (ret < 0) {
            hst->state = SRD_STAT_ERR;
            hst->err = (int)ret;
        }
        PushGlobalD8478History_331C78(0x2100);
        ret = func_00331FA8(hst->handle, hst->h_buf, hst->h_byte);
        PushGlobalD8478History_331C78(0x2101);
        if (ret >= 0) {
            hst->state = SRD_STAT_READ;
            D_003D8468++;
        } else {
            hst->state = SRD_STAT_ERR;
            hst->err = (int)ret;
        }
    }

    if (hst->state == SRD_STAT_READ) {
        int r;
        PushGlobalD8478History_331C78(0x2200);
        r = func_00331E70(hst->handle, 1, &res);
        if (r < 0) {
            PushGlobalD8478History_331C78(0x2201);
            hst->state = SRD_STAT_ERR;
            hst->err = -1;
        } else {
            PushGlobalD8478History_331C78(0x2202);
            if (res == 0) {
                hst->state = SRD_STAT_DONE;
                D_003D846C++;
            }
        }
    }
}
