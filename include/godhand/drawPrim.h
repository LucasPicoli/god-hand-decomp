/* include/godhand/drawPrim.h - the screen-space primitive drawers (sn code at 0x15B880..0x15F2D8),
 * and drawCircleLine after them (0x15F2E0). */
#ifndef GODHAND_DRAWPRIM_H
#define GODHAND_DRAWPRIM_H

#include "godhand/cVecType.h"

struct cScrVtx;
struct cScrTexCfg;

/* The draw context Gp_draw_poly4 takes: register values the packet uses in place of its own. */
typedef struct PolyCtx {
    int mode;                           /* 0x00 POLYCTX_* */
    char pad04[0x30 - 4];
    long test;                          /* 0x30 TEST_1 value (0x15BC38, register 0x47 at 0x15B95C) */
    long alpha;                         /* 0x38 ALPHA_1 value (0x15BC50, 0x42 at 0x15B950) */
    char pad40[0x48 - 0x40];
} PolyCtx;

#define POLYCTX_TEST    0x20            /* the packet's TEST_1 is ctx->test (0x15BC2C) */
#define POLYCTX_ALPHA   0x40            /* the packet's ALPHA_1 is ctx->alpha (0x15BC44) */

/* Start a draw context with no register values of its own; returns self (003077e8.c). */
PolyCtx *func_00307840(PolyCtx *self);

/* Queue a four-vertex polygon packet; returns the packet, or 0 when the queue is full. */
extern void *Gp_draw_poly4(void *v, int color, int count, void *ctx, int a5, int a6);

/* Queue a quad of half sizes hw and hh at depth z through Gp_draw_poly4: turned by angle about z,
 * scaled to the screen, then centred on the screen position (x, y). With flags bit 0 set, the
 * middle of its left edge is at (x, y) instead of its centre. */
void func_0015C928(float x, float y, float z, float hw, float hh, int color, float angle,
                   void *ctx, int a5, int a6, unsigned int flags);

/* Queue a textured quad over the two corners v[0] and v[1] from the texture image tex,
 * with the UV rectangle in cfg; returns the packet, or 0 when the queue is full.
 * The last two args are the queue kind and prio (drawQueue.h). cScrSpriteDraw_drawTex
 * passes colorNo and fontNo (jal 0x2C5E64); cScrSheet_drawCellBox passes 6 and 2
 * (jal 0x2B2040). */
void *Gp_draw_texSprite(struct cScrVtx *v, unsigned int color, int arg2, void *tex,
                        unsigned int tbp, int cbp, struct cScrTexCfg *cfg, int kind, int prio);

/* Queue a textured sprite over the two corners v[0] and v[1] from a kind-0 TIM2
 * file, with the UV rectangle in cfg; returns the packet, or 0 when the heap is
 * full. cScrSpriteDraw_drawTex calls it when the file starts with TIM2 magic
 * (jal at 0x2C5E2C) and passes D_003C11B0 as tbp and its own colorNo and fontNo.
 * tbp is unsigned, as on the twin Gp_draw_texSprite. func_0015E0A0 takes int tbp
 * (tim2.h); the unsigned argument still matches. arg2 is not read. */
void *Gp_draw_tim2Sprite(struct cScrVtx *v, unsigned int color, int arg2, void *tex,
                    unsigned int tbp, int cbp, struct cScrTexCfg *cfg, int kind, int prio);

/* Queue a flat sprite over the corners v[0] and v[1] in the packed colour color,
 * with cfg's texel window and TEST value when cfg asks for them; kind and prio
 * say where it is queued. Returns the packet, or 0 when the buffer is full.
 * tex is not read. */
void *Gp_draw_flatSprite(struct cScrVtx *v, unsigned int color, void *tex, struct cScrTexCfg *cfg,
                         int kind, int prio);

/* Retail's definitions of both are empty, so their types come from retail's names,
 * Circle_line2__FPCffUibi (radius before colour; a3 is its bool, int in C) and
 * drawArrow__FRC4cVecT0Ui. */
void Circle_line2(const float *pos, float radius, unsigned int color, int a3, int a4);
void drawArrow(const cVec *from, const cVec *to, unsigned int color);

/* The line drawing attributes Gp_draw_line reads: flags and a TEST register value. */
typedef struct LineAttr {
    int flags;                          /* 0x00 LINE_ATTR_* */
    int pad04[11];
    long test;                          /* 0x30 TEST_1 value, used with LINE_ATTR_TEST */
    long pad38[3];
} LineAttr;                             /* 0x50 */

#define LINE_ATTR_TEST  0x20            /* the packet's TEST_1 is attr->test, not ZTST GEQUAL */

#define LINE_WORLD      0               /* Gp_draw_line's screen: the points are world positions */
#define LINE_SCREEN     1               /* Gp_draw_line's screen: points are screen coordinates */
#define LINE_LIST       8               /* a list kind for which Gp_draw_line takes pos as given */
#define LINE_LIST_POS   2               /* the line drawers' position in that list */
#define GS_WINDOW_MAX   4095.9f         /* last GS window coordinate the line drawers allow */
#define LINE_PT_OUT     0x80            /* a point the line drawers leave out, with the segments
                                         * that touch it */

/* Queue the line from pts[0] to pts[1]; returns the packet, or 0 when the queue is full.
 * screen: nonzero when the points are already screen coordinates; 0 projects them
 * through the matrix at D_005CAFF0. list and pos say where func_0031A600 queues the
 * packet in D_00754C80. For list kinds 4 and 8 pos is used as given; for any other
 * kind it comes from the line's depth. */
extern void *Gp_draw_line(float (*pts)[4], unsigned int color, int screen, int list, int pos, LineAttr *attr);

/* Draw a screen-space polyline of count + 1 points; with depthTest 0 it draws over
 * everything (ZTST ALWAYS). */
void Draw_Line_sc(float (*pts)[4], unsigned int count, unsigned int color, int depthTest);

/* Draw the line strip through the count world-space points at pts: each segment whose ends
 * both project with w at least 0.1 and inside the GS window. With depthTest 0 it draws over
 * everything (ZTST ALWAYS). SYS_NO_LINES stops it. depthTest is a bool in retail's name,
 * Draw_Line2__FPC4cVecUiUib, and a word here. */
void Draw_Line2(const cVec *pts, unsigned int count, unsigned int color, int depthTest);

/* Draw one flat quad from four screen-space vertices. */
extern void Draw_Poly_sc(void *v, int color);

/* Draw the segment p0..p1 with radius r in colour col (assembly; the
 * parameters as func_002DAA40 passes them). */
void drawCircleLine(const void *p0, const void *p1, float r, unsigned int col);

/* Build a textured quad and queue it (0015bcf0.c); returns the packet, or 0 (0x15BD50,
 * 0x15C3D8). */
void *Gp_draw_polyFT4(void *verts, unsigned int color, int screen, void *tex,
                      unsigned int tbp, int cbp, struct cScrTexCfg *cfg, int kind, int prio);
/* The same without a texture, one colour per vertex (0015cd20.c). */
void *Gp_draw_polyG4(void *verts, unsigned int *colors, int screen, int kind, int prio);
/* A flat triangle of three vertices (0x15B4D8). */
void *Gp_draw_poly3(void *verts, unsigned int color, int screen, int kind, int prio);

/* Queue one grey quad over the whole screen (001de7c8.c). */
void Gp_drawGreyScreenQuad(void *unused, int arg5, int arg6);

#endif /* GODHAND_DRAWPRIM_H */
