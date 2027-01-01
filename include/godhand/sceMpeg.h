/* include/godhand/sceMpeg.h - pieces of SCE libmpeg (0x399xxx..0x3A0xxx) shared between its units. */
#ifndef GODHAND_SCEMPEG_H
#define GODHAND_SCEMPEG_H

struct MpegDec;

/* SCE libmpeg's sceMpeg: the size of the picture, its times and flags (a second set for the second
 * field of a picture held as two; sceMpegCreate stores them at 0x399EE0-0x399F04) and the private
 * decoder state. Flags: picture_coding_type from bit 0, picture_structure from bit 3,
 * repeat_first_field bit 5, top_field_first bit 6, progressive_frame bit 7 and progressive_sequence
 * bit 8. */
typedef struct sceMpeg {
    int width;                  /* 0x00 */
    int height;                 /* 0x04 */
    int frameCount;             /* 0x08 */
    long pts;                   /* 0x10 */
    long dts;                   /* 0x18 */
    long flags;                 /* 0x20 */
    long pts2nd;                /* 0x28 */
    long dts2nd;                /* 0x30 */
    long flags2nd;              /* 0x38 */
    struct MpegDec *sys;        /* 0x40 decoder state */
} sceMpeg;
typedef char sceMpeg_pts_check[(int)&((sceMpeg *)0)->pts == 0x10 ? 1 : -1];
typedef char sceMpeg_sys_check[(int)&((sceMpeg *)0)->sys == 0x40 ? 1 : -1];

/* The decoder's frame-buffer pool: _sceMpegAlalcAlloc hands out aligned pieces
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

/* A decoded frame or field: its macroblock data and size, and what _updateRefImage (0x39A2F8) keeps
 * of its headers. Members spelled with underscores are MPEG-2 syntax elements. */
typedef struct MpegPic {
    unsigned int data;          /* 0x00 */
    int width;                  /* 0x04 */
    int height;                 /* 0x08 */
    int mbWidth;                /* 0x0C */
    int mbHeight;               /* 0x10 */
    int unk14;
    long pts;                   /* 0x18 */
    long dts;                   /* 0x20 */
    int decoded;                /* 0x28 1 once _decPicture has decoded it */
    int picture_coding_type;    /* 0x2C */
    int picture_structure;      /* 0x30 */
    int progressive_sequence;   /* 0x34 */
    int progressive_frame;      /* 0x38 */
    int top_field_first;        /* 0x3C */
    int repeat_first_field;     /* 0x40 */
    int frame_centre_horizontal_offset[3]; /* 0x44 */
    int frame_centre_vertical_offset[3];   /* 0x50 */
    int display_horizontal_size; /* 0x5C */
    int display_vertical_size;  /* 0x60 */
} MpegPic;
typedef char MpegPic_pts_check[(int)&((MpegPic *)0)->pts == 0x18 ? 1 : -1];
typedef char MpegPic_size_check[sizeof(MpegPic) == 0x68 ? 1 : -1];

/* One motion-compensation set: up to four prediction steps, each a pair of callbacks with their
 * argument blocks, and the buffers the result is added into or copied to. */
typedef struct MpegMcSet {
    unsigned int refBuf;        /* 0x000 scratchpad address the reference blocks are sent to */
    void *residual;             /* 0x004 */
    unsigned int refA[4];       /* 0x008 each step's reference macroblock pair (0x39D04C) */
    unsigned int refB[4];       /* 0x018 the pair one macroblock column on (0x39D054) */
    void (*predA[4])(void *arg); /* 0x028 */
    void (*predB[4])(void *arg); /* 0x038 */
    char argA[4][0x1C];         /* 0x048 */
    char argB[4][0x1C];         /* 0x0B8 */
    void *dst;                  /* 0x128 */
    int num;                    /* 0x12C prediction steps in use */
    int intra;                  /* 0x130 no prediction: copy the residual */
    int unk134;
    int predict;                /* 0x138 run the prediction callbacks */
    int skipped;                /* 0x13C no residual: copy the prediction */
} MpegMcSet;
typedef char MpegMcSet_size_check[sizeof(MpegMcSet) == 0x140 ? 1 : -1];

