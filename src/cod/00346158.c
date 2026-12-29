/* cygnus-2.96 */
#include "godhand/mwsfd.h"

extern int Forward328098_349B88(void *);
extern int SFD_TermSupply(void *);

__attribute__((section(".text.mwPlyChkSupply")))
void mwPlyChkSupply(MwsfdHn *mw)
{
    void *object = mw->stm;
    SftimHn *sfd = mw->sfd;
    if (object == 0)
        return;
    if (Forward328098_349B88(object) != 3)
        return;
    SFD_TermSupply(sfd);
}
