/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"
#include "godhand/criSjIf.h"

extern int sj_hexstr_to_val(Sint8 *s);
extern int D_00758400[2];
extern int DTX_CallUrpc(int cmd, void *in, int nin, void *out, int nout);

__attribute__((section(".text.SJ_GetTagContent")))
void SJ_GetTagContent(Sint8 *tag, SjChunk *out)
{
    out->data = tag + 0x10;
    out->len = sj_hexstr_to_val(tag + 8);
}

__attribute__((section(".text.SJRMT_GetNumData")))
int SJRMT_GetNumData(int a, int b)
{
    D_00758400[0] = a;
    D_00758400[1] = b;
    DTX_CallUrpc(0x29, D_00758400, 2, D_00758500, 1);
    return D_00758500[0];
}
