/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

typedef struct MpegFrameDesc {
    unsigned int addr;      /* 0x00 */
    int width;              /* 0x04 */
    int height;             /* 0x08 */
    int mb_width;           /* 0x0C */
    int mb_height;          /* 0x10 */
    char pad14[0x54];
} MpegFrameDesc; /* 0x68 */

typedef struct MpegDecState {
    char pad000[0x10C];
    unsigned int buf[3];    /* 0x10C, 0x110, 0x114 */
    MpegPool pool;          /* 0x118 */
    char pad128[0x0C];
    int horizontal_size;    /* 0x134 */
    int vertical_size;      /* 0x138 */
    int mb_width;           /* 0x13C */
    int mb_height;          /* 0x140 */
    char pad144[0x08];
    int progressive_sequence; /* 0x14C */
    int chroma_format;      /* 0x150 */
    int matrix_coefficients; /* 0x154 */
    char pad158[0x2C];
    int picture_structure;  /* 0x184 */
    int pad188;
    int frame_pred_frame_dct; /* 0x18C */
    char pad190[0x08];
    int progressive_frame;  /* 0x198 */
    char pad19C[0x5C];
    MpegFrameDesc frame[3]; /* 0x1F8, 0x260, 0x2C8 */
    MpegFrameDesc top[3];   /* 0x330, 0x398, 0x400 */
    MpegFrameDesc bot[3];   /* 0x468, 0x4D0, 0x538 */
    char pad5A0[0x2B8];
    int is_mpeg2;           /* 0x858 */
    char pad85C[0x20];
    int uncached_mode;      /* 0x87C */
} MpegDecState;

/* Sets a frame's or field's size and its size in macroblocks. */
static __inline__ void initFrame(MpegFrameDesc *f, int w, int h)
{
    f->width = w;
    f->height = h;
    f->mb_width = w >> 4;
    f->mb_height = h >> 4;
}

/* Sets the sequence up in mp's decoder: MPEG-1 streams get MPEG-2's fixed
 * defaults (progressive, 4:2:0, frame pictures, frame DCT, matrix 5), then the
 * macroblock size is worked out (interlaced MPEG-2 rounds the height to 32
 * lines). Returns if the size is unchanged; otherwise takes three frame buffers
 * from the decoder's pool and sets each frame's and field's address and size.
 * Uncached mode 0 addresses the buffers through the uncached segment
 * (& 0x0FFFFFFF | 0x20000000), mode 1 as they are, and any other mode leaves
 * the addresses. */
__attribute__((section(".text._initSeq")))
void _initSeq(sceMpeg *mp)
{
    MpegDecState *dec = mp->sys;
    int w;
    int h;
    int mb_h;
    unsigned int size;

    if (!dec->is_mpeg2) {
        dec->progressive_sequence = 1;
        dec->chroma_format = 1;
        dec->progressive_frame = 1;
        dec->picture_structure = 3;
        dec->frame_pred_frame_dct = 1;
        dec->matrix_coefficients = 5;
    }

    dec->mb_width = (dec->horizontal_size + 15) >> 4;
    if (dec->is_mpeg2 && !dec->progressive_sequence) {
        mb_h = ((dec->vertical_size + 31) >> 5) << 1;
    } else {
        mb_h = (dec->vertical_size + 15) >> 4;
    }
    dec->mb_height = mb_h;
    h = mb_h << 4;
    w = dec->mb_width << 4;

    if (w == mp->width && h == mp->height) {
        return;
    }

    /* unsigned: retail shifts the product right logically (srl). */
    size = (unsigned int)((w * 0x180) * h) >> 8;
    mp->width = w;
    mp->height = h;
    func_0039ADD0(&dec->pool);
    dec->buf[0] = _sceMpegAlalcAlloc(dec, &dec->pool, size, 0x40);
    dec->buf[1] = _sceMpegAlalcAlloc(dec, &dec->pool, size, 0x40);
    dec->buf[2] = _sceMpegAlalcAlloc(dec, &dec->pool, size, 0x40);

    if (dec->uncached_mode == 0) {
        unsigned int a0 = (dec->buf[0] & 0x0FFFFFFF) | 0x20000000;
        unsigned int a1 = (dec->buf[1] & 0x0FFFFFFF) | 0x20000000;
        unsigned int a2 = (dec->buf[2] & 0x0FFFFFFF) | 0x20000000;
        int half = ((mp->width * mp->height) / 512) * 0x180;

        dec->frame[0].addr = a0;
        dec->frame[1].addr = a1;
        dec->frame[2].addr = a2;
        dec->top[0].addr = a0;
        dec->top[1].addr = a1;
        dec->top[2].addr = a2;
        dec->bot[0].addr = a0 + half;
        dec->bot[1].addr = a1 + half;
        dec->bot[2].addr = a2 + half;
    } else if (dec->uncached_mode == 1) {
        unsigned int a0 = dec->buf[0];
        unsigned int a1 = dec->buf[1];
        unsigned int a2 = dec->buf[2];
        int half = ((mp->width * mp->height) / 512) * 0x180;

        dec->frame[0].addr = a0;
        dec->frame[1].addr = a1;
        dec->frame[2].addr = a2;
        dec->top[0].addr = a0;
        dec->top[1].addr = a1;
        dec->top[2].addr = a2;
        dec->bot[0].addr = a0 + half;
        dec->bot[1].addr = a1 + half;
        dec->bot[2].addr = a2 + half;
    }

    initFrame(&dec->frame[0], w, h);
    initFrame(&dec->frame[1], w, h);
    initFrame(&dec->frame[2], w, h);
    initFrame(&dec->top[0], w, h / 2);
    initFrame(&dec->top[1], w, h / 2);
    initFrame(&dec->top[2], w, h / 2);
    initFrame(&dec->bot[0], w, h / 2);
    initFrame(&dec->bot[1], w, h / 2);
    initFrame(&dec->bot[2], w, h / 2);
}
