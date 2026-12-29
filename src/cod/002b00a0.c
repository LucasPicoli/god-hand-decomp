/* sn-2.95.3-136 matched TU. */
#include "godhand/cMessDrawFont.h"
#include "godhand/cScrSpriteDraw.h"
#include "godhand/cIDManager.h"
#include "godhand/drawPrim.h"
#include "godhand/gameWork.h"

/* func_002B00A0: when the halfword after the 0xA8xx command at the cursor equals unk54, draw
 * texture 0x2F of D_003C2388 as a 34x34 quad whose left edge is unk88 + 8 and whose middle is
 * unk8C + 13; when GameWork.language is set, 4 right instead of 8 and 4 lower. With flags bit 0
 * (ruby text is drawn) it is lower by (unk34[1] + 12) * zoomY. frame is not read:
 * cMessDrawFont_draw passes its stack frame to cMessDrawFont_execCommand (0x2AF964), which hands
 * it on to its command functions. */
__attribute__((section(".text.func_002B00A0")))
void func_002B00A0(cMessDrawFont *self, cMessDrawFrame *frame)
{
    cScrTexCfg cfg;
    cScrTexCfg *uv;
    cScrVtx vt[4];
    float x, y, c;

    if (self->cursor[1] != self->unk54)
        return;
    x = self->unk88;
    y = self->unk8C;
    if (self->flags & 1)
        y += (self->unk34[1] + 12.0f) * self->zoomY;
    if (D_007474A0.language == 0) {
        x += 8.0f;
    } else {
        x += 4.0f;
        y += 4.0f;
    }
    c = y + 13.0f;
    /* The config's address is held in s0 across cIDManager_getTexAddr_2ACE28 (addiu s0,sp,16 at
     * 0x2B014C, move t2,s0 at 0x2B01D8); passing &cfg at the call gives 87 instructions for 90. */
    uv = &cfg;
    cfg.mode = SCR_TEX_RECT;
    cfg.u0 = 0.0f;
    cfg.v0 = 1.0f;
    cfg.u1 = 1.0f;
    cfg.v1 = 0.0f;
    /* The corners are written field by field (with cScrVtx_set, 96 for 90 instructions) in the
     * order 0, 2, 1, 3; in the order 0, 1, 2, 3, 30 words differ (of 90). */
    vt[0].x = x;
    vt[0].y = c + 17.0f;
    vt[0].z = 65535.0f;
    vt[0].w = 1.0f;
    vt[2].x = x;
    vt[2].y = c - 17.0f;
    vt[2].z = 65535.0f;
    vt[2].w = 1.0f;
    vt[1].x = x + 34.0f;
    vt[1].y = c + 17.0f;
    vt[1].z = 65535.0f;
    vt[1].w = 1.0f;
    vt[3].x = x + 34.0f;
    vt[3].y = c - 17.0f;
    vt[3].z = 65535.0f;
    vt[3].w = 1.0f;
    Gp_draw_polyFT4(vt, 0x80808080, 1, cIDManager_getTexAddr_2ACE28(D_003C2388, 0x2F),
                    0x3B00, 0x1CF0, uv, 6, 2);
}