/* A user callback: cb points at the callback data's type word. */
typedef int (*MpegCbFunc)(sceMpeg *mp, int *cb, void *data);
typedef struct MpegCb {
    MpegCbFunc func;            /* 0x0 */
    void *data;                 /* 0x4 */
    void *gp;                   /* 0x8 the $gp func was registered with */
} MpegCb;

/* The registers sceIpuStopDMA (0x3BAA68) saves. */
typedef struct {
    unsigned int d4madr;  /* 0x00 */
    unsigned int d4tadr;  /* 0x04 */
    unsigned int d4qwc;   /* 0x08 */
    unsigned int d4chcr;  /* 0x0C */
    unsigned int d3madr;  /* 0x10 */
    unsigned int d3qwc;   /* 0x14 */
    unsigned int d3chcr;  /* 0x18 */
    unsigned int ipubp;   /* 0x1C */
    unsigned int ipuctrl; /* 0x20 */
} sceIpuDMA;
typedef char sceIpuDMA_size_check[sizeof(sceIpuDMA) == 0x24 ? 1 : -1];

/* Stop the IPU and its DMA channels, saving their registers, and start them again. */
void sceIpuStopDMA(sceIpuDMA *d);
void sceIpuRestartDMA(sceIpuDMA *d);

/* The decoder state at sceMpeg's sys. sceMpegCreate keeps 0x19A0 bytes for it (0x399EAC). Members
 * spelled with underscores are MPEG-2 syntax elements, set by the header parsers from 0x3A0330 to
 * 0x3A1100. */
