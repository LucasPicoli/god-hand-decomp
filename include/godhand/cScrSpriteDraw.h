/* include/godhand/cScrSpriteDraw.h - the screen sprite draw state.
 *
 * cScrSpriteDraw is a 0x34-byte record. Callers keep one on the stack, or
 * use the shared one at D_003C2FB0, reset it with cScrSpriteDraw_drawInit
 * (colour table 6, font 5, no clip) and hand it to the draw methods as
 * `this`. The methods read the record to move, scale and tint what they
 * draw, then queue one packet each.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read the record.
 * Offsets are exact; a field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CSCRSPRITEDRAW_H
#define GODHAND_CSCRSPRITEDRAW_H

typedef struct cScrSpriteDraw {
    char *sprites;                      /* 0x00 sprite records, 0x1C bytes each */
    char *texBase;                      /* 0x04 texture offset table; the textures follow it */
    float shiftX;                       /* 0x08 added to x before the screen scale */
    float shiftY;                       /* 0x0C added to y */
    float scaleX;                       /* 0x10 multiplies the width */
    float scaleY;                       /* 0x14 multiplies the height */
    float alphaScale;                   /* 0x18 multiplies bits 24..31 of the packed colour */
    float redScale;                     /* 0x1C bits 0..7 */
    float greenScale;                   /* 0x20 bits 8..15 */
    float blueScale;                    /* 0x24 bits 16..23 */
    int colorNo;                        /* 0x28 colour table index */
    int fontNo;                         /* 0x2C */
    unsigned short clip;                /* 0x30 0xFFFF = no clip */
    char unk32[2];
} cScrSpriteDraw;                       /* 0x34 */

/* The draw methods build their packets in this shape: a screen vertex is
 * (x, y, depth, 1.0), where the depth is the draw state's clip value. */
#define SCR_BASE_HEIGHT  448.0f         /* layout height the draw coordinates assume */
#define SCR_PKT_TAG      0x3001D        /* GS TEST_1 value written into the returned packet */
#define SCR_FAN_VTX_NUM  0x21           /* points of a level arc: the centre and 32 round it */

/* One sprite record: which texture, its texel window, and its size. */
typedef struct cScrSprite {
    unsigned char tex;                  /* 0x00 index into the texture offset table */
    char unk01[3];
    float u0;                           /* 0x04 */
    float v0;                           /* 0x08 */
    float u1;                           /* 0x0C */
    float v1;                           /* 0x10 */
    float w;                            /* 0x14 width, before the draw state's scale */
    float h;                            /* 0x18 */
} cScrSprite;                           /* 0x1C */

/* Bits of cScrTexCfg.mode (Gp_draw_flatSprite tests them). */
#define SCR_TEX_RECT  0x01              /* use the texel window u0..v1 */
#define SCR_TEX_CUT1  0x04              /* pull vertex 1 toward vertex 0 by cutX, cutY (0x15C208) */
#define SCR_TEX_CUT0  0x08              /* pull vertex 0 toward vertex 1 by cutX, cutY (0x15C2C0) */
#define SCR_TEX_CORNERS 0x10            /* one texel position per corner (0x15C1B8) */
#define SCR_TEX_CLAMP 0x80              /* use clamp as the GS CLAMP value (0x15C358, 0x15C860) */
#define SCR_TEX_TEST  0x20              /* use test as the packet's GS TEST value */

/* The texture draw config the packet builders take: a mode word, then the
 * texel window. The callers keep the whole 0x50 bytes on the stack. */
typedef struct cScrTexCfg {
    int mode;                           /* 0x00 SCR_TEX_* */
    float u0;                           /* 0x04 */
    float v0;                           /* 0x08 */
    float u1;                           /* 0x0C */
    float v1;                           /* 0x10 */
    float u2;                           /* 0x14 SCR_TEX_CORNERS: (u0,v0) (u1,v1) (u2,v2) (u3,v3) */
    float v2;                           /* 0x18 */
    float u3;                           /* 0x1C */
    float v3;                           /* 0x20 */
    float cutX;                         /* 0x24 SCR_TEX_CUT0/1: fraction of the top edge kept */
    float cutY;                         /* 0x28 */
    char unk2C[4];
    unsigned long test;                 /* 0x30 GS TEST register value */
    char unk38[8];
    unsigned long clamp;                /* 0x40 GS CLAMP register value (0x15C364, 0x15C86C) */
    char unk48[8];
} cScrTexCfg;

typedef char cScrTexCfg_size_check[sizeof(cScrTexCfg) == 0x50 ? 1 : -1];

typedef struct cScrVtx {
    float x;
    float y;
    float z;
    float w;
} cScrVtx;

static __inline__ void cScrVtx_set(cScrVtx *v, float x, float y, int z) {
    v->x = x;
    v->y = y;
    v->z = (float)z;
    v->w = 1.0f;
}

