/* cygnus-2.96: clear a 0x128-byte work block and set its channel count to 8 (0x36CA68). */

#include "godhand/criStm.h"
#include "godhand/sfxalp.h"

extern SfxAlpWork D_003F1EC8;

__attribute__((section(".text.sfxalp_InitLibWork")))
void sfxalp_InitLibWork(void)
{
    SfxAlpWork *w = &D_003F1EC8;

    func_003A52F0(w, 0, sizeof(SfxAlpWork));
    w->nHn = 8;
}