typedef struct MpegDec {
    int seqEnd;                 /* 0x000 1 once the stream has ended */
    int seqFrameNum;            /* 0x004 pictures since the start or the last flush */
    int state;                  /* 0x008 0 after a reset, 1 decoding, 2 a picture was shown */
    MpegCb cb[7];               /* 0x00C by callback type */
    int unk060;                 /* 0x060 0x800 bytes of the pool (0x399FA8) */
    int unk064;                 /* 0x064 */
    sceIpuDMA ipuDma;           /* 0x068 saved while the IPU is stopped (0x39AE58) */
    int interpolate;            /* 0x08C make up a missing pts */
    long ptsStep;               /* 0x090 added to lastPts, halved, per field period */
    int lastPts;                /* 0x098 */
    int oddCount;               /* 0x09C carries the half lost to an odd ptsStep */
    long fieldCount;            /* 0x0A0 field periods since lastPts */
    int limitI;                 /* 0x0A8 decode only this many of each picture type; -1: all */
    int limitP;                 /* 0x0AC */
    int limitB;                 /* 0x0B0 */
    int numI;                   /* 0x0B4 I pictures met: 0 or 1, as each restarts the counts */
    int numP;                   /* 0x0B8 P pictures since then */
    int numB;                   /* 0x0BC B pictures since then */
    int firstFrameNum;          /* 0x0C0 frameNum when the first picture was shown */
    int csc;                    /* 0x0C4 colour-convert the shown picture, else _cpr8 */
    /* the shown picture's */
    int shownCentreH[3];        /* 0x0C8 frame_centre_horizontal_offset */
    int shownCentreV[3];        /* 0x0D4 frame_centre_vertical_offset */
    int shownDisplayH;          /* 0x0E0 display_horizontal_size */
    int shownDisplayV;          /* 0x0E4 display_vertical_size */
    int first_picture_structure; /* 0x0E8 the sequence's first picture_structure */
    unsigned int outBuf;        /* 0x0EC converted image */
    int maxWidth;               /* 0x0F0 */
    int maxHeight;              /* 0x0F4 0: the limit is maxMbs */
    int maxMbs;                 /* 0x0F8 */
    int unk0FC;                 /* 0x0FC as broken_link in _updateRefImage; only ever set to 0 */
    long newPts;                /* 0x100 */
    int newPtsState;            /* 0x108 2: newPts is waiting */
    unsigned int buf[3];        /* 0x10C the three frame buffers */
    MpegPool pool;              /* 0x118 */
    int frameNum;               /* 0x128 pictures since the reset */
    int fault;                  /* 0x12C a bad code was met */
    int secondField;            /* 0x130 the next field completes a frame */
    int horizontal_size;        /* 0x134 */
    int vertical_size;          /* 0x138 */
    int mb_width;               /* 0x13C */
    int mb_height;              /* 0x140 */
    int bit_rate;               /* 0x144 */
    int vbv_buffer_size;        /* 0x148 */
    int progressive_sequence;   /* 0x14C */
    int chroma_format;          /* 0x150 */
    int matrix_coefficients;    /* 0x154 */
    int display_horizontal_size; /* 0x158 */
    int display_vertical_size;  /* 0x15C */
    int picture_coding_type;    /* 0x160 MPEG_I_TYPE.. */
    int full_pel_forward_vector; /* 0x164 */
    int forward_f_code;         /* 0x168 */
    int full_pel_backward_vector; /* 0x16C */
    int backward_f_code;        /* 0x170 */
    int f_code[2][2];           /* 0x174 */
    int picture_structure;      /* 0x184 MPEG_TOP_FIELD.. */
    int top_field_first;        /* 0x188 */
    int frame_pred_frame_dct;   /* 0x18C */
    int concealment_motion_vectors; /* 0x190 */
    int repeat_first_field;     /* 0x194 */
    int progressive_frame;      /* 0x198 */
    int frame_centre_horizontal_offset[3]; /* 0x19C */
    int frame_centre_vertical_offset[3];   /* 0x1A8 */
    int closed_gop;             /* 0x1B4 */
    int broken_link;            /* 0x1B8 */
    int display_index;          /* 0x1BC */
    int dcReset;                /* 0x1C0 the next BDEC command resets the DC predictors */
    int quantiser_scale_code;   /* 0x1C4 */
    /* the pictures in use, as frames and as top and bottom fields */
    MpegPic *fwdFrame;          /* 0x1C8 the older reference */
    MpegPic *bwdFrame;          /* 0x1CC the newer reference */
    MpegPic *curFrame;          /* 0x1D0 being decoded */
    MpegPic *auxFrame;          /* 0x1D4 holds a B picture */
    MpegPic *fwdTop;            /* 0x1D8 */
    MpegPic *bwdTop;            /* 0x1DC */
    MpegPic *curTop;            /* 0x1E0 */
    MpegPic *auxTop;            /* 0x1E4 */
    MpegPic *fwdBot;            /* 0x1E8 */
    MpegPic *bwdBot;            /* 0x1EC */
    MpegPic *curBot;            /* 0x1F0 */
    MpegPic *auxBot;            /* 0x1F4 */
    MpegPic frame[3];           /* 0x1F8 */
    MpegPic top[3];             /* 0x330 */
    MpegPic bot[3];             /* 0x468 */
    MpegMcSet mc[2];            /* 0x5A0 */
    int mcSet;                  /* 0x820 the set in use */
    int unk824;                 /* 0x824 set to 0 at the start of a picture */
    int cmdIdle;                /* 0x828 0 after a BDEC, VDEC or FDEC command */
    unsigned int cmd;           /* 0x82C last IPU command */
    void *pred;                 /* 0x830 prediction buffer */
    int shown;                  /* 0x834 a picture was copied out */
    long pts;                   /* 0x838 the picture's times, from the callback */
    long dts;                   /* 0x840 */
    int bits;                   /* 0x848 the next bits of the stream, from IPU_TOP */
    int bitCount;               /* 0x84C how many of them are valid */
    int load_intra_quantiser_matrix;     /* 0x850 */
    int load_non_intra_quantiser_matrix; /* 0x854 */
    int is_mpeg2;               /* 0x858 */
    int base_index;             /* 0x85C display_index of temporal_reference 0 */
    int max_index;              /* 0x860 */
    int wrap_flag;              /* 0x864 */
    sceMpeg *mp;                /* 0x868 */
    char unk86C[0x878 - 0x86C];
    int abort;                  /* 0x878 set by sceMpegGetPictureAbort */
    int uncached_mode;          /* 0x87C */
    char mcBuf[2][0x300];       /* 0x880 the residual buffers in uncached mode 1 */
    char predBuf[0x19A0 - 0xE80]; /* 0xE80 the prediction buffer in uncached mode 1 */
} MpegDec;
typedef char MpegDec_interpolate_check[(int)&((MpegDec *)0)->interpolate == 0x8C ? 1 : -1];
typedef char MpegDec_firstFrameNum_check[(int)&((MpegDec *)0)->firstFrameNum == 0xC0 ? 1 : -1];
typedef char MpegDec_newPts_check[(int)&((MpegDec *)0)->newPts == 0x100 ? 1 : -1];
typedef char MpegDec_structure_check[(int)&((MpegDec *)0)->picture_structure == 0x184 ? 1 : -1];
typedef char MpegDec_fwdFrame_check[(int)&((MpegDec *)0)->fwdFrame == 0x1C8 ? 1 : -1];
typedef char MpegDec_frame_check[(int)&((MpegDec *)0)->frame == 0x1F8 ? 1 : -1];
typedef char MpegDec_mc_check[(int)&((MpegDec *)0)->mc == 0x5A0 ? 1 : -1];
typedef char MpegDec_cmdIdle_check[(int)&((MpegDec *)0)->cmdIdle == 0x828 ? 1 : -1];
typedef char MpegDec_mp_check[(int)&((MpegDec *)0)->mp == 0x868 ? 1 : -1];
typedef char MpegDec_mcBuf_check[(int)&((MpegDec *)0)->mcBuf == 0x880 ? 1 : -1];
typedef char MpegDec_size_check[sizeof(MpegDec) == 0x19A0 ? 1 : -1];

