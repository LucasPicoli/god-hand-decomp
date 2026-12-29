/* cygnus-2.96: Sofdec picture-buffer put/advance wrappers (0x3568B8..). */

#include "godhand/sftim.h"

extern int SFMPVP_IsSceMpegUsed(SftimHn *hn);
extern int viBufUnput(ViBuf *b, int n);

__attribute__((section(".text.SFMPVP_Put")))
int SFMPVP_Put(SftimHn *hn, char *src, int len)
{
    if (SFMPVP_IsSceMpegUsed(hn) == 0) {
        return len;
    }
    return sfmpvp_PutVibuf(&hn->mpv.work->vid.vi, src, len);
}

__attribute__((section(".text.SFMPVP_Unput")))
int SFMPVP_Unput(SftimHn *hn, int n)
{
    if (SFMPVP_IsSceMpegUsed(hn) == 0) {
        return n;
    }
    return viBufUnput(&hn->mpv.work->vid.vi, n);
}
