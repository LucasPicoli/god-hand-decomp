/* sn-2.95.3-136 matched TU. */

extern "C" {

#include "godhand/pack.h"

/* addr rounded up to a multiple of align. */
static __inline__ unsigned int Pack_alignUp(const unsigned int &addr, const unsigned int &align)
{
    return addr + (align - addr % align) % align;
}

/* Index of key in a keyed pack's key table, which follows the offset table aligned up to 8 bytes;
 * -1 when the pack isn't keyed (func_00151630 != 3) or the key is missing. */
__attribute__((section(".text.func_00152340")))
int func_00152340(Pack *pack, long key)
{
    long *keys;
    int i;

    /* casts: the end of the offset table is rounded up as a number */
    keys = (long *)Pack_alignUp((unsigned int)&pack->ofs[pack->count], 8);
    if (func_00151630(pack) != 3) {
        return -1;
    }
    for (i = 0; i < pack->count; i++) {
        if (keys[i] == key) {
            return i;
        }
    }
    return -1;
}

}
