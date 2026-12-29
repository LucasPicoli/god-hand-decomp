/* ee-2.9-991111 matched TU. */
#include "godhand/sceMpeg.h"

/* Sets a frame's or field's size and its size in macroblocks. */
static __inline__ void initFrame(MpegPic *f, int w, int h)
{
    f->width = w;
    f->height = h;
    f->mbWidth = w >> 4;
    f->mbHeight = h >> 4;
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
    MpegDec *dec = mp->sys;
    int w;
    int h;
    int mb_h;
    unsigned int size;

    if (!dec->is_mpeg2) {
        dec->progressive_sequence = 1;
        dec->chroma_format = 1;
        dec->progressive_frame = 1;
        dec->picture_structure = MPEG_FRAME_PICTURE;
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

        dec->frame[0].data = a0;
        dec->frame[1].data = a1;
        dec->frame[2].data = a2;
        dec->top[0].data = a0;
        dec->top[1].data = a1;
        dec->top[2].data = a2;
        dec->bot[0].data = a0 + half;
        dec->bot[1].data = a1 + half;
        dec->bot[2].data = a2 + half;
    } else if (dec->uncached_mode == 1) {
        unsigned int a0 = dec->buf[0];
        unsigned int a1 = dec->buf[1];
        unsigned int a2 = dec->buf[2];
        int half = ((mp->width * mp->height) / 512) * 0x180;

        dec->frame[0].data = a0;
        dec->frame[1].data = a1;
        dec->frame[2].data = a2;
        dec->top[0].data = a0;
        dec->top[1].data = a1;
        dec->top[2].data = a2;
        dec->bot[0].data = a0 + half;
        dec->bot[1].data = a1 + half;
        dec->bot[2].data = a2 + half;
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
