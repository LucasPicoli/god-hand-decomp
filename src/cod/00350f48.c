/* cygnus-2.96 matched TU. */
#include "godhand/Sfd.h"
#include "godhand/MpvHandle.h"
#include "godhand/criStm.h"
#include "godhand/newlibStdlib.h"

/* Whether the delimiter at ptr leaves nothing safe to refresh from.
 * Returns 1 for a null pointer, for the start of the first run or the 3 bytes after it, for a code
 * that is not wholly inside the ring's two runs, for any other kind of code, and for a GSC or PSC
 * whose search finds nothing or ptr itself. Returns 0 for an SHC or SEC, when flags asks for no
 * higher level, and when the search finds another one.
 * flags is also the search's out word: retail passes the address flags was saved at (0x350F6C,
 * 0x3510C8). */
__attribute__((section(".text.sfmpv_NeedSafeDlmRefresh")))
int sfmpv_NeedSafeDlmRefresh(SfdRbSpan *rb, int flags, Sint8 *ptr)
{
    unsigned char code[4];
    Sint8 *found;
    int n;

    if (ptr == 0)
        return 1;
    if (ptr == rb->ptr0)
        return 1;
    if (ptr > rb->ptr0 && ptr - rb->ptr0 < 4)
        return 1;
    if (ptr >= rb->ptr0 && ptr < rb->ptr0 + rb->len0) {
        n = ptr - (rb->ptr0 + rb->len0) + 4;
        if (n > 0) {
            if (rb->len1 < n)
                return 1;
            func_003A5148(code, ptr, 4 - n);
            func_003A5148(code + 4 - n, rb->ptr1, n);
        } else {
            memcpy(code, ptr, 4);
        }
    } else if (ptr >= rb->ptr1 && ptr < rb->ptr1 + rb->len1) {
        n = ptr - (rb->ptr1 + rb->len1) + 4;
        if (n > 0)
            return 1;
        memcpy(code, ptr, 4);
    } else {
        return 1;
    }
    switch (MPV_CheckDelim(code)) {
    case MPV_DLM_GSC:
        if (flags & MPV_DLM_SHC) {
            found = sfmpv_SearchDelim(rb, MPV_DLM_GSC, &flags);
            if (found == 0 || found == ptr)
                return 1;
        }
        break;
    case MPV_DLM_PSC:
        if (flags & (MPV_DLM_SHC | MPV_DLM_GSC)) {
            found = sfmpv_SearchDelim(rb, MPV_DLM_PSC, &flags);
            if (found == 0 || found == ptr)
                return 1;
        }
        break;
    case MPV_DLM_SHC:
    case MPV_DLM_SEC:
        return 0;
    default:
        return 1;
    }
    return 0;
}
