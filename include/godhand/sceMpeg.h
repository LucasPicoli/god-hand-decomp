/* include/godhand/sceMpeg.h - pieces of SCE libmpeg (0x399xxx..0x3A0xxx) shared between its units. */
#ifndef GODHAND_SCEMPEG_H
#define GODHAND_SCEMPEG_H

/* SCE libmpeg's sceMpeg: the picture size the decoder was last set up for,
 * and its private decoder state at 0x40. The 64-bit pts/dts/flags words of
 * the SDK's struct sit at 0x10-0x3F. */
typedef struct sceMpeg {
    int width;                  /* 0x00 */
    int height;                 /* 0x04 */
    int frameCount;             /* 0x08 */
    char unk0C[0x40 - 0x0C];
    void *sys;                  /* 0x40 decoder state */
} sceMpeg;

/* The decoder's frame-buffer pool: func_0039ADE0 hands out aligned pieces
 * of [base, base + size) from cur, and func_0039ADD0 sets cur back to start. */
typedef struct MpegPool {
    unsigned int base;          /* 0x00 */
    unsigned int size;          /* 0x04 */
    unsigned int cur;           /* 0x08 */
    unsigned int start;         /* 0x0C */
} MpegPool;

/* What is left of a picture for the channel 4 (to-IPU) handler to send. */
typedef struct MpegDmaRest {
    unsigned int qwc;           /* 0x00 quadwords still to send */
    unsigned int madr;          /* 0x04 next address */
} MpegDmaRest;

/* What the channel 3 (from-IPU) handler _ch3dmaCSC steps through while a
 * picture is colour-converted in 1023-macroblock commands. */
typedef struct MpegCscWork {
    volatile int n;             /* 0x00 commands done, counted by the handler */
    int err;                    /* 0x04 set by the handler when a transfer is left over */
    unsigned int rem;           /* 0x08 macroblocks */
    unsigned int madr;          /* 0x0C next output address */
    int total;                  /* 0x10 commands needed */
} MpegCscWork;

/* The decoder fields the colour-conversion units read. */
typedef struct MpegCscDec {
    char unk000[0xEC];
    unsigned int outBuf;        /* 0x0EC colour-converted image */
    char unk0F0[0x828 - 0xF0];
    int cmdIdle;                /* 0x828 0 after a BDEC, VDEC or FDEC command */
    int cmd;                    /* 0x82C last IPU command */
    char unk830[0x868 - 0x830];
    void *cbList;               /* 0x868 */
} MpegCscDec;

/* Callback data passed to _sceMpegDispatchMpegCallback. */
typedef struct MpegCbData {
    int type;                   /* 0x00 */
    char unk04[0x20 - 0x04];
} MpegCbData;

/* _sceMpegError: report msg through the decoder's callback, or print it when m has none. */
void _sceMpegError(void *m, const char *msg);
/* _sceMpegError1: format fmt with a into a 0x100-byte buffer and report it through _sceMpegError. */
void _sceMpegError1(void *m, const char *fmt, int a);
/* _sceMpegDispatchMpegCallback: cb points at the callback data's type word. */
int _sceMpegDispatchMpegCallback(void *m, int *cb);
/* _initSeq: set up the sequence defaults in the decoder at mp->sys. */
void _initSeq(sceMpeg *mp);
/* Set pool->cur back to pool->start; returns it. */
int func_0039ADD0(MpegPool *pool);
/* Take size bytes aligned to align from pool, or report an error through m and return 0. */
int func_0039ADE0(void *m, MpegPool *pool, unsigned int size, unsigned int align);
/* Channel 4 handler: send the next 0xFFFF-quadword piece of rest. */
int func_0039C140(int chan, MpegDmaRest *rest);
int _ch3dmaCSC(int chan, MpegCscWork *w);
/* Colour-convert mbCount macroblocks into buf in 1023-macroblock commands. */
void func_0039B960(MpegCscDec *dec, unsigned int buf, int mbCount);

#endif /* GODHAND_SCEMPEG_H */
