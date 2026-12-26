/* cygnus-2.96 matched TU. */
#include "godhand/iopReq.h"
#include "godhand/ADXStm.h"
#include "godhand/globals.h"

extern char D_00453F18[];

extern void func_003B1F28(char *fmt, ...);  /* scePrintf */
extern void SRD_SetHistory(int code);
extern int sceCdBreak(void);
extern int sceCdSync(int mode);
extern int sceCdRead(unsigned int lsn, unsigned int sectors, void *buf, void *mode);

/* Step the SRD DVD read state machine: handle cancel requests, kick sceCdRead, and poll completion. */
__attribute__((section(".text.srd_exec_dvd")))
void srd_exec_dvd(IopReq *hst)
{
    int ret;

    if (hst->break_flg == 1) {
        switch (hst->state) {
        case SRD_STAT_IDLE:
            break;
        case SRD_STAT_READ:
            SRD_SetHistory(0x1600);
            ret = sceCdBreak();
            SRD_SetHistory(0x1601);
            if (ret == 0) {
                func_003B1F28(D_00453F18, D_003D8464);
            }
            SRD_SetHistory(0x1700);
            sceCdSync(0);
            SRD_SetHistory(0x1701);
            hst->state = SRD_STAT_IDLE;
            D_003D846C++;
            break;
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
        default:
            break;
        }
        hst->break_flg = 0;
    }

    if (hst->state == SRD_STAT_REQ) {
        SRD_SetHistory(0x1800);
        if (D_003D8498 == 1) {
            hst->d_mode[1] = D_003D849C;
        }
        ret = sceCdRead(hst->d_lsn, hst->d_sct, hst->d_buf, hst->d_mode);
        SRD_SetHistory(0x1801);
        if (ret == 1) {
            D_003D8468++;
            hst->state = SRD_STAT_READ;
        } else {
            hst->state = SRD_STAT_ERR;
            hst->err = -1;
        }
    }

    if (hst->state == SRD_STAT_READ) {
        SRD_SetHistory(0x1900);
        ret = sceCdSync(1);
        SRD_SetHistory(0x1901);
        {
            int err = func_003315D8(hst);
            if (ret == 0) {
                if (err == 1) {
                    hst->state = SRD_STAT_ERR;
                } else {
                    hst->state = SRD_STAT_DONE;
                }
                D_003D846C++;
            }
        }
    }
}
