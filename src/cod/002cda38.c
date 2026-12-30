/* cygnus-2.96 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/criStm.h"
#include "godhand/sftim.h"
#include "godhand/sfbufCnt.h"

extern int func_0034C2D0(void *, int, void *, int);

__attribute__((section(".text.SFMPVP_IsSceMpegUsed")))
int SFMPVP_IsSceMpegUsed(SftimHn *hn) {
    return hn->mpv.work->vid.ctl.state != 0;
}

__attribute__((section(".text.func_0032F4C8")))
int func_0032F4C8(void *a0) {
    return *(signed char *)((char *)a0 + 0xAC);
}

/* True while the voice holds a sound-driver handle. */
__attribute__((section(".text.cSndSeVoice_IsActive")))
int cSndSeVoice_IsActive(cSndSeVoice *v) {
    return v->handle != 0;
}

__attribute__((section(".text.MEM_Copy")))
void *MEM_Copy(void *dst, const void *src, int n) {
    return func_003A5148(dst, src, n);
}

__attribute__((section(".text.SFBUF_RingGetRead")))
int SFBUF_RingGetRead(SftimHn *hn, int ch, SfdRbSpan *span)
{
    return func_0034C2D0(hn, ch, span, 1);
}

__attribute__((section(".text.SFTIM_GetTime")))
int SFTIM_GetTime(void *a0, void *a1, void *a2) {
    char *p = (char *)a0 + 0xD30;
    *(int *)a1 = *(int *)(p + 0x28C);
    *(int *)a2 = *(int *)(p + 0x290);
    return 0;
}
