/* sn-2.95.3-136 matched TU. */
/* Built with fp_hazard_rules "mtc1": retail has a nop between mtc1 and cvt.s.w (0x2AB040). */
/* SN C++: cIDBaseEnt_size returns a class built by a constructor. As plain C, returning a cVec,
 * its result is copied with ldl/sdl: 67 for 49 instructions. */
extern "C" {

#include "godhand/cIDBase.h"
#include "godhand/cIDManager.h"
#include "godhand/cScrSpriteDraw.h"

}

#include "godhand/cIDBaseSize.h"

/* IDENT_FLAG_ZERO_FILL as 0 or 1. Retail reads only the flags' second byte (0x2AB054), as a test
 * returning a byte does; the helper is our guess. */
static inline unsigned char isZeroFill(int flags)
{
    return (flags >> IDENT_FLAG_ZERO_FILL_BIT) & 1;
}

/* Draws a number entry. It sets the colour number (the entry's own when the display's mode is 6,
 * else the mode) and the font, and draws the entry's number in b8C digits at its draw position,
 * in its colour, anchored by b89. The scaled width is split evenly between the digits, f70[0] is
 * the gap between them, and IDENT_FLAG_ZERO_FILL keeps the leading zeros. */
extern "C" __attribute__((section(".text.cIDBase_transSprite")))
void cIDBase_transSprite(cIDBaseObj *self, cIDBaseDraw *draw, cIDBaseEnt *ent)
{
    if (self->mode == 6)
        draw->colorNo = ent->b8D;
    else
        draw->colorNo = self->mode;
    draw->fontNo = ent->h8E;
    /* (cScrSpriteDraw *): cIDBaseDraw is the id display's view of the draw state.
     * Two calls of cIDBaseEnt_size: retail stores the size twice (0x0($sp) and 0x10($sp)).
     * With one call bound to a local, 45 for 49 instructions.
     * The prototype's order is part of the match: with gap declared before color, 17 words
     * differ (of 49). */
    func_002C70A8((cScrSpriteDraw *)draw, ent->b8C, ent->number, ent->drawX, ent->drawY,
                  cIDBaseEnt_size(ent).x / ent->b8C, cIDBaseEnt_size(ent).y, ent->color.word,
                  isZeroFill(ent->flags), ent->b89, ent->b8B,
                  ent->b8A, ent->f70[0]);
}
