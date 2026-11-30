/* cygnus-2.96 matched TU. */
#include "godhand/ADXStm.h"
#include "godhand/criAix.h"
#include "godhand/globals.h"

extern int func_00330CF0(int *fp);
extern void Obj3290_Tramp_0033E678_9028(void);
extern void Obj3290_Tramp_0033E690_9040(void);
extern int func_00330BB0(int *fp, int sct, int mode);
extern int func_00330C18(int *fp, int nsct, Sint8 *buf);

/* Steps an ADX file stream: retires a completed or errored read into the SJ,
 * returns early on error/busy/paused/EOF/missing SJ/full SJ, and otherwise
 * starts the next sector read and retries on failure. */
__attribute__((section(".text.adxstmf_stat_exec")))
void adxstmf_stat_exec(ADXStm *stm)
{
    SjChunk ck1;
    SjChunk ck2;
    SjObj *sj;
    int fstat;
    int nsct;
    int r;

    sj = stm->sj;
    fstat = func_00330CF0(stm->fd);
    Obj3290_Tramp_0033E678_9028();

    if (stm->reading == 1) {
        if (fstat == 1) {
            int nbytes;
            int endSct;
            stm->reading = 0;
            Obj3290_Tramp_0033E690_9040();
            nbytes = stm->reqsct << ADXSTM_SECTOR_SHIFT;
            SJ_SplitChunk(&stm->ck, nbytes, &ck1, &ck2);
            sj->vt->putChunk(sj, 1, &ck1);
            sj->vt->ungetChunk(sj, 0, &ck2);
            stm->cursct += stm->reqsct;
            stm->rdbytes += nbytes;
            stm->ck.data = 0;
            stm->ck.len = 0;
            endSct = stm->nsct; /* read here; reading nsct at the test makes 12 instructions differ */
            if (stm->cursct == stm->nsct2 && stm->eosfn != 0) {
                stm->eosfn(stm->eosobj);
            }
            if (stm->cursct >= endSct) {
                stm->stat = ADXSTM_STAT_EOF;
            } else if ((stm->rdbytes >> ADXSTM_SECTOR_SHIFT) >= stm->limit && stm->limit <= 0xFFFFE) {
                stm->stat = ADXSTM_STAT_EOF;
            }
            stm->retry = 0;
        } else if (fstat == 3) {
            stm->reading = 0;
            Obj3290_Tramp_0033E690_9040();
            sj->vt->ungetChunk(sj, 0, &stm->ck);
            stm->ck.data = 0;
            stm->ck.len = 0;
            if (D_003D04C8 >= 0 && stm->retry >= D_003D04C8) {
                stm->stat = ADXSTM_STAT_ERR;
            } else if (stm->retry <= 0x7FFFFFFE) {
                stm->retry++;
            }
        } else {
            Obj3290_Tramp_0033E690_9040();
        }
    }

    if (stm->stat == ADXSTM_STAT_ERR) {
        return;
    }
    if (stm->reading != 0) {
        return;
    }

    stm->ck.data = 0;
    stm->reading = 1;
    stm->ck.len = 0;
    Obj3290_Tramp_0033E690_9040();

    /* One guard for both flags; an early return for either set (== 1 || == 1) makes 20 instructions differ. */
    if (stm->unk44 != 1 && stm->unk48 != 1) {
        if (stm->nsct == 0) {
            /* Retail's store order; storing reading first gives 263 vs 265 words. */
            stm->stat = ADXSTM_STAT_EOF;
            stm->reqsct = 0;
            stm->reading = 0;
            return;
        }
        if (sj == 0 || sj->vt == 0) {
            stm->reading = 0;
            Obj0000_PostInc_D_003D04CC_3284A0();
            return;
        }
        if (stm->ndata2 - sj->vt->getNumData(sj, 0) >= stm->ndata1) {
            stm->reading = 0;
            return;
        }
    } else {
        stm->reading = 0;
        return;
    }

    sj->vt->getChunk(sj, 0, stm->ndata0, &ck2);
    nsct = ck2.len / ADXSTM_SECTOR_SIZE;
    if (nsct >= stm->nsct2 - stm->cursct) {
        nsct = stm->nsct2 - stm->cursct;
    }
    if (nsct >= stm->nsct - stm->cursct) {
        nsct = stm->nsct - stm->cursct;
    }
    if (nsct >= stm->sctsize) {
        nsct = stm->sctsize;
    }
    func_00330BB0(stm->fd, stm->ofst + stm->cursct, 0);
    if (D_003D1400 == 1) {
        D_003D8498 = 1;
        if (stm->unk03 == 1) {
            D_003D849C = 0;
        } else {
            D_003D849C = 1;
        }
    }
    if (stm->limit != ADXSTM_NO_LIMIT) {
        int rem = (int)stm->limit - (int)stm->rdbytes / ADXSTM_SECTOR_SIZE;
        if (nsct >= rem) {
            nsct = rem;
        }
    }
    r = func_00330C18(stm->fd, nsct, ck2.data);
    stm->ck.data = ck2.data;
    stm->ck.len = ck2.len;
    stm->reqsct = r;
    if (r <= 0) {
        sj->vt->ungetChunk(sj, 0, &stm->ck);
        stm->ck.data = 0;
        stm->ck.len = 0;
        stm->reading = 0;
        if (func_00330CF0(stm->fd) == 3) {
            if (D_003D04C8 >= 0 && stm->retry >= D_003D04C8) {
                stm->stat = ADXSTM_STAT_ERR;
            } else if (stm->retry <= 0x7FFFFFFE) {
                stm->retry++;
            }
        }
    }
}
