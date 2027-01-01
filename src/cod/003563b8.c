/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"
#include "godhand/globals.h"

extern int ReturnK_003EE2BC_00358A38_358A38(void);

#define ALIGN64(x) (((x) + 0x3F) & ~0x3F)   /* the buffers are 64-byte aligned (0x356444) */

/* Set up a movie handle's video decoding: find room for the MPEG decoder's two buffers, make the
 * decoder and register its callbacks, or take the saved decoder back, and set up the video input
 * buffer behind them. When the MPEG decoder isn't used it only marks the video as off. The
 * addresses are ints for the rounding, so they are cast where a pointer is wanted. */
__attribute__((section(".text.func_003563B8")))
void func_003563B8(SftimHn *hn)
{
    SfdWork *w = hn->mpv.work;
    SfdFrmCfg *cfg = &w->cfg;
    SfdVidBlock *vid = &w->vid;
    sceMpeg *mp = &vid->mpeg;
    SfdMpegErr *err = &w->err;
    int size;
    int end;
    int work;
    int buf;
    int tags;
    int ent;

    if (D_003EE2F4 == 0) {
        vid->ctl.state = 0;
        return;
    }
    size = cfg->maxW * cfg->maxH * 9 / 2 + 0x2800;
    if (w->mpegBuf.p[0] == 0) {
        /* (int): ALIGN64 rounds the buffer address as an int (lw 0x35643C). */
        end = ALIGN64((int)cfg->unk10);
        w->mpegBuf.p[0] = end;
        end = ALIGN64(end + size);
        w->mpegBuf.p[1] = end;
    } else {
        w->mpegBuf.p[0] = ALIGN64(w->mpegBuf.p[0]);
        w->mpegBuf.p[1] = ALIGN64(w->mpegBuf.p[1]);
    }
    work = w->mpegBuf.p[0];
    buf = w->mpegBuf.p[1];
    tags = ALIGN64(buf + 0x80000);
    ent = ALIGN64(tags + 0x1010);
    if (ReturnK_003EE2BC_00358A38_358A38() != 1) {
        /* (unsigned char *): sceMpegCreate takes the work area as bytes. */
        sceMpegCreate(mp, (unsigned char *)work, size);
        /* (MpegCbFunc): the callbacks take their data as the handle */
        sceMpegAddCallback(mp, SFD_MPEG_CB_ERROR, (MpegCbFunc)mpegError, hn);
        sceMpegAddCallback(mp, SFD_MPEG_CB_NODATA, (MpegCbFunc)mpegNodata, hn);
        sceMpegAddCallback(mp, SFD_MPEG_CB_STOPDMA, (MpegCbFunc)func_00356790, hn);
        sceMpegAddCallback(mp, SFD_MPEG_CB_RESTARTDMA, (MpegCbFunc)func_003567B8, hn);
    } else {
        sfmpvp_RestoreMpvp(hn);
    }
    /* (unsigned char *), (void *): viBufCreate takes bytes, then the tables as void *. */
    viBufCreate(&vid->vi, (unsigned char *)buf, (void *)tags, 0x100, (void *)ent, 0x200);
    viBufAddDMA(&vid->vi);
    viBufStopDMA(&vid->vi);
    vid->ctl.state = 1;
    vid->ctl.tail[0] = 0;
    vid->ctl.tail[1] = 0;
    vid->ctl.tail[2] = 0;
    err->type = SFD_MPEG_CB_NONE;
    err->msg = 0;
    vid->ctl.pscPrev = 0;
    vid->ctl.pscLast = 0;
    vid->ctl.pscNum = 0;
    vid->ctl.pending = 0;
    vid->ctl.endPut = 0;
    vid->ctl.flushed = 0;
    vid->ctl.flushArg = 0;
}
