/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/criAix.h"
#include "godhand/MpvHandle.h"
#include "godhand/newlibStdlib.h"

extern void ADXPS2_PrintfWarn(char *fmt, int val);

/* prev is the start code decoded before this one; it is not read here. */
__attribute__((section(".text.mpvhdec_DecEscSj")))
int mpvhdec_DecEscSj(MpvHandle *hn, SjObj *sj, int prev) {
    SjChunk tail;
    SjChunk *ck;
    int start;
    int word;
    int bits;
    int end;

    ck = &hn->ck;
    sj->vt->getChunk(sj, 1, 0x7FFFFFFF, ck);

    start = (int)ck->data;
    word = start & -4;
    bits = (start - word) << 3;
    end = word + (bits >> 3) + 4;
    SJ_SplitChunk(ck, end - start, ck, &tail);

    sj->vt->putChunk(sj, 0, ck);
    sj->vt->ungetChunk(sj, 1, &tail);

    MPV_GoNextDelimSj(sj);

    return 0;
}

__attribute__((section(".text.dvci_get_adr_size")))
int dvci_get_adr_size(int a0, int *a1, int *a2) {
    int buf[4];
    char *p;

    buf[0] = a0;
    /* (const char *): a0 holds the address as an int; (char **): buf is an int array */
    *a1 = func_003A9228((const char *)a0, (char **)buf, 0x10);

    p = (char *)buf[0];
    if (*p) buf[0] = (int)(p + 1);

    /* (const char *): buf[0] holds the address as an int; (char **): buf is an int array */
    if (a2) *a2 = func_003A9228((const char *)buf[0], (char **)buf, 0x10);

    ADXPS2_PrintfWarn(D_00454570, a0);
    ADXPS2_PrintfWarn(D_00454588, *a1);
    ADXPS2_PrintfWarn(D_00454598, *a2);

    return 1;
}