/* picture_coding_type */
#define MPEG_I_TYPE             1
#define MPEG_P_TYPE             2
#define MPEG_B_TYPE             3
/* picture_structure */
#define MPEG_TOP_FIELD          1
#define MPEG_BOTTOM_FIELD       2
#define MPEG_FRAME_PICTURE      3
/* macroblock type bits */
#define MPEG_MB_BACKWARD        4
#define MPEG_MB_FORWARD         8

/* Callback data passed to _sceMpegDispatchMpegCallback. */
typedef struct MpegCbData {
    int type;                   /* 0x00 */
    long pts;                   /* 0x08 type 5: the callback fills in the picture's times */
    long dts;                   /* 0x10 */
    char unk18[0x20 - 0x18];
} MpegCbData;
typedef char MpegCbData_size_check[sizeof(MpegCbData) == 0x20 ? 1 : -1];

/* Set up mp over size bytes at work; 0 when they are too few or misaligned. */
int sceMpegCreate(sceMpeg *mp, unsigned char *work, int size);
/* Call func with data for callback type cbid; returns the function it replaces. */
MpegCbFunc sceMpegAddCallback(sceMpeg *mp, int cbid, MpegCbFunc func, void *data);
/* Set pool up over size bytes at base. */
void func_0039ADA8(MpegPool *pool, unsigned int base, unsigned int size);
/* Set pool->start to pool->cur; returns it. */
int func_0039ADC0(MpegPool *pool);
/* The callbacks sceMpegCreate installs as types 2 and 3: stop and restart the IPU's DMA. */
int func_0039AE50(sceMpeg *mp);
int func_0039AE78(sceMpeg *mp);
void _clearOnce(MpegDec *dec);
int sceMpegClearRefBuff(sceMpeg *mp);

