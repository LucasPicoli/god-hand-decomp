/* cygnus-2.96: SFD audio time marks: record the first and last time stamps and the mark, then hand
 * the data on. */
#include "godhand/sftim.h"

__attribute__((section(".text.sfmps_CopyAudio")))
int sfmps_CopyAudio(SftimHn *s, int t, char *src, int len, long pts)
{
    SfdChIds *ch;
    SfdSjTbl *tm;
    int v;

    if (GetArrayElemA0C_35A1C8(s, 6) == 0) {
        return 1;
    }
    ch = &s->ch;
    tm = (SfdSjTbl *)ch->sjTbl;
    if (tm->mark == -1) {
        tm->mark = t;
    }
    if (tm->f30 == -1) {
        tm->f30 = t;
    }
    v = GetArrayElemA0C_35A1C8(s, 0x1E);
    if (v != -1) {
        if (GetArrayElemA0C_35A1C8(s, 0x37) != 0 ? t < tm->last : t == tm->f30) {
            tm->mark = v;
        }
    }
    tm->last = t;
    if (tm->mark != t) {
        return 1;
    }
    if (pts >= 0) {
        tm->clock = (pts < tm->clock) ? pts : tm->clock;
        tm->now = (pts < tm->now) ? pts : tm->now;
    }
    return sfmps_CopyDstBuft(s, ch->audio, src, len, pts);
}
