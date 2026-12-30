/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/libpad.h"

__attribute__((section(".text.scePadGetModVersion")))
int scePadGetModVersion(void)
{
    D_0077C300.cmd = 0x12;
    if (sceSifCallRpc(D_0077C0C0, 1, 0, &D_0077C300, 0x80, &D_0077C300, 0x80, 0, 0) < 0) {
        return 0;
    }
    return D_0077C300.a;
}

__attribute__((section(".text.sceSifAllocIopHeap")))
int sceSifAllocIopHeap(int size)
{
    if (D_003FAEF4 < 0) {
        return 0;
    }
    D_00781840 = size;
    /* (sceSifClientData *): globals.h declares it as bytes */
    if (sceSifCallRpc((sceSifClientData *)D_007817C0, 1, 0, &D_00781840, 4, &D_00781800, 4, 0, 0)
        < 0) {
        return 0;
    }
    return D_00781800;
}
