/* cygnus-2.96: once audio and video analysis finish, take the stream rate and channel count from the
 * MPS header, the video info or the ADX info, store them and continue. */
#include "godhand/sftim.h"

extern int sfsee_IsAudioAnalyzing(int a0, int a1, int a2);
extern int sfsee_IsVideoAnalyzing(void *a0, int *a1, int *a2);
extern int sfsee_IsMpsStream(void *h);
extern int UTY_MulDiv(int a, int b, int c);
extern void sfsee_UpdateEByteRate(int a0);

__attribute__((section(".text.sfsee_ExecHeadAnaly")))
void sfsee_ExecHeadAnaly(SftimHn *sfd)
{
    SfdSeekObj *w = sfd->see.seekObj;
    MpsAud *aud = &w->aud;
    MpsInfo *mps = &w->mps;
    MpsInfo *vid = &w->vid;
    MpsInfo *adx = &w->adx;
    int afound;
    int vfound;
    int ch;
    int rate;

    if (w->done != 0) {
        return;
    }
    if (sfsee_IsAudioAnalyzing((int)sfd, (int)adx, (int)&afound) != 0) {
        return;
    }
    if (sfsee_IsVideoAnalyzing(sfd, (int *)vid, &vfound) != 0) {
        return;
    }
    if (sfsee_IsMpsStream(sfd) != 0) {
        mps->set = 1;
        if (aud->on == 0) {
            rate = mps->rate;
        } else if (aud->rate > 0) {
            int scale = aud->scale;
            if (w->fileSize > 0 && scale > 0)
                rate = UTY_MulDiv(w->fileSize, 1000, scale);
            else
                rate = aud->rate;
        } else if (SFHDS_GetMuxVerNum(sfd) < 108) {
            rate = (mps->rate << 11) / 2018;
        } else {
            rate = mps->rate;
        }
        ch = mps->ch;
    } else if (vfound != 0) {
        rate = vid->rate;
        ch = vid->ch;
    } else if (afound != 0) {
        rate = adx->rate;
        ch = adx->ch;
    } else {
        return;
    }
    w->rate = rate;
    w->ch = ch;
    w->done = 1;
    sfsee_UpdateEByteRate((int)sfd);
}
