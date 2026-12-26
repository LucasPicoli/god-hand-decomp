/* sn-2.95.3-136 matched TU. */
#include "godhand/cScrSpriteDraw.h"
#include "godhand/capVu0.h"
#include "godhand/drawPrim.h"
#include "godhand/fpu.h"

/* Texture tex on a w x h quad rotated by angle (capVu0Cos, capVu0Sin), scaled by scale about the
 * screen's vertical centre line and tinted by the packed colour; nothing is drawn without a
 * texture (0x2C5F18).
 * - mode picks the anchor through jump table D_0044C300: 0 centres the quad on (x, y), 1 to 4
 *   put v[0], v[1], v[2] or v[3] there. The test is unsigned (sltiu at 0x2C5F48), so any other
 *   mode, negative ones too, leaves v unset.
 * - Each colour channel is scaled and truncated in place, 0 when negative. */
__attribute__((section(".text.func_002C5EA8")))
void func_002C5EA8(cScrSpriteDraw *self, void *tex, unsigned int color, unsigned int mode,
                   float x, float y, float w, float h, float angle,
                   float u0, float v0, float u1, float v1, float scale)
{
    cScrVtx v[4];
    cScrTexCfg cfg;
    float c, s, hw, hh, wc, ws, hc, hs;
    unsigned int a, b, g, r;
    void *pkt;
    int i;

    if (tex == 0) {
        return;
    }
    x += self->shiftX;
    y += self->shiftY;
    c = capVu0Cos(angle);
    s = capVu0Sin(angle);
    hw = w * self->scaleX;
    hh = h * self->scaleY;
    wc = hw * c;
    ws = -hw * s;
    hs = hh * s;
    hc = hh * c;
    /* The arms are in retail's block order, 3 before 2: in ascending order, 72 words differ
     * (of 426). */
    switch (mode) {
    case 0:
        wc *= 0.5f;
        ws *= 0.5f;
        hs *= 0.5f;
        hc *= 0.5f;
        v[0].x = x - wc + hs;
        v[0].y = y + ws - hc;
        v[0].z = self->clip;
        v[0].w = 1.0f;
        v[1].x = x + wc + hs;
        v[1].y = y - ws - hc;
        v[1].z = self->clip;
        v[1].w = 1.0f;
        v[2].x = x - wc - hs;
        v[2].y = y + ws + hc;
        v[2].z = self->clip;
        v[2].w = 1.0f;
        v[3].x = x + wc - hs;
        v[3].y = y - ws + hc;
        v[3].z = self->clip;
        v[3].w = 1.0f;
        break;
    case 1:
        v[0].x = x;
        v[0].y = y;
        v[0].z = self->clip;
        v[0].w = 1.0f;
        v[1].x = x + wc;
        v[1].y = y - ws;
        v[1].z = self->clip;
        v[1].w = 1.0f;
        v[2].x = x - hs;
        v[2].y = y + hc;
        v[2].z = self->clip;
        v[2].w = 1.0f;
        v[3].x = x + wc - hs;
        v[3].y = y - ws + hc;
        v[3].z = self->clip;
        v[3].w = 1.0f;
        break;
    case 3:
        v[0].x = x + hs;
        v[0].y = y - hc;
        v[0].z = self->clip;
        v[0].w = 1.0f;
        v[1].x = x + wc + hs;
        v[1].y = y - ws - hc;
        v[1].z = self->clip;
        v[1].w = 1.0f;
        v[2].x = x;
        v[2].y = y;
        v[2].z = self->clip;
        v[2].w = 1.0f;
        v[3].x = x + wc;
        v[3].y = y - ws;
        v[3].z = self->clip;
        v[3].w = 1.0f;
        break;
    case 2:
        v[0].x = x - wc;
        v[0].y = y + ws;
        v[0].z = self->clip;
        v[0].w = 1.0f;
        v[1].x = x;
        v[1].y = y;
        v[1].z = self->clip;
        v[1].w = 1.0f;
        v[2].x = x - wc - hs;
        v[2].y = y + ws + hc;
        v[2].z = self->clip;
        v[2].w = 1.0f;
        v[3].x = x - hs;
        v[3].y = y + hc;
        v[3].z = self->clip;
        v[3].w = 1.0f;
        break;
    case 4:
        v[0].x = x - wc + hs;
        v[0].y = y + ws - hc;
        v[0].z = self->clip;
        v[0].w = 1.0f;
        v[1].x = x + hs;
        v[1].y = y - hc;
        v[1].z = self->clip;
        v[1].w = 1.0f;
        v[2].x = x - wc;
        v[2].y = y + ws;
        v[2].z = self->clip;
        v[2].w = 1.0f;
        v[3].x = x;
        v[3].y = y;
        v[3].z = self->clip;
        v[3].w = 1.0f;
        break;
    }
    for (i = 0; i < 4; i++) {
        v[i].x = v[i].x * scale + D_003C1184 * (1.0f - scale) * 0.5f;
    }
    cfg.mode = SCR_TEX_RECT;
    cfg.u0 = u0;
    cfg.v0 = v0;
    cfg.u1 = u1;
    cfg.v1 = v1;
    /* fpu_truncNonNeg written out at each call, on one float temporary: 28 words differ (of 426);
     * as f < 0.0f ? 0 : (int)f, 489 for 426 instructions. */
    a = fpu_truncNonNeg((color >> 24 & 0xFF) * self->alphaScale);
    b = fpu_truncNonNeg((color >> 16 & 0xFF) * self->blueScale);
    g = fpu_truncNonNeg((color >> 8 & 0xFF) * self->greenScale);
    r = fpu_truncNonNeg((color & 0xFF) * self->redScale);
    pkt = Gp_draw_polyFT4(v, (a << 24) | (b << 16) | (g << 8) | r, 1, tex, D_003C11B0, 0x1CF0, &cfg,
                          self->colorNo, self->fontNo);
    /* (char *), (long *): the packet's GS TEST_1 value, 64 bits at byte 0x1A0 (its register
     * address, 0x47, is at 0x1A8: 0x15BED4 in Gp_draw_polyFT4), as in 002c5548.c. */
    if (pkt != 0) *(long *)((char *)pkt + 0x1A0) = SCR_PKT_TAG;
}
