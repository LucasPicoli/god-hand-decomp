/* cygnus-2.96 matched TU. */
#include "godhand/criStm.h"
#include "godhand/IopXfer.h"
#include "godhand/eeKernelFn.h"

extern char D_004541D8[];
extern char D_004541F8[];
extern char D_00454218[];
extern char D_00454230[];
extern char D_00454248[];

/* Opens transfer slot id on buf (size bytes, the last IOPXFER_HDR_LEN of them the uncached sequence
 * header) for IOP address dest. It reports and returns 0 when buf, dest or size is misaligned, id
 * is out of range, or the remote object can't be created; returns 0 when the slot is taken.
 * Otherwise it clears the buffer up to the header, writes the cache back and invalidates it, sets
 * the default callbacks and returns the slot. */
__attribute__((section(".text.func_00332178")))
IopXfer *func_00332178(unsigned int id, char *buf, unsigned int dest, int size)
{
    IopXfer *e;

    /* (int): the alignment test reads the address bits */
    if ((int)buf & IOPXFER_ALIGN_BUF) {
        ADXPS2_PrintfErr(D_004541D8);
        return 0;
    }
    if (dest & IOPXFER_ALIGN_DEST) {
        ADXPS2_PrintfErr(D_004541F8);
        return 0;
    }
    if (size & IOPXFER_ALIGN_BUF) {
        ADXPS2_PrintfErr(D_00454218, size);
        return 0;
    }
    if (id >= IOPXFER_SLOTS) {
        ADXPS2_PrintfErr(D_00454230, id);
        return 0;
    }
    e = &D_003D84C0[id];
    if (e->used != 0)
        return 0;
    /* (int): the remote call's message is an array of ints */
    e->rmt = dtx_create_rmt(id, (int)buf, dest, size);
    if (e->rmt == 0) {
        ADXPS2_PrintfErr(D_00454248);
        return 0;
    }
    e->size = size - IOPXFER_HDR_LEN;
    e->dsize = size;
    e->dest = dest;
    /* the header's uncached alias, an address computed from the buffer's */
    e->hdr = (IopXferHdr *)((int)(buf + e->size) | IOPXFER_UNCACHED);
    e->count = 0;
    e->buf = buf;
    e->state = 0;
    func_003A52F0(buf, 0, e->size);
    SyncDCache(e->buf, e->buf + e->size + IOPXFER_ALIGN_BUF);
    func_003B0640(e->buf, e->buf + e->size + IOPXFER_ALIGN_BUF);
    e->recv = Obj0000_Increment_D_003D84B0_3320E0;
    e->fill = dtx_def_sndcbf;
    e->recvArg = 0;
    e->fillArg = 0;
    e->active = 1;
    e->used = 1;
    return e;
}
