/* cygnus-2.96 matched TU. */

#include "godhand/sftim.h"
#include "godhand/sceMpeg.h"

/* The uncached address of p (0x356680 to 0x3566AC). */
#define UNCACHED(p) ((char *)(((unsigned int)(p) & 0x0FFFFFFF) | 0x20000000))

__attribute__((section(".text.sfmpvp_PutVibuf")))
int sfmpvp_PutVibuf(ViBuf *b, char *src, int len)
{
    unsigned char *d0;
    int n0;
    unsigned char *d1;
    int n1;
    int n;

    viBufBeginPut(b, &d0, &n0, &d1, &n1);
    n = copy2area(UNCACHED(d0), n0, UNCACHED(d1), n1, src, len, 0, 0);
    viBufEndPut(b, n);
    return n;
}

/* The decoder's no-data callback. Once it has put the end codes in, it calls
 * sceMpegGetPictureAbort. Before that it queues the video input buffer's whole 2 KB blocks, and if
 * a picture is being decoded and no block is queued, it puts four sequence end codes in the buffer,
 * marks it full and queues it. Returns 1. mp and cb, the callback's other arguments, aren't
 * read. */
__attribute__((section(".text.mpegNodata")))
int mpegNodata(void *mp, MpegCbData *cb, SftimHn *hn)
{
    SfdVidBlock *vid = &hn->mpv.work->vid;
    ViBuf *vb = &vid->vi;

    if (vid->ctl.endPut == 1) {
        sceMpegGetPictureAbort(&vid->mpeg);
        return 1;
    }
    viBufAddDMA(vb);
    if (vid->ctl.pending != 0 && vb->rdofs == 0) {
        vid->ctl.endPut = 1;
        sfmpvp_PutVibuf(vb, D_00459748, sizeof(D_00459748));
        vb->wr = vb->size;
        viBufAddDMA(vb);
    }
    return 1;
}
