/* include/godhand/cFont.h - cFont, the font texture and text sprite pool.
 *
 * The one instance is D_003C2380.font. The record is large (a texture table and
 * two sprite buffers); the part we know starts at 0x2A050, the "state"
 * block: a bump allocator (cur, end) for sprite memory plus the draw
 * settings of the text being laid out (colour, layer, scale).
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CFONT_H
#define GODHAND_CFONT_H

#include "godhand/cFontTex.h"

#define CFONT_STATE_OFFSET  0x2A050     /* start of cFontState inside cFont */
#define CFONT_SLOT_NUM      5           /* texture slots, at least: func_002A4970 fills slot 4 */

/* cFontState.unk20: where a glyph lies from its position, read by func_002A53A8
 * (0x2A55F4..0x2A5678). The names are ours. */
#define CFONT_ALIGN_LEFT        0x01
#define CFONT_ALIGN_CENTER_X    0x02
#define CFONT_ALIGN_RIGHT       0x04
#define CFONT_ALIGN_TOP         0x08
#define CFONT_ALIGN_CENTER_Y    0x10
#define CFONT_ALIGN_BOTTOM      0x20

typedef struct cFontState {
    int kind;                           /* 0x00 (0x2A050) */
    char *cur;                          /* 0x04 next free byte of sprite memory */
    char *end;                          /* 0x08 end of sprite memory */
    int mode;                           /* 0x0C */
    int phase;                          /* 0x10 */
    int phaseArg;                       /* 0x14 */
    float unk18;                        /* 0x18 cMessDrawFont_draw: scale * charW * zoomX */
    float unk1C;                        /* 0x1C cMessDrawFont_draw: scale * charH * zoomY */
    int unk20;                          /* 0x20 CFONT_ALIGN_*; cMessDrawFont_draw stores 9 */
    int colour;                         /* 0x24 packed RGBA, 0x80808080 is neutral */
    short layer;                        /* 0x28 */
    char unk2A[2];
    float scaleX;                       /* 0x2C */
    float scaleY;                       /* 0x30 */
    float unk34;                        /* 0x34 */
    float unk38;                        /* 0x38 */
    int pending;                        /* 0x3C (0x2A08C) cleared by func_002A4970 */
} cFontState;

typedef struct cFont {
    cFontTexSlot slot[CFONT_SLOT_NUM];  /* 0x00000 loaded textures (cFont_setTextureAddr) */
    char unk050[CFONT_STATE_OFFSET - 0x50];
    cFontState state;                   /* 0x2A050 */
} cFont;

typedef char cFont_state_check[(sizeof(cFont) == CFONT_STATE_OFFSET + 0x40) ? 1 : -1];

/* The pointer to the instance, kept in a struct. The struct is our guess; what shows it is that
 * cMessDrawFont_draw loads the pointer again after each store through it (0x2AF854, 0x2AF87C,
 * 0x2AF89C), which SN does when the pointer is a member. */
typedef struct cFontHolder {
    cFont *font;
} cFontHolder;
extern cFontHolder D_003C2380;

/* Set the text draw state: colour, layer, three scales, then func_002A58A0(self, a3) and
 * func_002A58D8(self, t0) (0013e908.c). */
void cFont_setDrawState(cFont *self, unsigned int colour, int layer, int a3, unsigned int t0,
                        float scaleX, float f13, float f14);
void func_002A4FA0(cFont *self);                            /* 002919c0.c */
void func_002A52E8(cFont *self, unsigned int colour);       /* 00148bd8.c */
void func_002A58A0(cFont *self, int value);                 /* 002a58a0.c */
void func_002A58D8(cFont *self, unsigned int v);            /* 001e66c0.c */
void BuildGifPacket_2A5930(cFont *self);                    /* 00284a90.c */

/* Take amt bytes of the sprite memory of the font at o; 0 when they don't fit (001fd6b8.c). */
unsigned int func_002A4F30(char *o, unsigned int amt);

/* Queue the upload of slot slotIdx's texture (002a4fd8.c). */
void func_002A4FD8(cFont *self, int slotIdx);
/* Queue the sprite of glyph id at (x, y, z) and return its width (002a53a8.c). */
unsigned short func_002A53A8(cFont *self, unsigned short id, float x, float y, float z);

/* Put a font texture and its info record in a slot (0012cae0.c). */
void cFont_setTextureAddr(cFont *self, int idx, cFontTexRes *res, cFontTexInfo *info);
/* Load the font textures of the current language (002a4970.c). */
void func_002A4970(cFont *font);

/* Load the message textures of the current language (00124fd8.c). */
void cFont_setMessageTextures(cFont *self);

#endif
