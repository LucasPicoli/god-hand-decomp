/* include/godhand/cFilterTag.h - the screen filter's object (classCFILTER_TAG, D_00586C00) and
 * what its passes share. The passes take it as the draw context that PushEntryAtField10000_299868
 * queues into. */
#ifndef GODHAND_CFILTERTAG_H
#define GODHAND_CFILTERTAG_H

/* A gradient func_002A2ED0 turns into a 256-entry palette: it copies 0x64 bytes, then fills the
 * palette's colour from one list of stops and its alpha from a second, each sorted by position.
 * The field names are our guess. */
typedef struct FilterGradient {
    unsigned short numColor;            /* 0x00 */
    unsigned short numAlpha;            /* 0x02 */
    unsigned int color[8];              /* 0x04 */
    unsigned short colorPos[8];         /* 0x24 stop positions */
    unsigned int alpha[8];              /* 0x34 the alpha byte is the top one */
    unsigned short alphaPos[8];         /* 0x54 stop positions */
} FilterGradient;

typedef struct CFILTER_TAG {
    char unk00000[0x10018];
    unsigned int bufIndex;              /* 0x10018 cleared and toggled by the passes (0x29DAC4) */
    char unk1001C[0x140DC - 0x1001C];
    FilterGradient gradient[4];         /* 0x140DC one per gradient pass; func_0029DA70 takes the
                                         * last, at 0x14208 (0x29DAD4) */
} CFILTER_TAG;

/* The filter's work buffer, in 64-word blocks; FRAME takes it in 2048-word pages. */
#define FILTER_WORK_BP    0xE00

/* The width and height, in pixels, of the overlay texture (0029f7d8.c) and of the other buffers the
 * passes draw and read: the frame func_00299DE0 draws to and the source of func_0029E2C0. */
extern int D_003C1188;
extern int D_003C1194;
extern int D_005A0780[];                /* the palette the gradient passes build */

/* Open a GIF tag of A+D or register entries in the draw context, and close it. */
void cFILTER_gif_tag_start(char *ctx, int eop, long regs);
void cFILTER_gif_tag_end(char *ctx);
void func_00299A28(char *ctx, int tbp, int *pal);
/* The same with one colour channel of the palette, chosen by mode (001d1aa8.c). */
void func_00299BA0(char *ctx, int tbp, int *pal, int mode);
/* The gradient passes func_0029DA70 and func_0029E2C0 draw. */
void func_0029DA70(char *ctx);
void func_0029E2C0(char *ctx);
/* With fill set, every eighth palette entry is color. */
void func_002A2ED0(FilterGradient *grad, int *pal, int fill, unsigned int color);

#endif /* GODHAND_CFILTERTAG_H */
