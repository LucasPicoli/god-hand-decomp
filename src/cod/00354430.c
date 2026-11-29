#include "godhand/criStm.h"
#include "godhand/sftim.h"

__attribute__((section(".text.sfmpv_CopyPicUsrInf")))
void sfmpv_CopyPicUsrInf(SfdUsrBuf *dst, SfdUsrBuf *src)
{
    func_003A5148(dst->buf, src->buf, src->len);
    dst->len = src->len;
}