extern char D_0045E418[];       /* sceMpegCreate: the first residual buffer is misaligned */
extern char D_0045E440[];       /* the second */
extern char D_0045E468[];       /* the work area is too small */

/* _sceMpegError: report msg through the decoder's callback, or print it when m has none. */
void _sceMpegError(void *m, const char *msg);
/* _sceMpegError1: format fmt with a into a 0x100-byte buffer and report it through _sceMpegError. */
void _sceMpegError1(void *m, const char *fmt, int a);
/* _sceMpegDispatchMpegCallback: cb points at the callback data's type word. */
int _sceMpegDispatchMpegCallback(sceMpeg *mp, int *cb);
/* _initSeq: set up the sequence defaults in the decoder at mp->sys. */
void _initSeq(sceMpeg *mp);
/* Set pool->cur back to pool->start; returns it. */
int func_0039ADD0(MpegPool *pool);
/* Take size bytes aligned to align from pool, or report an error through m and return 0. */
int _sceMpegAlalcAlloc(void *m, MpegPool *pool, unsigned int size, unsigned int align);
/* Channel 4 handler: send the next 0xFFFF-quadword piece of rest. */
int _ch4dma(int chan, MpegDmaRest *rest);
int _ch3dmaCSC(int chan, MpegCscWork *w);
/* Colour-convert mbCount macroblocks into buf in 1023-macroblock commands. */
void _doCSC2(MpegDec *dec, unsigned int buf, int mbCount);
/* Colour-convert pic into dec->outBuf. */
void _sceMpegCscStoreRefImage(MpegDec *dec, MpegPic *pic);
/* Copy pic to dec->outBuf macroblock column by column, without converting it. */
void _cpr8(MpegDec *dec, MpegPic *pic);
/* Show the frame picture pic: set its times and flags in dec->mp and, when it is decoded and fits
 * the output buffer, copy it out. n is not read. */
void _dispRefImage(MpegDec *dec, MpegPic *pic, int n);
/* The same for a picture held as two fields, with times and flags for each. */
void _dispRefImageField(MpegDec *dec, MpegPic *top, MpegPic *bot, int n);
/* Queue one prediction from ref in the set in use: rows lines of the macroblock (bx, by), moved by
 * (mvx, mvy). The source line adds refTop and row (0x39CFB8, 0x39CFC8), the destination row is
 * dstTop plus row (0x39D00C) and field doubles the line step (0x39D150). _getAllRefs passes avg 1
 * for a second prediction of the same rows. */
void _getRef0(MpegDec *dec, MpegPic *ref, int refTop, int dstTop, int row, int rows, int bx,
              int by, int mvx, int mvy, int field, int avg);
/* Work out the two dual-prime vectors into DMV. */
void _dualPrimeVector(MpegDec *dec, int DMV[][2], int *dmvector, int mvx, int mvy);
/* Queue the forward and backward predictions of one macroblock through _getRef0. */
void _getAllRefs(MpegDec *dec, int bx, int by, int mbType, int motionType, int PMV[2][2][2],
                 int mvfs[2][2], int *dmvector);
/* Set up the set in use for the macroblock at address mba: queue and fetch its predictions unless
 * it is intra, and point it at its place in the current picture. 0 on a bad motion_type. */
int _motionComp0(MpegDec *dec, int mba, int ninc, int mbType, int motionType, int PMV[2][2][2],
                 int mvfs[2][2], int *dmvector);
/* Send the queued reference blocks to the scratchpad over channel 9. */
void dmaRefImage(MpegDec *dec);
extern char D_0045E6A0[];       /* _motionComp0's invalid motion_type message */

