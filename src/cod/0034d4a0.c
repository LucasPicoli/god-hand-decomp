/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

extern void *SFH_Create(void *buf, int size);
extern void sfhds_DoProcessHdr(void *h, SfdHdInf *p);
extern void SFH_Destroy(void *h);

__attribute__((section(".text.SFHDS_ProcessHdr")))
void SFHDS_ProcessHdr(SfdHdInf *p)
{
    void *h;

    h = SFH_Create(p->raw, p->len);
    if (h == 0) return;
    sfhds_DoProcessHdr(h, p);
    SFH_Destroy(h);
}
