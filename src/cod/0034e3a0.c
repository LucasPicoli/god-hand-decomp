/* cygnus-2.96: sfmps_RingGetRead, fetches the current read chunk of the stream; when a new
 * sector-aligned chunk of at least 2 KiB arrives, notifies the read callback once. */
#include "godhand/mwsfd.h"
extern int SFBUF_RingGetRead(SftimHn *hn, int sj, SfdRbSpan *ck);

__attribute__((section(".text.sfmps_RingGetRead")))
int sfmps_RingGetRead(SftimHn *hn, char **ptr, int *len, int unused, int *end)
{
    SfdRbSpan ck;
    int ret;

    ret = SFBUF_RingGetRead(hn, hn->ch.sj, &ck);
    if (ret == 0) {
        *len = ck.len0;
        *end = ck.len0 + ck.len1;
        *ptr = ck.ptr0;
        if (*len >= 0x800 && ck.ptr0 != hn->lastRead && !(hn->readPos & 0x7FF)) {
            void (*cb)(void *, char *, int) = hn->readCb;
            void *obj = hn->readCbObj;
            if (cb != 0)
                cb(obj, ck.ptr0, *len);
            hn->lastRead = *ptr;
        }
        return 0;
    }
    return ret;
}
