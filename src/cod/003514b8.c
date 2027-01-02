/* cygnus-2.96 matched TU. */
#include "godhand/Sfd.h"
#include "godhand/MpvDelim.h"
#include "godhand/sfmpvDec.h"

/* The start codes that begin a header. */
#define DLM_HEADS   (MPV_DLM_SHC | MPV_DLM_GSC | MPV_DLM_PSC)

/* Decode one unit of the video stream: the bytes up to the next delimiter (size, delim and found
 * are sfmpv_GetActiveSize's). *more is 1 when there may be another, and 0 when the step failed, a
 * picture was decoded, nothing could be done, or the stream ended.
 * While the sceMpeg decoder holds too few pictures it ends an ended stream, or else sets
 * errInf.f28 and checks the buffer size. Until a header has been decoded (w->f170), or while
 * w->f78 asks for certain headers only, a slice counts as no start code. With no joint, or an
 * error for it, it returns 0. Before a sequence or group header or a sequence end it calls
 * func_003554F8 with 1.
 * At a sequence end it fills in the seek's first picture, then may go on with the next stream or
 * drop the end codes. When found is 0 it ends the stream at an end code or its last few bytes, and
 * sets errInf.f28 when under 5 bytes are there. Otherwise a header is decoded, a picture is
 * decoded or skipped, and other data before the next header or sequence end is passed over.
 * Returns 0 or the step's error. */
__attribute__((section(".text.sfmpv_DecodeOneUnit")))
int sfmpv_DecodeOneUnit(SftimHn *hn, int size, int delim, int found, int *more)
{
    SfdMpvStg *mpv = &hn->mpv;
    SfdErr *err = &hn->errInf;
    SfdCh ch;
    SfdWork *w;
    SjChunk ck;
    SjObj *sj;
    int res;
    int r;
    int n;

    *more = 0;
    /* *(int *)&: work read as an int, as SfdAdxtStg keeps the same field of the audio stage.
     * Retail's store to f28, an int, stays behind this load (0x351504, 0x35150C); read as a
     * pointer, which an int store can't change, the store moves above it and 11 words differ (of
     * 178). */
    w = (SfdWork *)*(int *)&mpv->work;
    ch = mpv->ch;
    err->f28 = 0;
    if (SFMPVP_IsPscEnough(hn) == 0) {
        if (sfmpv_GetTermSrc(hn) == 1) {
            SFMPVF_TermDec(hn);
            return 0;
        }
        err->f28 = 1;
        return sfmpv_CheckViBufSiz(hn);
    }
    if (w->f78 != (MPV_DLM_SEC | DLM_HEADS) || w->f170 == 0)
        delim &= MPV_DLM_SEC | DLM_HEADS;
    r = SFBUF_RingGetSj(hn, ch, &sj);
    if (r != 0)
        return 0;
    if (sj == 0)
        return 0;
    if (delim & (MPV_DLM_SEC | MPV_DLM_SHC | MPV_DLM_GSC))
        func_003554F8(hn, 1);
    if (delim == MPV_DLM_SEC) {
        sfmpv_FixedForSeek(hn);
        /* The jumps to end are to the shared return: with "return r" in this
         * if, 180 instructions for 178. */
        if (SFCON_IsEndcodeSkip(hn)) {
            if (sfmpv_Concat(hn, sj) == 0)
                *more = 1;
            goto end;
        }
        if (SFCON_IsVideoEndcodeSkip(hn)) {
            sfmpv_DiscardSec(hn, sj);
            *more = 1;
            goto end;
        }
    }
    if (found == 0) {
        if (sfmpv_IsTerm(hn, size, delim)) {
            SFMPVF_TermDec(hn);
            goto end;
        }
        if (size < 5) {
            err->f28 = 1;
            goto end;
        }
    }
    if (delim & DLM_HEADS) {
        sfmpv_PeekChnk(hn, &ck);
        r = sfmpv_DecodePicAtr(hn, &ck, sj, delim, &res);
        if (r != 0)
            return r;
        /* res is read once (0x351684), before the stores to w: without n, 180 instructions for
         * 178 */
        n = res;
        if (n == 0) {
            if (delim & w->f78)
                w->f78 = MPV_DLM_SEC | DLM_HEADS;
            w->f170 = 1;
        }
        if (delim == MPV_DLM_SHC && n == -2)
            w->f78 = MPV_DLM_SEC | MPV_DLM_SHC;
        *more = 1;
    } else if (delim & MPV_DLM_SLICE_TOP) {
        sfmpv_PeekChnk(hn, &ck);
        if (sfmpv_IsSkip(hn, &ck)) {
            r = sfmpv_SkipFrm(hn, sj);
            if (r == 0)
                *more = 1;
        } else {
            r = sfmpv_DecodeFrm(hn, sj);
        }
    } else if (delim != MPV_DLM_SEC) {
        if (sfmpv_GoDdelim(hn, sj, MPV_DLM_SEC | DLM_HEADS) > 0)
            *more = 1;
    }
end: /* the shared return; "return r" after the sequence end doesn't match (see there) */
    return r;
}
