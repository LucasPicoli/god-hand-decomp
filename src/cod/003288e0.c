/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/Obj3290Pool.h"

extern void cvFsClose(void *fp);
extern int func_00330BB0(int *fp, int sct, int mode);
extern int func_00330B48(int *fp);
extern int cvFsGetStat(int *fp);
extern int cvFsGetFileSize(const char *name);
extern int *cvFsOpen(char *fname, int mode, int arg);

/* One server step of a stream: carries out the stop, release and open requests while no read is
 * out, then steps the reading. */
__attribute__((section(".text.func_003288E0")))
void func_003288E0(ADXStm *stm)
{
    int nsct;
    int size;

    if (stm->reading == 0) {
        if (stm->stopReq == 1) {
            stm->stopReq = 0;
            if (stm->unk47 == 0) {
                stm->stat = 1;
            }
        }
        if (stm->closeReq == 1) {
            int *fd = stm->fd;
            if (fd != 0) {
                stm->fd = 0;
                cvFsClose(fd);
            }
            Obj3290_Tramp_0033E678_9028();
            stm->closeReq = 0;
            stm->opened = 0;
            Obj3290_Tramp_0033E690_9040();
        }
        Obj3290_Tramp_0033E678_9028();
        nsct = 0;
        if (stm->openReq == 1) {
            if (stm->opened == 0) {
                stm->opened = 1;
                Obj3290_Tramp_0033E690_9040();
                nsct = 1;
                if (stm->fd == 0) {
                    /* cast: the file system passes the directory on as an int */
                    int *fd = cvFsOpen(stm->fname, (int)stm->dir, 0);
                    stm->fd = fd;
                    if (fd == 0) {
                        func_0033F1A8(D_00451ED0, stm->fname);
                        stm->stat = ADXSTM_STAT_ERR;
                        stm->opened = 0;
                        stm->openReq = 0;
                        return;
                    }
                }
            }
            if (stm->opened == 1) {
                if (nsct == 0) {
                    Obj3290_Tramp_0033E690_9040();
                }
                if (stm->openReq == 1 && stm->closeReq == 1) {
                    return;
                }
                {
                    int ofst;
                    func_00330BB0(stm->fd, 0, 2);
                    nsct = func_00330B48(stm->fd);
                    size = nsct << ADXSTM_SECTOR_SHIFT;
                    if (stm->dir == 0) {
                        size = cvFsGetFileSize(stm->fname);
                    }
                    func_00330BB0(stm->fd, 0, 0);
                    if (stm->size == 0x7FFFF800) {
                        stm->size = size;
                        stm->nsct = nsct;
                    }
                    ofst = stm->ofst;
                    if (nsct < ofst) {
                        stm->ofst = nsct;
                        ofst = nsct;
                    }
                    if (nsct < stm->nsct + ofst) {
                        stm->nsct = nsct - ofst;
                        stm->size = (nsct - ofst) << ADXSTM_SECTOR_SHIFT;
                    }
                    func_003280D8(stm, 0);
                    stm->openReq = 0;
                    if (cvFsGetStat(stm->fd) == 3) {
                        int *fd;
                        func_0033F1A8(D_00451F00, stm->fname);
                        fd = stm->fd;
                        if (fd != 0) {
                            stm->fd = 0;
                            cvFsClose(fd);
                        }
                        stm->opened = 0;
                        stm->stat = ADXSTM_STAT_ERR;
                        stm->openReq = 0;
                        return;
                    }
                }
            }
        } else {
            Obj3290_Tramp_0033E690_9040();
        }
        if (stm->unk47 == 1) {
            stm->unk47 = 0;
        }
    }
    if (stm->stat != ADXSTM_STAT_BUSY || stm->opened != 1 || stm->openReq != 0) {
        return;
    }
    adxstmf_stat_exec(stm);
}
