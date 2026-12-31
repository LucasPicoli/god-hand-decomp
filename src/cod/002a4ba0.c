/* sn-2.95.3-136 matched TU. */
#include "godhand/cFont.h"
#include "godhand/cMessDrawFontCode.h"

/* Glyph height for code: the slot's hE minus the glyph's 6-bit field at bit 14. */
__attribute__((section(".text.func_002A4BA0")))
int func_002A4BA0(cFont *font, unsigned short code)
{
    if (code == 0)
        return 0;
    /* The slot is read twice (0x2A4BB8). One slot pointer is 20 for 21 instructions. */
    /* (cFontGlyph *): glyph words follow the 8-byte info header (0x2A4BD0) */
    /* (short): retail sign-extends the difference (0x2A4BE0) */
    return (short)(font->slot[code >> 12].hE
        - (((((cFontGlyph *)(font->slot[code >> 12].info + 1))[code & 0xFFF].bits) >> 14)
            & 0x3F));
}
