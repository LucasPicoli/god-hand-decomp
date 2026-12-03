/* sn-2.95.3-136 matched TU. */
#include "godhand/cIDManager.h"
#include "godhand/cScrSpriteDraw.h"

/* Draw sprite-sheet cell `cell` of texture `no` (pair `slot`, falling back to pair 1
 * entry 0x1C) centred at (x, y). */
__attribute__((section(".text.func_002C6D48")))
void func_002C6D48(cScrSpriteDraw *draw, int cell, unsigned int color, short no, float x, float y, float w, float h, int slot) {
    unsigned int tex;
    int m;

    m = (unsigned short)slot;
    if (no == 0) {
        tex = (unsigned int)cIDManager_getTexAddr(D_003C2388, 1, 0x1C);
    } else {
        tex = (unsigned int)cIDManager_getTexAddr(D_003C2388, m, no + 1);
    }
    if (tex == 0) {
        tex = (unsigned int)cIDManager_getTexAddr(D_003C2388, 1, 0x1C);
    }
    switch (cell) {
    case 0:
        cScrSpriteDraw_drawTexCentered(draw, tex, x, y, w, h, 0.0f, 0.0f, 0.25f, 0.25f, color);
        break;
    case 1:
        cScrSpriteDraw_drawTexCentered(draw, tex, x, y, w, h, 0.25f, 0.0f, 0.5f, 0.25f, color);
        break;
    case 2:
        cScrSpriteDraw_drawTexCentered(draw, tex, x, y, w, h, 0.5f, 0.0f, 0.75f, 0.25f, color);
        break;
    case 3:
        cScrSpriteDraw_drawTexCentered(draw, tex, x, y, w, h, 0.75f, 0.0f, 1.0f, 0.25f, color);
        break;
    case 4:
        cScrSpriteDraw_drawTexCentered(draw, tex, x, y, w, h, 0.0f, 0.25f, 0.25f, 0.5f, color);
        break;
    case 5:
        cScrSpriteDraw_drawTexCentered(draw, tex, x, y, w, h, 0.25f, 0.25f, 0.5f, 0.5f, color);
        break;
    case 6:
        cScrSpriteDraw_drawTexCentered(draw, tex, x, y, w, h, 0.5f, 0.25f, 0.75f, 0.5f, color);
        break;
    case 7:
        cScrSpriteDraw_drawTexCentered(draw, tex, x, y, w, h, 0.75f, 0.25f, 1.0f, 0.5f, color);
        break;
    case 8:
        cScrSpriteDraw_drawTexCentered(draw, tex, x, y, w, h, 0.0f, 0.5f, 0.25f, 0.75f, color);
        break;
    case 9:
        cScrSpriteDraw_drawTexCentered(draw, tex, x, y, w, h, 0.25f, 0.5f, 0.5f, 0.75f, color);
        break;
    case -1:
        cScrSpriteDraw_drawTexCentered(draw, tex, x, y, w, h, 0.5f, 0.75f, 0.75f, 1.0f, color);
        break;
    case -2:
        cScrSpriteDraw_drawTexCentered(draw, tex, x, y, w, h, 0.5f, 0.5f, 0.75f, 0.75f, color);
        break;
    case -3:
        cScrSpriteDraw_drawTexCentered(draw, tex, x, y, w, h, 0.75f, 0.5f, 1.0f, 0.75f, color);
        break;
    default:
        cScrSpriteDraw_drawTexCentered(draw, tex, x, y, w, h, 0.75f, 0.5f, 1.0f, 0.75f, color);
        break;
    }
}
