/* cygnus-2.96 matched TU. */
#include "godhand/ADXStm.h"

extern void sfmps_ShortSupply(void *hn, int *out);
extern int (*D_00459680[])(void *hn, int a1, void *dst, int n, long long first);

/* StreamReadBlock cygnus-2.96 drop-freorder: 90/94 length-exact, only prologue save/copy order differs (s3,s4,s2 first in retail). permuter 400s: no gain */






typedef struct StreamInfo {
    long long unk00;
    char pad08[8];
    int kind;           /* 0x10 selects the reader */
    int mode;           /* 0x14 selects the callback */
    int arg;            /* 0x18 passed to the callback */
    char pad1C[8];
    int length;         /* 0x24 */
} StreamInfo;

/* Reads one block of the stream into dst; *outLen gets the length read, *outStatus the reader's status. */
__attribute__((section(".text.StreamReadBlock")))
int StreamReadBlock(char *hn, void *dst, int max, int *outLen, int *outStatus)
{
    StreamInfo info;
    int *tbl;
    int ret = 0;
    int n;
    int st;
    int kind;
    int mode;
    int arg;
    long long first;

    *outLen = 0;
    *outStatus = 0;
    /* read as int, not int *: same alias set as the two status stores above, so the load stays below them */
    tbl = (int *)*(int *)(hn + 0x1F7C);
    if (MPS_GetPketHd(tbl[0], &info) != 0)
        ret = func_0034DD70(hn, 0xFF000D06);
    n = info.length;
    kind = info.kind;
    mode = info.mode;
    arg = info.arg;
    first = info.unk00;
    if (n < 0)
        return func_0034DD70(hn, 0xFF000D0E);
    if (n == 0) {
        *outLen = 0;
        *outStatus = 1;
        return 0;
    }
    if (max < n) {
        sfmps_ShortSupply(hn, 0);
        return 0;
    }
    if (*(int *)(kind * 4 + (int)tbl - 0x2B0) != 0)
        *outStatus = sfmps_CopyElemOutSj(*(int *)(kind * 4 + (int)tbl - 0x2B0), tbl[0x150 / 4], tbl[0x154 / 4], kind, (int)dst, n);
    else
        *outStatus = D_00459680[mode](hn, arg, dst, n, first);
    st = *outStatus;
    if (st != 0) {
        if (st == 1)
            *outLen = n;
        else
            ret = st;
    }
    return ret;
}

/* Creates a stream on sj from the pool with no file (fd, ofst and size 0): by
   ADXSTMF_CreateCvfsRt when n < 0x100, else by ADXSTMF_CreateCvfs. Returns it, or 0
   when none is free. One return after both calls; a return in each arm gives 18
   instructions for 17. */
__attribute__((section(".text.AdxAlloc_Forward")))
ADXStm *AdxAlloc_Forward(SjObj *sj, int n)
{
    ADXStm *stm;

    if (n < 0x100)
        stm = ADXSTMF_CreateCvfsRt(0, 0, 0, sj);
    else
        stm = ADXSTMF_CreateCvfs(0, 0, 0, sj);
    return stm;
}
