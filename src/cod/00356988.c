/* cygnus-2.96 matched TU. */
#include "godhand/MpvHandle.h"
#include "godhand/sftim.h"

__attribute__((section(".text.SFMPVP_Flush")))
void SFMPVP_Flush(SftimHn *hn, int arg)
{
    SfdVidBlock *vid = &hn->mpv.work->vid;

    if (vid->ctl.flushed != 1) {
        viBufFlush(&vid->vi);
        vid->ctl.flushed = 1;
        vid->ctl.flushArg = arg;
    }
}

/* Searches the next piece of the video stream for picture start codes and sequence end codes. The
 * first three bytes are searched together with the last three of the piece before, for a code that
 * lies across the join. Picture codes are counted in pscLast; an end code flushes the video input
 * buffer, unless the handle skips end codes. */
__attribute__((section(".text.SFMPVP_SearchPsc")))
void SFMPVP_SearchPsc(SftimHn *hn, Sint8 *buf, int len)
{
    SfdVibufCtl *ctl = &hn->mpv.work->vid.ctl;
    unsigned char join[6];
    Sint8 *p;
    int i;
    int end = 0;

    ctl->pscNum += ctl->pscPrev;
    ctl->pscPrev = ctl->pscLast;
    ctl->pscLast = 0;
    join[0] = ctl->tail[0];
    join[1] = ctl->tail[1];
    join[2] = ctl->tail[2];
    join[3] = buf[0];
    join[4] = buf[1];
    join[5] = buf[2];
    for (i = 0; i < ((len < 3) ? len : 3); i++) {
        if (join[i] == 0 && join[i + 1] == 0 && join[i + 2] == 1) {
            if (join[i + 3] == 0) {
                ctl->pscLast++;
                break;
            }
            if (join[i + 3] == 0xB7) {      /* sequence end */
                end = 1;
                break;
            }
        }
    }
    if (len < 3) {
        ctl->tail[0] = join[len];
        ctl->tail[1] = join[len + 1];
        ctl->tail[2] = join[len + 2];
    } else {
        ctl->tail[0] = buf[len - 3];
        ctl->tail[1] = buf[len - 2];
        ctl->tail[2] = buf[len - 1];
    }
    while (len >= 4) {
        p = MPV_SearchDelim(buf, len, MPV_DLM_PSC | MPV_DLM_SEC);
        if (p == 0)
            break;
        /* (unsigned char *): MPV_CheckDelim reads the bytes unsigned */
        if (MPV_CheckDelim((unsigned char *)p) & MPV_DLM_PSC)
            ctl->pscLast++;
        else
            end = 1;
        p += 4;
        len -= p - buf;
        buf = p;
    }
    if (end == 1 && !SFCON_IsEndcodeSkip(hn) && !SFCON_IsVideoEndcodeSkip(hn))
        SFMPVP_Flush(hn, 1);
}
