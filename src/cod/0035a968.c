/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"
#include "godhand/globals.h"

/* Converts the audio start PTS (90 kHz ticks) to a sample offset at sample rate sfreq,
 * keeping the PTS and the result in D_003EE308 and D_003EE310. Returns -1 while the PTS
 * is unset (negative). */
__attribute__((section(".text.SFTIM_GetAudioStartSample")))
int SFTIM_GetAudioStartSample(SftimWork *tim, int sfreq)
{
    long pts = tim->audioPts;
    int sample;

    if (pts < 0) {
        return -1;
    }
    sample = (pts * sfreq) / 90000;
    D_003EE308 = pts;
    D_003EE310 = sample;
    return sample;
}
