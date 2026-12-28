/* sn-2.95.3-136 */
#include "godhand/seqNode.h"
#include "godhand/globals.h"

extern SeqNode *(*D_003F2810[])(signed char chNo);  /* the voice node allocators */

/* Take a free voice node for channel number chNo with the selected allocator. */
__attribute__((section(".text.SdeVregOpen")))
SeqNode *SdeVregOpen(int chNo)
{
    return D_003F2810[D_0076A7AC](chNo);
}
