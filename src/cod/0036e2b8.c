/* cygnus-2.96: calcNumberOfFrameCentreOffsets, the number of frame centre offsets a picture display extension carries. */
#include "godhand/M2vHn.h"

/* One for a progressive sequence or a field picture, three for a frame
 * picture that repeats its first field, otherwise two. */
__attribute__((section(".text.calcNumberOfFrameCentreOffsets")))
void calcNumberOfFrameCentreOffsets(M2vSeq *s)
{
    if (s->progressiveSequence == 1 || s->pictureStructure == 1 || s->pictureStructure == 2) {
        s->numFrameCentreOffsets = 1;
    } else if (s->repeatFirstField == 1) {
        s->numFrameCentreOffsets = 3;
    } else {
        s->numFrameCentreOffsets = 2;
    }
}
