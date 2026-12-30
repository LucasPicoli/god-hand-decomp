/* include/godhand/sfxlib.h - the SFX library stream context (0x35E8.. cygnus code).
 *
 * Field names are ours; offsets are exact. Only the words this code
 * bodies touch are named.
 */
#ifndef GODHAND_SFXLIB_H
#define GODHAND_SFXLIB_H

#include "godhand/criSj.h"

typedef enum { MWSFSFX_VAL_0 } MwsfsfxVal;

typedef struct MwsfsfxFrmInf {
    MwsfsfxVal fmtA;            /* 0x00 */
    MwsfsfxVal fmtB;            /* 0x04 */
    void *w08;
    void *w0C;
    void *w10;
    MwsfsfxVal flagA;           /* 0x14 */
    MwsfsfxVal flagB;           /* 0x18 */
} MwsfsfxFrmInf;

/* The source frame MWSFSFX_CnvFrmInfToSfx fills: format, planes, picture size and clipping. */
typedef struct SfxInf {
    unsigned int kind;          /* 0x00 1 to 3 */
    char *y_ptr;                /* 0x04 */
    int y_height;               /* 0x08 */
    int y_pitch;                /* 0x0C */
    char unk10[4];
    char *u_ptr;                /* 0x14 */
    int u_height;               /* 0x18 */
    int u_pitch;                /* 0x1C */
    char unk20[4];
    char *v_ptr;                /* 0x24 */
    int v_height;               /* 0x28 */
    int v_pitch;                /* 0x2C */
    char unk30[0x14];
    int width;                  /* 0x44 */
    int height;                 /* 0x48 */
    int unk4C;
    char unk50[0x10];
    MwsfsfxFrmInf frm;          /* 0x60 */
    char unk7C[0x88 - 0x7C];
    int unk88;                  /* 0x88 */
    int unk8C;                  /* 0x8C */
    int unk90;                  /* 0x90 MWSFD_IsColAdjFrame's answer */
    int unk94;                  /* 0x94 MWSFD_GetFxType's answer */
} SfxInf;                       /* 0x98 */
typedef char SfxInf_size_check[(sizeof(SfxInf) == 0x98) ? 1 : -1];

/* The planes sfxcnv_MakeCftSrcBuf takes from a source frame. */
typedef struct SfxPlaneInf {
    unsigned int type;          /* 0x00 */
    char *y_ptr;                /* 0x04 */
    int y_width;                /* 0x08 */
    int y_pitch;                /* 0x0C */
    int y_height;               /* 0x10 */
    char *u_ptr;                /* 0x14 */
    int u_width;                /* 0x18 */
    int u_pitch;                /* 0x1C */
    int u_height;               /* 0x20 */
    char *v_ptr;                /* 0x24 */
    int v_width;                /* 0x28 */
    int v_pitch;                /* 0x2C */
    int v_height;               /* 0x30 */
    char unk34[0x30];
} SfxPlaneInf;                  /* 0x64 */
typedef char SfxPlaneInf_size_check[(sizeof(SfxPlaneInf) == 0x64) ? 1 : -1];

/* The time and rate a frame callback gets. */
typedef struct FrmTim {
    int time;                   /* 0x00 */
    int rate;                   /* 0x04 */
    int pad8[6];
} FrmTim;

/* The SFX handle. */
typedef struct SfxHn {
    int unk0;
    int type;                   /* 0x04 the stream type, 0x11 to 0x1001 */
    int outPitch;               /* 0x08 output pitch, stored by func_0035FC60 (0x35FC68) */
    char unk0C[0x24 - 0x0C];
    int unk24;                  /* 0x24 */
    char unk28[0x8];
    int unk30;                  /* 0x30 handle */
    int unk34;                  /* 0x34 table mode */
    void *unk38;                /* 0x38 the table builders' work; also copied as FrmTim.time */
    char unk3C[0x50 - 0x3C];
    int rate;                   /* 0x50 */
    char unk54[0x68 - 0x54];
    void (*cbfn)(SfxPlaneInf *inf, void *frm, FrmTim *tim);     /* 0x68 */
    void (*cbfn2)(SfxPlaneInf *inf, void *frm, FrmTim *tim);    /* 0x6C */
    void (*unk70)(void *);      /* 0x70 colour adjust table callback */
} SfxHn;                        /* 0x74 */
typedef char SfxHn_size_check[(sizeof(SfxHn) == 0x74) ? 1 : -1];

/* One destination buffer record. */
typedef struct SfxEnt {
    void *buf;                  /* 0x00 */
    int width;                  /* 0x04 */
    int height;                 /* 0x08 */
    int pitch;                  /* 0x0C */
} SfxEnt;

typedef struct SfxTbl {
    int valid;                  /* 0x00 */
    SfxEnt ent[1];              /* 0x04 */
} SfxTbl;

extern void SFXLIB_Error(void *a, void *b, void *s);
extern int func_0035EBB0(void *a, void *b, int mode);
extern void SFXCNV_MakeCcirFromY(unsigned char *t);
/* 1 for the stream types 0x21 and 0x101, else 0 (with an error for an unknown type). */
extern int sfxcnv_IsCnvUpHalf(SfxHn *a);
/* Fill record idx of tbl for the buffer buf from inf's frame size and stm's output pitch. */
extern void sfxcnv_MakeDstBufInf(SfxHn *stm, SfxInf *inf, void *buf, SfxTbl *tbl, int idx);
/* 0 when sfx is already set for mode and nothing has to be rebuilt, else 1. */
extern int sfxcnv_IsNeedUpdateTbl(SfxHn *sfx, unsigned int mode);
/* Return the word at 0x4 of a0. */
extern int func_0036CC78(void *a0);

/* ZMV tag search state: the input chunk and the header and frame chunks found in it. */
typedef struct SfxZmvTagState {
    char unk00[0x08];
    SjTagRec input;             /* 0x08 */
    char unk14[0x04];
    SjTagRec header;            /* 0x18 */
    char unk24[0x04];
    SjTagRec frame;             /* 0x28 */
} SfxZmvTagState;

extern void SFXZ_SetTagInf(SfxZmvTagState *state, Sint8 *data, Sint32 len);
extern void sfxzmv_SetTagGrp(SfxZmvTagState *state);

#endif
