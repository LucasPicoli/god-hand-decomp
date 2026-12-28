/* sn-2.95.3-136 matched TU. */

#include "godhand/cScrSpriteDraw.h"
#include "godhand/gameWork.h"

/* The draw method in cCockEventEdge's table (0x41DF04). Draws two flat quads across the screen, 4
 * high at y = 0 and 3 high at y = 445 before drawInit's shift of (1.0, 1.0), unless the sub screen
 * is open or this is the boot room. Their colour is 0, so their alpha is too, and drawPolyF's
 * packet only passes alpha above 1 (0x2C680C). self isn't read. */
__attribute__((section(".text.func_0013D288")))
void func_0013D288(void *self)
{
    /* GAMEWORK_AT: with a plain D_007474A0.flags5E4, 45 for 44 instructions. */
    if (!(GAMEWORK_AT(flags5E4) & SYSFLAG_SUBSCR_ON) &&
        D_007474A0.room != GAMEWORK_ROOM_NOPLAYER) {
        cScrSpriteDraw_drawInit(D_003C2FB0);
        cScrSpriteDraw_drawPolyF(D_003C2FB0, 0.0f, 0.0f, 512.0f, 4.0f, 0);
        cScrSpriteDraw_drawPolyF(D_003C2FB0, 0.0f, 445.0f, 512.0f, 3.0f, 0);
    }
}
