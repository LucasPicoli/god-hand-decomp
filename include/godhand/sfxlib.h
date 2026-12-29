/* include/godhand/sfxlib.h - the SFX library stream context (0x35E8.. cygnus code).
 *
 * Field names are ours; offsets are exact. Only the words this code
 * bodies touch are named.
 */
#ifndef GODHAND_SFXLIB_H
#define GODHAND_SFXLIB_H

#include "godhand/criSj.h"

/* Stream context. */
typedef struct {
    char pad0[0x24];
    int unk24;
    char pad28[0x8];
    int unk30;                  /* 0x30 handle */
    int unk34;                  /* 0x34 mode */
    void *unk38;
    char pad3C[0x34];
    void (*unk70)(void *);      /* 0x70 callback */
} SfxCtx;

typedef struct {
    char pad0[0x44];
    int unk44;
    int unk48;
    int unk4C;
} SfxCtxArg;

/* Stream type id at 0x4 (0x11..0x1001). */
typedef struct { char pad0[0x4]; int unk4; } SfxTypeView;
typedef struct { char pad0[0x90]; int unk90; int unk94; } SfxModeView;

/* The stream context as the buffer and callback code reads it (type is SfxTypeView.unk4). */
typedef struct SfxStm {
    int unk0;
    int type;                   /* 0x04 */
    int outPitch;               /* 0x08 output pitch, stored by func_0035FC60 (0x35FC68) */
    char unk0C[0x50 - 0x0C];
    int f50;                    /* 0x50 */
} SfxStm;

/* Source frame info. */
typedef struct SfxInf {
    int kind;                   /* 0x00 */
    char unk04[0x44 - 0x04];
    int width;                  /* 0x44 */
    int height;                 /* 0x48 */
} SfxInf;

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
extern int sfxcnv_IsCnvUpHalf(SfxTypeView *a);
/* Fill record idx of tbl for the buffer buf from inf's frame size and stm's output pitch. */
extern void sfxcnv_MakeDstBufInf(SfxStm *stm, SfxInf *inf, void *buf, SfxTbl *tbl, int idx);
/* 0 when sfx is already set for mode and nothing has to be rebuilt, else 1. */
extern int sfxcnv_IsNeedUpdateTbl(SfxCtx *sfx, unsigned int mode);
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
