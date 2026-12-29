/* sn-2.95.3-136 matched TU. */
/* SN C++: cIDBaseEnt_size returns a class built by a constructor. As plain C, returning a cVec,
 * its result is copied with ldl/sdl: 80 for 64 instructions. */
extern "C" {

#include "godhand/cIDBase.h"
#include "godhand/cIDManager.h"
#include "godhand/cScrSpriteDraw.h"

}

#include "godhand/cIDBaseSize.h"

/* Draws a texture entry. It takes the entry's texture, or texture b8B + 1 of resource slot b8A
 * when the entry has none; sets the colour number (the entry's own when the display's mode is 6,
 * else the mode) and the font; and draws a quad of the entry's size times its draw scale, at its
 * draw position and rotation, with texel window f70, scale f80, its colour and anchor b89. */
extern "C" __attribute__((section(".text.cIDBase_transTex")))
void cIDBase_transTex(cIDBaseObj *self, cIDBaseDraw *draw, cIDBaseEnt *ent)
{
    void *tex;

    if (ent->tex != 0)
        tex = ent->tex;
    else
        tex = cIDManager_getTexAddr(*D_003C2384, ent->b8A, ent->b8B + 1);

    if (self->mode == 6)
        draw->colorNo = ent->b8D;
    else
        draw->colorNo = self->mode;
    draw->fontNo = ent->h8E;
    /* (cScrSpriteDraw *): cIDBaseDraw is the id display's view of the draw state.
     * Two calls of cIDBaseEnt_size: retail stores the size twice (0x10($sp) and 0x20($sp)).
     * With one call bound to a local, 60 for 64 instructions.
     * The parameter order is part of the match: with colour and mode declared right after tex,
     * 7 words differ (of 64). */
    func_002C5EA8((cScrSpriteDraw *)draw, tex, ent->drawX, ent->drawY, cIDBaseEnt_size(ent).x,
                  cIDBaseEnt_size(ent).y, ent->drawRot, ent->f70[0], ent->f70[1], ent->f70[2],
                  ent->f70[3], ent->color.word, ent->b89, ent->f80);
}
