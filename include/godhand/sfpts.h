/* include/godhand/sfpts.h - the Sofdec time stamp queues (the sfpts_ and SFPTS_ functions).
 *
 * A handle keeps one queue in each track, at 0x1348 + track * 0x74 (0x359424-0x35942C), which is
 * SfdBufCh.ptsQue in Sfd.h. The queue is a ring of 16-byte items in a buffer the caller supplies
 * (sfpts_SetupPtsQue). The record names are ours.
 */
#ifndef GODHAND_SFPTS_H
#define GODHAND_SFPTS_H

/* One queued time stamp and the ring buffer range it belongs to. */
typedef struct SfptsItem {
    long pts;                           /* 0x00 */
    unsigned int addr;                  /* 0x08 */
    unsigned int len;                   /* 0x0C */
} SfptsItem;
typedef char SfptsItem_size_check[(sizeof(SfptsItem) == 0x10) ? 1 : -1];

typedef struct SfptsQue {
    SfptsItem *buf;                     /* 0x00 0 while the queue isn't set up */
    int cap;                            /* 0x04 items buf holds */
    int count;                          /* 0x08 items queued */
    int tail;                           /* 0x0C where the next item is written */
    int head;                           /* 0x10 the oldest item */
} SfptsQue;
typedef char SfptsQue_size_check[(sizeof(SfptsQue) == 0x14) ? 1 : -1];

/* Set que up over the n bytes at ptr, from the first 8-byte boundary, and zero them. */
extern void sfpts_SetupPtsQue(SfptsQue *que, void *ptr, int n);
/* Append *item. -1 when the queue was full; *full is 1 when it is full on return, else 0. */
extern int sfpts_WritePtsQueSub(SfptsQue *que, const SfptsItem *item, int *full);
/* Drop the items older than the one whose range holds pos, and copy that one to *out; nothing
 * happens when the queue is empty or no range holds pos. base and size give the ring buffer. */
extern void sfpts_ReadPtsQueSub(SfptsQue *que, unsigned int pos, SfptsItem *out,
                                unsigned int base, unsigned int size);
/* How far past the oldest item the one whose range holds pos is, or -1 when none does. */
extern int sfpts_SearchPtsQue(SfptsQue *que, unsigned int pos, unsigned int base,
                              unsigned int size);

#endif
