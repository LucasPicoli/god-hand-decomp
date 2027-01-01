/* sn-2.95.3-136 matched TU. */

#include "godhand/cScrSpriteDraw.h"
#include "godhand/capVu0.h"
#include "godhand/drawPrim.h"
#include "godhand/gpPoly.h"

/* Draw texture tex on a w x h quad turned by angle, then move it toward the screen centre by
 * scale. mode says what (x, y) is: 0 the centre, 1 to 4 the corner v[0], v[1], v[2] or v[3].
 * Any other mode leaves the corners unset. */
__attribute__((section(".text.func_002C78F0")))
void func_002C78F0(void *tex, float x, float y, float w, float h, float angle, float u0, float v0,
                   float u1, float v1, unsigned int color, unsigned int mode, float scale,
                   int colorNo, int fontNo)
{
    cScrVtx v[4];
    cScrTexCfg cfg;
    float c = capVu0Cos(angle);
    float s = capVu0Sin(angle);
    float ux = w * c;
    float uy = -w * s;
    float vx = h * s;
    float vy = h * c;
    int i;
    GpPolyFT4Pkt *pkt;

    /* The arms are in retail's order, 3 before 2 (0x2C79B8 on). */
    switch (mode) {
    case 0:
        ux *= 0.5f;
        uy *= 0.5f;
        vx *= 0.5f;
        vy *= 0.5f;
        v[0].x = x - ux + vx;
        v[0].y = y + uy - vy;
        v[0].z = 65535.0f;
        v[0].w = 1.0f;
        v[1].x = x + ux + vx;
        v[1].y = y - uy - vy;
        v[1].z = 65535.0f;
        v[1].w = 1.0f;
        v[2].x = x - ux - vx;
        v[2].y = y + uy + vy;
        v[2].z = 65535.0f;
        v[2].w = 1.0f;
        v[3].x = x + ux - vx;
        v[3].y = y - uy + vy;
        v[3].z = 65535.0f;
        v[3].w = 1.0f;
        break;
    case 1:
        v[0].x = x;
        v[0].y = y;
        v[0].z = 65535.0f;
        v[0].w = 1.0f;
        v[1].x = x + ux;
        v[1].y = y - uy;
        v[1].z = 65535.0f;
        v[1].w = 1.0f;
        v[2].x = x - vx;
        v[2].y = y + vy;
        v[2].z = 65535.0f;
        v[2].w = 1.0f;
        v[3].x = x + ux - vx;
        v[3].y = y - uy + vy;
        v[3].z = 65535.0f;
        v[3].w = 1.0f;
        break;
    case 3:
        v[0].x = x + vx;
        v[0].y = y - vy;
        v[0].z = 65535.0f;
        v[0].w = 1.0f;
        v[1].x = x + ux + vx;
        v[1].y = y - uy - vy;
        v[1].z = 65535.0f;
        v[1].w = 1.0f;
        v[2].x = x;
        v[2].y = y;
        v[2].z = 65535.0f;
        v[2].w = 1.0f;
        v[3].x = x + ux;
        v[3].y = y - uy;
        v[3].z = 65535.0f;
        v[3].w = 1.0f;
        break;
    case 2:
        v[0].x = x - ux;
        v[0].y = y + uy;
        v[0].z = 65535.0f;
        v[0].w = 1.0f;
        v[1].x = x;
        v[1].y = y;
        v[1].z = 65535.0f;
        v[1].w = 1.0f;
        v[2].x = x - ux - vx;
        v[2].y = y + uy + vy;
        v[2].z = 65535.0f;
        v[2].w = 1.0f;
        v[3].x = x - vx;
        v[3].y = y + vy;
        v[3].z = 65535.0f;
        v[3].w = 1.0f;
        break;
    case 4:
        v[0].x = x - ux + vx;
        v[0].y = y + uy - vy;
        v[0].z = 65535.0f;
        v[0].w = 1.0f;
        v[1].x = x + vx;
        v[1].y = y - vy;
        v[1].z = 65535.0f;
        v[1].w = 1.0f;
        v[2].x = x - ux;
        v[2].y = y + uy;
        v[2].z = 65535.0f;
        v[2].w = 1.0f;
        v[3].x = x;
        v[3].y = y;
        v[3].z = 65535.0f;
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
    pkt = Gp_draw_polyFT4(v, color, 1, tex, D_003C11B0, 0x1CF0, &cfg, colorNo, fontNo);
    if (pkt != 0) {
        pkt->test.data = SCR_PKT_TAG;
    }
}
