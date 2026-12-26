/* cygnus-2.96 matched TU. */
#include "godhand/Sfd.h"

typedef signed char Sint8;
typedef signed int  Sint32;

typedef struct {
    Sint8  pad0[8204];
    Sint32 f8204;
} SFD;



__attribute__((section(".text.sfadxt_RingGetRead")))
Sint32 sfadxt_RingGetRead(SFD *sfd, Sint8 **pdata, Sint32 *plen)
{
    SfdRbSpan ck;
    Sint32 r;

    r = SFBUF_RingGetRead(sfd, sfd->f8204, &ck);
    *pdata = ck.ptr0;
    *plen = ck.len0;
    return r;
}
