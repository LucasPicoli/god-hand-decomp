/* cygnus-2.96 matched TU. */
#include "godhand/MpsDec.h"
#include "godhand/sftim.h"

extern int sfmps_IsZero(const unsigned char *p, int n);   /* sfmps_IsZero */
extern int sfmps_IsEndOfRingBuf(SftimHn *mps, const unsigned char *p);

__attribute__((section(".text.sfmps_SkipNext")))
void sfmps_SkipNext(SftimHn *mps, const unsigned char *p, int len, int *out)
{
    int n;
    int cnt;

    *out = 0;
    n = mps->prm.f28;
    if (len >= n + 3) {
        if (sfmps_IsZero(p, n)) {
            *out = n;
            return;
        }
    }
    cnt = 0;
    while (len >= 4) {
        if (MPS_CheckDelim(p++) & 0x000D0000) {
            *out = cnt;
            return;
        }
        len--;
        cnt++;
    }
    if ((unsigned int) (len - 1) < 3) {
        if (sfmps_IsEndOfRingBuf(mps, p + len))
            cnt += len;
    }
    *out = cnt;
}