extern float D_003C1184;                /* screen width (512.0) */
extern int D_003C11B0;                  /* draw mode word passed to the packet builders */

/* Float to unsigned int (definition in 001c8f30.c). */
unsigned int fptoui(float f12);

/* One colour channel of the packed colour, scaled and clamped back to a byte
 * (fptoui does the clamp). */
#define SCR_CHAN(color, shift, scale) \
    fptoui((float)(unsigned int)(((color) >> (shift)) & 0xFF) * (scale))

typedef char cScrSpriteDraw_size_check[(sizeof(cScrSpriteDraw) == 0x34) ? 1 : -1];

/* The game's shared draw state, 0x5FEC20 in the ELF's data. Trans resets it (0x15FBBC), as does
 * func_0013D288 before its quads (0x13D2D0), and func_00160D50 after its own, which then sets
 * colorNo 7 and fontNo 1 (0x160E3C to 0x160E60). */
extern cScrSpriteDraw *D_003C2FB0;

/* Reset the draw state: no clip, colour table 6, font 5, every scale and shift 1.0. */
void cScrSpriteDraw_drawInit(cScrSpriteDraw *self);
/* drawPolyF__14cScrSpriteDrawffffUi: x, y, w, h, then color. */
void cScrSpriteDraw_drawPolyF(cScrSpriteDraw *self, float x, float y, float w, float h,
                              unsigned int color);
/* drawTex__14cScrSpriteDrawUiffffffffUi: tex, the eight floats, then color. */
void cScrSpriteDraw_drawTex(cScrSpriteDraw *self, unsigned int tex,
                            float x, float y, float w, float h,
                            float u0, float v0, float u1, float v1, unsigned int color);
/* cScrSpriteDraw_drawTex centred on (x, y), with drawTex's parameter order;
 * with color third, func_002C6D48's calls are 35 words off. */
void cScrSpriteDraw_drawTexCentered(cScrSpriteDraw *self, unsigned int tex,
                                    float x, float y, float w, float h,
                                    float u0, float v0, float u1, float v1, unsigned int color);
/* drawRectLine__14cScrSpriteDrawfffffUif10eSpriteRot: x, y, w, h, angle, color, scale, then
 * the anchor (retail's eSpriteRot; 0 centres the rectangle, 1 to 4 put its v[0], v[1],
 * v[3] or v[2] corner at (x, y)). The outline of a w x h rectangle rotated by angle. */
void cScrSpriteDraw_drawRectLine(cScrSpriteDraw *self, float x, float y, float w, float h,
                                 float angle, unsigned int color, float scale, int mode);
/* Texture tex on a w x h quad rotated by angle and anchored at (x, y) by mode (0 centres it,
 * 1 to 4 put v[0], v[1], v[2] or v[3] there, any other leaves them unset), scaled by scale and
 * tinted by color (002c5ea8.c). */
void func_002C5EA8(cScrSpriteDraw *self, void *tex, float x, float y, float w, float h,
                   float angle, float u0, float v0, float u1, float v1, unsigned int color,
                   unsigned int mode, float scale);
/* func_002C5EA8 with the colour table and the font as arguments, and color used as it is
 * (002c78f0.c). */
void func_002C78F0(void *tex, float x, float y, float w, float h, float angle, float u0, float v0,
                   float u1, float v1, unsigned int color, unsigned int mode, float scale,
                   int colorNo, int fontNo);
/* Draw `value` in `digits` digits, `gap` apart, from texture texNo of resource slot `slot`;
 * fill keeps the leading zeros (002c70a8). */
void func_002C70A8(cScrSpriteDraw *self, unsigned int digits, int value, float x, float y,
                   float w, float h, unsigned int color, int fill, unsigned int anchor,
                   short texNo, unsigned short slot, float gap);

/* cScrSheet and its two functions are project names: the ELF names no such class.
 * One cell of a sprite sheet: its texture (-1 = the sheet's default) and its UV rectangle. */
typedef struct cScrSheetCell {
    int tex;                            /* 0x00 index into the system data file's offset table */
    float u0;                           /* 0x04 */
    float v0;                           /* 0x08 */
    float u1;                           /* 0x0C */
    float v1;                           /* 0x10 */
} cScrSheetCell;                        /* 0x14 */

typedef struct cScrSheet {
    int tex;                            /* 0x00 default texture */
    cScrSheetCell *cell;                /* 0x04 */
} cScrSheet;

/* Draw cell idx of a sheet over (x0, y0)-(x1, y1). */
void cScrSheet_drawCellBox(cScrSheet *sheet, int idx, unsigned int color, float x0, float y0, float x1, float y1);
/* The same with a size instead of the far corner. */
void cScrSheet_drawCell(cScrSheet *sheet, int idx, unsigned int color, float x, float y, float w, float h);

extern cScrSheetCell D_003C2478[]; /* its ten cells */
extern cScrSheet D_005E75A0; /* the panel frame's sheet */

#endif
