/* include/godhand/sfmpvDec.h - the steps of the Sofdec handle's video stage (sfmpv_*), as
 * sfmpv_DecodeOneUnit calls them. Each comment names the file with the definition. */
#ifndef GODHAND_SFMPVDEC_H
#define GODHAND_SFMPVDEC_H

#include "godhand/criSj.h"
#include "godhand/sftim.h"

/* Decode the unit at the start of the video ring: size bytes up to the next delimiter, delim the
 * start code there, found nonzero when sfmpv_GetActiveSize met data first. *more: go on with the
 * next (003514b8.c). */
int sfmpv_DecodeOneUnit(SftimHn *hn, int size, int delim, int found, int *more);
/* 0 while fewer than three pictures wait for the sceMpeg decoder (00356e98.c). */
int SFMPVP_IsPscEnough(SftimHn *hn);
/* 1 when the track that feeds the stage has ended (00349e30.c). */
int sfmpv_GetTermSrc(SftimHn *hn);
/* Mark the decoding as ended, in the work area (002cc4a0.c). */
void SFMPVF_TermDec(SftimHn *hn);
/* The stream joint of track trno into *out; 0 or an error (0034c890.c). */
int SFBUF_RingGetSj(SftimHn *hn, int trno, SjObj **out);
/* Fill in the time and place of the first picture after a seek (003517d0.c). */
void sfmpv_FixedForSeek(SftimHn *hn);
/* Pass an end code to go on with the next stream; -1 when it can't yet (00351888.c). */
int sfmpv_Concat(SftimHn *hn, SjObj *sj);
/* Start the next stream's time and picture counts; -1 when the audio's time isn't known
 * (00324108.c). */
int sfmpv_ConcatSub(void *hn);
/* Take the sequence end codes at the start of sj (00323780.c). */
void sfmpv_DiscardSec(void *hn, SjObj *sj);
/* 1 at a sequence end, or when under 5 bytes are left of an ended track (00351bb8.c). */
int sfmpv_IsTerm(SftimHn *hn, int size, int delim);
/* The first run of the video ring, without taking it (00327a00.c). */
void sfmpv_PeekChnk(SftimHn *hn, SjChunk *ck);
/* Decode the next picture header; *res is the decoder's result (00351cb0.c). */
int sfmpv_DecodePicAtr(SftimHn *hn, SjChunk *ck, SjObj *sj, unsigned int flags, int *res);
/* Nonzero when the picture is to be skipped (003381b0.c). */
int sfmpv_IsSkip(SftimHn *hn, SjChunk *ck);
/* Skip one picture (003537c0.c). */
int sfmpv_SkipFrm(SftimHn *hn, SjObj *sj);
/* Pass the bytes before the next start code in mask; the number passed (00354478.c). */
int sfmpv_GoDdelim(SftimHn *hn, SjObj *sj, int mask);

#endif /* GODHAND_SFMPVDEC_H */
