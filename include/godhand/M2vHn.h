/* include/godhand/M2vHn.h - the Sofdec MPEG-2 video decoder handle (M2V).
 *
 * An M2V handle holds the decoder state for one stream. Two parts matter
 * here: the info record at 0x58 (0x80 bytes) that the caller reads back,
 * and the parsed sequence state at 0x160 that the info record is filled
 * from. M2V_FillInfo copies the sequence fields into the info record and
 * looks one byte up in a table indexed by three flags.
 *
 * Field names are ours: the info record's fields are named by offset; the
 * header state's fields after the ISO/IEC 13818-2 syntax elements their
 * parsers read. Offsets are exact.
 */
#ifndef GODHAND_M2VHN_H
#define GODHAND_M2VHN_H

#define M2V_INFO_OFS   0x58
#define M2V_SEQ_OFS    0x160

/* The info record the caller reads back. */
typedef struct M2vInfo {
    int f00, f04, f08, f0C;             /* 0x00 */
    int f10, f14, f18, f1C;             /* 0x10 */
    int f20, f24, f28, f2C;             /* 0x20 */
    int f30, f34, f38, f3C;             /* 0x30 */
    int f40;                            /* 0x40 cleared */
    int f44;                            /* 0x44 set to 1 */
    int f48, f4C;                       /* 0x48 */
    unsigned short h50, h52;            /* 0x50 */
    unsigned char b54;                  /* 0x54 table lookup result */
    unsigned char b55, b56, b57;        /* 0x55 */
    unsigned char b58, b59, b5A, b5B;   /* 0x58 */
    unsigned char b5C, b5D, b5E, b5F;   /* 0x5C */
    unsigned char b60, b61, b62, b63;   /* 0x60 */
    unsigned char b64;                  /* 0x64 */
    char pad65[3];
    int f68;                            /* 0x68 */
    char pad6C[0x14];
} M2vInfo;                              /* 0x80 */

/* The parsed header state at handle + 0x160 (0x4D0 bytes, cleared by
 * M2VHDEC_InitHn). The header parsers (parseShc, parseEsc, func_00372028,
 * parsePsc, parseSec) store each syntax element of ISO/IEC 13818-2 in its own word;
 * the calc helpers derive the rest. M2V_FillInfo reads some of these words
 * as bytes. */
