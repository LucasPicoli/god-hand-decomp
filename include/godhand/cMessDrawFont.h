/* include/godhand/cMessDrawFont.h - the message window text drawer.
 *
 * cMessDrawFont draws one message, one character at a time. It holds a
 * read cursor into the message body and one into the ruby (furigana) text,
 * a count of how many characters are drawn so far, and the layout settings
 * (position, scale, line spacing). Method names are the game's own; field
 * names are ours, taken from the setters and from cMessDrawFont_draw.
 * Offsets are exact: every body that uses this header builds
 * byte-identical to retail. A field we can't name yet stays as unkNNN.
 */
#ifndef GODHAND_CMESSDRAWFONT_H
#define GODHAND_CMESSDRAWFONT_H

#define MESSDRAWFONT_COUNT_NONE  0x0FFFFFFF  /* "draw it all" limit */

typedef struct cMessDrawFont {
    int flags;                      /* 0x00 bit 0 = ruby text is drawn, bit 2 = fixed pitch */
    void *body;                     /* 0x04 message text, as handed in */
    void *ruby;                     /* 0x08 ruby text, as handed in */
    void *bodyStart;                /* 0x0C first character of the message */
    void *bodyEnd;                  /* 0x10 end of the message, 0 = none */
    void *rubyStart;                /* 0x14 first ruby character */
    int drawCount;                  /* 0x18 characters drawn so far */
    int drawLimit;                  /* 0x1C stop after this many */
    float posX;                     /* 0x20 */
    float posY;                     /* 0x24 */
    unsigned int alignFlags;        /* 0x28 bit 0 = centre X, bit 1 = centre Y */
    float unk2C[2];                 /* 0x2C */
    float unk34[2];                 /* 0x34 */
    float charW;                    /* 0x3C */
    float charH;                    /* 0x40 */
    float zoomX;                    /* 0x44 */
    float zoomY;                    /* 0x48 */
    int unk4C[2];                   /* 0x4C */
    short unk54;                    /* 0x54 lh at 0x2B00B4, sh at 0x2AF70C */
    char pad56[2];
    int unk58;                      /* 0x58 */
    int unk5C;                      /* 0x5C */
    float unk60;                    /* 0x60 */
    unsigned short *cursor;         /* 0x64 read cursor in the body */
    unsigned short *rubyCursor;     /* 0x68 read cursor in the ruby */
    int charNum;                    /* 0x6C characters consumed */
    float sizeW;                    /* 0x70 laid out width */
    float sizeH;                    /* 0x74 laid out height */
    float unk78;                    /* 0x78 */
    float unk7C;                    /* 0x7C */
    float unk80;                    /* 0x80 */
    float unk84;                    /* 0x84 */
    float unk88;                    /* 0x88 */
    float unk8C;                    /* 0x8C */
} cMessDrawFont;                    /* at least 0x90 */

/* Draw settings of the code being laid out, set up by func_002B0480 and
 * changed by the message commands. */
typedef struct cMessDrawFrame {
    float scale;                    /* 0x0 */
    int colour;                     /* 0x4 packed RGBA */
    int unk8;                       /* 0x8 */
} cMessDrawFrame;

/* Lay a page out: the widest line's width and the lines' height (00172490.c). */
void cMessDrawFont_measurePage(cMessDrawFont *self, unsigned short *text, float *maxW,
                               float *sumH);
/* The tallest glyph on the line, stored through out; returns the line's end (00167fa8.c). */
unsigned short *cMessDrawFont_measureLineHeight(cMessDrawFont *self, unsigned short *text,
                                                cMessDrawFrame *frame, float *out);
/* One line's width and height; returns its end (001599b0.c). */
unsigned short *cMessDrawFont_measureText(cMessDrawFont *self, unsigned short *text,
                                          cMessDrawFrame *frame, float *width, float *height);
void cMessDrawFont_execCommand(cMessDrawFont *self, void *cmd);             /* 001a9588.c */
/* One code's advance width (002b0908.c). */
float cMessDrawFont_measureCode(cMessDrawFont *self, unsigned short *text, float *arg);
int cMessDrawFont_isListedCode(void *unused, unsigned short *code);         /* 00134458.c */
/* The packed colours, by the two words at unk4C. */
extern int D_003C23B0[][5];
/* Set the draw settings to their start values (002afc08.c). */
void func_002B0480(cMessDrawFont *self, cMessDrawFrame *frame);
/* Apply a size or colour code to the draw settings; 0 for any other code (00184fe0.c). */
int func_002B04C0(cMessDrawFont *self, unsigned short *text, cMessDrawFrame *frame);
/* Draw the ruby text that starts at cur (00113768.c). */
unsigned short *func_002AFC48(cMessDrawFont *self, float x, float y, unsigned short *msg,
                              unsigned short *cur, unsigned short *ruby, cMessDrawFrame *frame,
                              int left);
/* func_002AFC48 at the pen, for the code at the cursor (002afc08.c). */
unsigned short *func_002AFC08(cMessDrawFont *self, cMessDrawFrame *frame);
int func_002B12A0(unsigned short *p);                                       /* 002b12a0.c */

/* Draws the current page; outW and outH may be 0 (002af728.c). */
void cMessDrawFont_draw(cMessDrawFont *self, float *outW, float *outH);

/* Draw message id at x, y up to its n-th character (002afed0.c). */
void func_002AFED0(cMessDrawFont *self, unsigned short id, float x, float y, cMessDrawFrame *frame,
                   int n);
/* func_002AFED0 at unk88, unk8C, for the characters left to drawLimit (00149488.c). */
void PosObj_forwardSpan(cMessDrawFont *self, cMessDrawFrame *frame);
/* Draw the number the code at the cursor names, digit by digit (002b0208.c). */
void func_002B0208(cMessDrawFont *self, cMessDrawFrame *frame);

/* Draws the message command's quad when the halfword after it equals unk54 (002b00a0.c). */
void func_002B00A0(cMessDrawFont *self, cMessDrawFrame *frame);

#endif
