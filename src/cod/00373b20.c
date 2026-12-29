/* cygnus-2.96 matched TU. */
#include "godhand/sceMpeg.h"
#include "godhand/seqNode.h"

__attribute__((section(".text.func_00373B20")))
int func_00373B20(void *o) {
    SndVoiceNode *n = o;
    int one = 1; /* a local: retail loads it before count (0x373B20) */
    return one < n->count;
}

__attribute__((section(".text.sceMpegGetPictureAbort")))
void sceMpegGetPictureAbort(void *o) {
    int v = *(int*)((char*)o + 0x40);
    *(int*)(v + 0x878) = 1;
}