typedef struct M2vSeq {
    /* sequence_header (parseShc) */
    unsigned int startCode;             /* 0x00 */
    unsigned int horizontalSizeValue;   /* 0x04 */
    unsigned int verticalSizeValue;     /* 0x08 */
    unsigned int aspectRatio;           /* 0x0C */
    unsigned int frameRateCode;         /* 0x10 */
    unsigned int bitRateValue;          /* 0x14 */
    unsigned int markerBit;             /* 0x18 every marker_bit of every header */
    unsigned int vbvBufferSizeValue;    /* 0x1C */
    unsigned int constrainedParameters; /* 0x20 */
    unsigned int loadIntraQ;            /* 0x24 */
    unsigned int loadNonIntraQ;         /* 0x28 */
    unsigned int seqEndCode;            /* 0x2C sequence_end_code (parseSec) */
    char pad30[0x34 - 0x30];
    /* extension headers (parseEsc) */
    unsigned int extStartCode;          /* 0x34 */
    int numFrameCentreOffsets;          /* 0x38 calcNumberOfFrameCentreOffsets */
    char pad3C[4];
    unsigned int extId;                 /* 0x40 extension_start_code_identifier */
    unsigned int profileAndLevel;       /* 0x44 */
    unsigned int progressiveSequence;   /* 0x48 */
    unsigned int chromaFormat;          /* 0x4C */
    unsigned int horizontalSizeExt;     /* 0x50 */
    unsigned int verticalSizeExt;       /* 0x54 */
    unsigned int bitRateExt;            /* 0x58 */
    unsigned int vbvBufferSizeExt;      /* 0x5C */
    unsigned int lowDelay;              /* 0x60 */
    unsigned int frameRateExtN;         /* 0x64 */
    unsigned int frameRateExtD;         /* 0x68 */
    unsigned int videoFormat;           /* 0x6C */
    unsigned int colourDescription;     /* 0x70 */
    unsigned int colourPrimaries;       /* 0x74 */
    unsigned int transferCharacteristics; /* 0x78 */
    unsigned int matrixCoefficients;    /* 0x7C */
    unsigned int displayHorizontalSize; /* 0x80 */
    unsigned int displayVerticalSize;   /* 0x84 */
    unsigned int scalableMode;          /* 0x88 */
    unsigned int layerId;               /* 0x8C */
    unsigned int lowerLayerPredHorizontalSize; /* 0x90 */
    unsigned int lowerLayerPredVerticalSize;   /* 0x94 */
    unsigned int horizontalSubsamplingM; /* 0x98 */
    unsigned int horizontalSubsamplingN; /* 0x9C */
    unsigned int verticalSubsamplingM;  /* 0xA0 */
    unsigned int verticalSubsamplingN;  /* 0xA4 */
    unsigned int pictureMuxEnable;      /* 0xA8 */
    unsigned int muxToProgressiveSequence; /* 0xAC */
    unsigned int pictureMuxOrder;       /* 0xB0 */
    unsigned int pictureMuxFactor;      /* 0xB4 */
    /* group_of_pictures_header (func_00372028) */
    unsigned int gopStartCode;          /* 0xB8 */
    unsigned int dropFrame;             /* 0xBC */
    unsigned int hours;                 /* 0xC0 */
    unsigned int minutes;               /* 0xC4 */
    unsigned int seconds;               /* 0xC8 */
    unsigned int pictures;              /* 0xCC */
    unsigned int closedGop;             /* 0xD0 */
    unsigned int brokenLink;            /* 0xD4 */
    /* picture_header (parsePsc) */
    unsigned int picStartCode;          /* 0xD8 */
    unsigned int temporalReference;     /* 0xDC */
    unsigned int pictureCodingType;     /* 0xE0 */
    unsigned int vbvDelay;              /* 0xE4 */
    unsigned int fullPelForward;        /* 0xE8 */
    unsigned int forwardFCode;          /* 0xEC */
    unsigned int fullPelBackward;       /* 0xF0 */
    unsigned int backwardFCode;         /* 0xF4 */
    unsigned int extraBitPicture;       /* 0xF8 */
    unsigned int extraInformationPicture; /* 0xFC */
    char pad100[4];
    /* picture_coding_extension and later extensions (parseEsc) */
    unsigned int fCode[4];              /* 0x104 [0][0], [0][1], [1][0], [1][1] */
    unsigned int intraDcPrecision;      /* 0x114 */
    unsigned int pictureStructure;      /* 0x118 */
    unsigned int topFieldFirst;         /* 0x11C */
    unsigned int framePredFrameDct;     /* 0x120 */
    unsigned int concealmentMotionVectors; /* 0x124 */
    unsigned int qScaleType;            /* 0x128 */
    unsigned int intraVlcFormat;        /* 0x12C */
    unsigned int alternateScan;         /* 0x130 */
    unsigned int repeatFirstField;      /* 0x134 */
    unsigned int chroma420Type;         /* 0x138 */
    unsigned int progressiveFrame;      /* 0x13C */
    unsigned int compositeDisplayFlag;  /* 0x140 */
    unsigned int vAxis;                 /* 0x144 */
    unsigned int fieldSequence;         /* 0x148 */
    unsigned int subCarrier;            /* 0x14C */
    unsigned int burstAmplitude;        /* 0x150 */
    unsigned int subCarrierPhase;       /* 0x154 */
    unsigned int loadChromaIntraQ;      /* 0x158 */
    unsigned int loadChromaNonIntraQ;   /* 0x15C */
    unsigned int frameCentreHorizontalOffset[3]; /* 0x160 */
    unsigned int frameCentreVerticalOffset[3];   /* 0x16C */
    unsigned int referenceSelectCode;   /* 0x178 */
    unsigned int forwardTemporalReference;  /* 0x17C */
    unsigned int backwardTemporalReference; /* 0x180 */
    unsigned int lowerLayerTemporalReference; /* 0x184 */
    unsigned int lowerLayerHorizontalOffset;  /* 0x188 */
    unsigned int lowerLayerVerticalOffset;    /* 0x18C */
    unsigned int spatialTemporalWeightCodeTableIndex; /* 0x190 */
    unsigned int lowerLayerProgressiveFrame;  /* 0x194 */
    unsigned int lowerLayerDeinterlacedFieldSelect; /* 0x198 */
    unsigned int copyrightFlag;         /* 0x19C */
    unsigned int copyrightIdentifier;   /* 0x1A0 */
    unsigned int originalOrCopy;        /* 0x1A4 */
    unsigned int copyrightReserved;     /* 0x1A8 */
    unsigned int copyrightNumber1;      /* 0x1AC */
    unsigned int copyrightNumber2;      /* 0x1B0 */
    unsigned int copyrightNumber3;      /* 0x1B4 */
    char pad1B8[0x2C4 - 0x1B8];
    /* derived values */
    int horizontalSize;                 /* 0x2C4 calcHvSize: ext << 12 | value */
    int verticalSize;                   /* 0x2C8 calcHvSize */
    int mbWidth;                        /* 0x2CC calcHvSize */
    int mbHeight;                       /* 0x2D0 calcHvSize */
    int bitRate;                        /* 0x2D4 bitRateExt << 18 | bitRateValue */
    int vbvBufferSize;                  /* 0x2D8 vbvBufferSizeExt << 10 | vbvBufferSizeValue */
    char pad2DC[0x308 - 0x2DC];
    int expectedCode;                   /* 0x308 start code the next header should have, 0 for any */
    int expectedExtId;                  /* 0x30C extension id the next extension should have, 0 for any */
    int hasSeqScalable;                 /* 0x310 */
    int hasPicSpatialScalable;          /* 0x314 */
    int chromaBlocks;                   /* 0x318 D_0045A560[chromaFormat] */
    char pad31C[0x3C4 - 0x31C];
    int unk3C4;                         /* 0x3C4 calcPictureCodingExt: 0 for frame pictures, else unk3C8's parity */
    char pad3C8[0x420 - 0x3C8];
    int lastHeader;                     /* 0x420 1 sequence, 2 GOP, 3 picture */
    char pad424[0x42C - 0x424];
    int shcCount;                       /* 0x42C sequence headers */
    int secCount;                       /* 0x430 sequence_end_code headers (parseSec) */
    char pad434[0x438 - 0x434];
    int escCount;                       /* 0x438 extensions */
    int gopCount;                       /* 0x43C GOP headers */
    int pscCount;                       /* 0x440 picture headers */
    int picTypeCount[4];                /* 0x444 by pictureCodingType */
    char pad454[0x494 - 0x454];
    int errCount;                       /* 0x494 headers out of order or out of range */
    char pad498[0x4A4 - 0x498];
    int unk4A4;                         /* 0x4A4 cleared by each sequence and GOP header */
    int unk4A8;                         /* 0x4A8 */
    int unk4AC;                         /* 0x4AC */
    char pad4B0[0x4D0 - 0x4B0];
} M2vSeq;
typedef char M2vSeq_size_check[(sizeof(M2vSeq) == 0x4D0) ? 1 : -1];

