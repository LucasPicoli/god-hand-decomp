/* cygnus-2.96 matched TU. */
#include "godhand/Sfd.h"

#include "godhand/criSjIf.h"
#include "godhand/sftim.h"
#include "godhand/sfbufCnt.h"

__attribute__((section(".text.sfadxt_RingGetRead")))
int sfadxt_RingGetRead(SftimHn *hn, Sint8 **data, Sint32 *len)
{
    SfdRbSpan ck;
    Sint32 r;

    r = SFBUF_RingGetRead(hn, hn->aud.ch, &ck);
    *data = ck.ptr0;
    *len = ck.len0;
    return r;
}
