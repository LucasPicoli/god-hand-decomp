/* cygnus-2.96 matched TU. */
#include "godhand/sfdSys.h"
#include "godhand/sftim.h"

/* Create a Sofdec handle in the work buffer: check the size, clear the work,
 * align the handle, copy the create record and start the sub-blocks. */
__attribute__((section(".text.sfply_CreateHn")))
SftimHn *sfply_CreateHn(SfdCrePrm *prm, int flag)
{
    SftimHn *hn;
    void *work;
    unsigned int size;
    unsigned int n;

    size = prm->workSize;
    n = size >> 2;
    work = prm->work;
    if (work == 0)
        return 0;
    if (size - 1 >= 0x6FA0)
        return 0;
    if (D_003EE300 != 0 && D_003EE300 != size)
        return 0;
    D_003EE300 = size;
    UTY_MemsetDword(work, 0, n);
    /* handle on the next 32-byte boundary (0x3583DC); the casts do the mask. */
    hn = (SftimHn *)(((unsigned int)work + 0x1F) & ~0x1F);
    /* buf, the buffers' memory, moves to its next 32-byte boundary too (0x3583E8). */
    prm->buf = (void *)(((unsigned int)prm->buf + 0x1F) & ~0x1F);
    hn->phase = 0;
    hn->stat = 0;
    hn->prm = *prm;
    hn->pauseSw = 0;
    hn->dirty = 1;
    hn->unk54 = 0;
    hn->frmMode = 0;
    hn->nextFrmId = 0;
    hn->stop = 0;
    SFHDS_InitFhd(&hn->hdr);
    /* MvInf *: sfply_InitMvInf still takes that view (0x358598). */
    sfply_InitMvInf((MvInf *)&hn->mv);
    /* int *: sfply_InitPlyInf still takes int * (0x358600). */
    sfply_InitPlyInf((int *)&hn->errInf);
    /* ChSet *: sfply_InitTmrInf still takes that view (0x358688). */
    sfply_InitTmrInf((ChSet *)hn->prf);
    func_0034DD58(&hn->errSlot);
    MEM_Copy(hn->cond, D_003EE0C0.defTbl, 0x190);
    MEM_Copy(hn->condSet, D_003EE0C0.defTbl, 0x190);
    SFTIM_InitHn(hn, &hn->tim);
    /* SfdRangeHdr *: SFBUF_InitHn still takes that view (0x34BA88). */
    if (SFBUF_InitHn(hn, hn->track, (SfdRangeHdr *)prm) != 0)
        return 0;
    SFTRN_InitHn(hn, hn->unk1F30, prm, flag);
    SFSEE_InitHn(&hn->see);
    if (func_003587D0(hn) != 0)
        return 0;
    hn->phase = 1;
    hn->stat = 1;
    return hn;
}