/* Read, or only look at, the next n bits of the stream. */
unsigned int _sceMpegNextBit(void *dec, int n);
unsigned int _sceMpegPeepBit(void *dec, int n);
/* Skip n bits; skip 32 bits; skip to the next byte boundary. */
void func_003A0E20(MpegDec *dec, unsigned int n);
void func_003A0F80(MpegDec *dec);
void flushByteBoundary(void *dec);
/* Wait until the IPU is idle. */
void func_003A0DE8(void *dec);
/* Set the decoder's state, counts and buffers back and reset the IPU; returns 1. */
int sceMpegReset(sceMpeg *mp);

/* Parse headers up to the next picture; returns its picture_coding_type, 0 at the end of the
 * sequence or -1 when aborted. */
int _sceMpegNextHeader(MpegDec *dec);
void _sequenceHeader(MpegDec *dec);
void _groupOfPicturesHeader(MpegDec *dec);
void _pictureHeader(MpegDec *dec);
void _extensionAndUserData(MpegDec *dec);

/* Decode the next picture, or skip it once num has reached limit (-1: no limit). */
int _decodeOrSkip(sceMpeg *mp, int num, int limit);
int _decodeOrSkipFrame(sceMpeg *mp, int num, int limit);
int _decodeOrSkipField(sceMpeg *mp, int num, int limit);
/* Choose the pictures the next one is predicted from and decoded into, and keep its headers there;
 * second is 1 for a frame's second field. Returns 1 when its references are decoded. */
int _updateRefImage(MpegDec *dec, int second);
int _decPicture(MpegDec *dec);
/* Decode a picture's slices; returns 1 when all of them decoded. */
int _sceMpegPictureData0(MpegDec *dec);
/* Decode one slice of a picture of numMb macroblocks; 0 at the end of the picture. */
int _slice0(MpegDec *dec, int numMb);
/* Read a slice header: *mbAddr is its first macroblock, *inc 1; resets the motion vectors. */
int _sceMpegSliceA0(MpegDec *dec, int numMb, int *mbAddr, int *inc, int PMV[2][2][2]);
/* Read a macroblock_address_increment; a bad code sets dec->fault. */
int _sceMpegMbAddressIncrement(MpegDec *dec);
/* Set up a skipped macroblock: a frame prediction, or one from the field of the same parity. */
int _skipMB0(MpegDec *dec, int PMV[2][2][2], int *motionType, int *mvfs, int *mbType);
/* Run the predictions of motion-compensation set i and write the macroblock out. */
void _doMC(MpegDec *dec, int i);
/* Reset the decoder's IPU and DMA channel 4 state. */
void _clearEach(MpegDec *dec);
/* Dispatch callback type 1, which has no data. */
int _sceMpegDispatchMpegCbNodata(sceMpeg *mp);
/* Show the picture that is next in display order; seqFrameNum 0 shows none. */
void _sceMpegOutputFrame(MpegDec *dec, int frameNum, int seqFrameNum);
/* Show the last reference picture; returns 1 when there was one. */
int _sceMpegFlush(sceMpeg *mp);

extern char D_0045E5F8[];       /* "CSC handler error\n" */
/* "(a) invalid motion_type(%d)-0" (forward frame path), "(b) invalid motion_type(%d)-1" (forward
 * field path) and "(c) invalid motion_type(%d)-2" (backward) */
extern char D_0045E640[];
extern char D_0045E660[];
extern char D_0045E680[];

/* Decode the next picture into the image at addr, of up to numMb macroblocks: colour-converted to
 * RGB32, or left as the decoder's own macroblocks (RAW8). */
int sceMpegGetPicture(sceMpeg *mp, unsigned int addr, int numMb);
int sceMpegGetPictureRAW8(sceMpeg *mp, unsigned int addr, int numMb);
/* Ask the decoder behind o (an sceMpeg) to abort the picture. */
void sceMpegGetPictureAbort(void *o);

#endif /* GODHAND_SCEMPEG_H */
