/* ee-2.9-991111 matched TU. */
#include "godhand/sif.h"

__attribute__((section(".text._sceRpcGetFPacket2")))
void *_sceRpcGetFPacket2(sceSifRpcState *s, int i)
{
    if (i < 0 || i >= s->clientTableLen) {
        return _sceRpcGetFPacket(s);
    }
    return (char *)s->clientTable + i * 64;
}