typedef struct M2vHandle {
    char unk00[M2V_INFO_OFS];
    M2vInfo info;                       /* 0x58 */
    char unkD8[0x154 - 0xD8];
    int unk154;                         /* 0x154 cleared by a picture coding extension when seq.unk3C4 is 0 */
    char unk158[M2V_SEQ_OFS - 0x158];
    M2vSeq seq;                         /* 0x160 */
} M2vHandle;

/* The M2V library's work at D_0076A590. */
typedef struct M2vLibWork {
    char unk00[0x40];                   /* 0x00 condition table, copied to each handle at 0x18 */
    int count;                          /* 0x40 handles in work */
    char *work;                         /* 0x44 the handles, 0x640 bytes apart */
} M2vLibWork;

extern M2vLibWork D_0076A590;

/* The header parsers' helpers. calcHvSize and calcPictureCodingExt are
 * defined on int * (0033d198.c, 00323a00.c). */
/* Does nothing but count (0036dce8.c). */
extern void M2VHDEC_Init(void);
extern void calcHvSize(int *s);
extern void calcNumberOfFrameCentreOffsets(M2vSeq *s);
extern void calcPictureCodingExt(int *a0);
extern void func_0036E378(void *a0);
extern char *parseSec(char *ctx, char *start);

#endif
