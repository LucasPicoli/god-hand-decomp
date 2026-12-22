/* sn-2.95.3-136 matched TU. */
#include "godhand/cScrSpriteDraw.h"
#include "godhand/capVu0.h"
#include "godhand/drawPrim.h"

#define SCR_LINE_DEPTH  65535.0f       /* vertex depth of the outline */

/* Outline of a w x h rectangle rotated by angle (capVu0Cos, capVu0Sin at 0x2C68AC, 0x2C68B8):
 * - mode picks the anchor through jump table D_0044C320 (0x2C68C4..0x2C68F0): 0 centres it
 *   on (x, y) + shift (sizes halved, 0x2C68F8); 1 to 4 put v[0], v[1], v[3] or v[2] there
 *   (0x2C6998, 0x2C6A58, 0x2C69F8, 0x2C6AC8). The test is unsigned, so any other mode,
 *   negative ones too, leaves v unset (0x2C68C4). Every vertex has depth 65535 and w 1.
 * - v[4], a copy of v[0] taken before the scaling, closes the strip (0x2C6B34..0x2C6B6C).
 * - The x of v[0] to v[3], not v[4], is scaled by scale about half of D_003C1184
 *   (0x2C6B78..0x2C6BB8), so with a scale other than 1 the last segment ends at v[0]'s
 *   unscaled x.
 * - The four channels of color are scaled (func_0031ED08 at 0x2C6BF8..0x2C6CCC) and packed
 *   for Draw_Line_sc (0x2C6CF4). */
__attribute__((section(".text.cScrSpriteDraw_drawRectLine")))
void cScrSpriteDraw_drawRectLine(cScrSpriteDraw *self, float x, float y, float w, float h,
                                 float angle, unsigned int color, float scale, int mode)
{
    float v[5][4];
    float px = x + self->shiftX;
    float py = y + self->shiftY;
    float c = capVu0Cos(angle);
    float s = capVu0Sin(angle);
    float wc = w * c;
    float ws = -w * s;
    float hs = h * s;
    float hc = h * c;
    unsigned int a, b, g, r;
    float *dst, *src;
    int n;
    int i;

    /* The arms are in retail's block order (3 before 2), and each fills v[3] before v[2]:
     * in ascending order 36 words differ, with v[2] first the body is 8 instructions short. */
    switch (mode) {
    case 0:
        wc *= 0.5f;
        ws *= 0.5f;
        hs *= 0.5f;
        hc *= 0.5f;
        v[0][0] = px - wc + hs;
        v[0][1] = py + ws - hc;
        v[0][2] = SCR_LINE_DEPTH;
        v[0][3] = 1.0f;
        v[1][0] = px + wc + hs;
        v[1][1] = py - ws - hc;
        v[1][2] = SCR_LINE_DEPTH;
        v[1][3] = 1.0f;
        v[3][0] = px - wc - hs;
        v[3][1] = py + ws + hc;
        v[3][2] = SCR_LINE_DEPTH;
        v[3][3] = 1.0f;
        v[2][0] = px + wc - hs;
        v[2][1] = py - ws + hc;
        v[2][2] = SCR_LINE_DEPTH;
        v[2][3] = 1.0f;
        break;
    case 1:
        v[0][0] = px;
        v[0][1] = py;
        v[0][2] = SCR_LINE_DEPTH;
        v[0][3] = 1.0f;
        v[1][0] = px + wc;
        v[1][1] = py - ws;
        v[1][2] = SCR_LINE_DEPTH;
        v[1][3] = 1.0f;
        v[3][0] = px - hs;
        v[3][1] = py + hc;
        v[3][2] = SCR_LINE_DEPTH;
        v[3][3] = 1.0f;
        v[2][0] = px + wc - hs;
        v[2][1] = py - ws + hc;
        v[2][2] = SCR_LINE_DEPTH;
        v[2][3] = 1.0f;
        break;
    case 3:
        v[0][0] = px + hs;
        v[0][1] = py - hc;
        v[0][2] = SCR_LINE_DEPTH;
        v[0][3] = 1.0f;
        v[1][0] = px + wc + hs;
        v[1][1] = py - ws - hc;
        v[1][2] = SCR_LINE_DEPTH;
        v[1][3] = 1.0f;
        v[3][0] = px;
        v[3][1] = py;
        v[3][2] = SCR_LINE_DEPTH;
        v[3][3] = 1.0f;
        v[2][0] = px + wc;
        v[2][1] = py - ws;
        v[2][2] = SCR_LINE_DEPTH;
        v[2][3] = 1.0f;
        break;
    case 2:
        v[0][0] = px - wc;
        v[0][1] = py + ws;
        v[0][2] = SCR_LINE_DEPTH;
        v[0][3] = 1.0f;
        v[1][0] = px;
        v[1][1] = py;
        v[1][2] = SCR_LINE_DEPTH;
        v[1][3] = 1.0f;
        v[3][0] = px - wc - hs;
        v[3][1] = py + ws + hc;
        v[3][2] = SCR_LINE_DEPTH;
        v[3][3] = 1.0f;
        v[2][0] = px - hs;
        v[2][1] = py + hc;
        v[2][2] = SCR_LINE_DEPTH;
        v[2][3] = 1.0f;
        break;
    case 4:
        v[0][0] = px - wc + hs;
        v[0][1] = py + ws - hc;
        v[0][2] = SCR_LINE_DEPTH;
        v[0][3] = 1.0f;
        v[1][0] = px + hs;
        v[1][1] = py - hc;
        v[1][2] = SCR_LINE_DEPTH;
        v[1][3] = 1.0f;
        v[3][0] = px - wc;
        v[3][1] = py + ws;
        v[3][2] = SCR_LINE_DEPTH;
        v[3][3] = 1.0f;
        v[2][0] = px;
        v[2][1] = py;
        v[2][2] = SCR_LINE_DEPTH;
        v[2][3] = 1.0f;
        break;
    }
    /* A word loop counting down to -1: a for loop over the floats is 2 instructions short. */
    dst = v[4];
    n = 3;
    src = v[0];
    do {
        *dst = *src;
        src++;
        dst++;
    } while (--n != -1);
    for (i = 0; i < 4; i++) {
        v[i][0] = v[i][0] * scale + D_003C1184 * (1.0f - scale) * 0.5f;
    }
    a = SCR_CHAN(color, 24, self->alphaScale);
    b = SCR_CHAN(color, 16, self->blueScale);
    g = SCR_CHAN(color, 8, self->greenScale);
    r = SCR_CHAN(color, 0, self->redScale);
    Draw_Line_sc(v, 4, (a << 24) | (b << 16) | (g << 8) | r, 1);
}
