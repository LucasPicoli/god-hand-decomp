/* include/godhand/texBank.h - the texture bank effects look textures up in. */
#ifndef GODHAND_TEXBANK_H
#define GODHAND_TEXBANK_H

extern char D_004664A0[];               /* the bank */

/* Print the bank's debug counts (0012e990.c). */
void func_00150AA8(char *self);

/* One texture's TEX0 value, one copy for each half of the double buffers. */
typedef struct TexBuf {
    long buf[2];
} TexBuf;
/* The bank's TEX0 table, at D_004664A0 + 0x3DC88: what func_00151368 reads (001347e8.c). */
extern TexBuf D_004A4128[];

/* The index of texture name in the bank, loaded if need be (00151398.c). */
int func_00151398(char *bank, unsigned int name, int type);
/* Texture id's TEX0 value for this frame (001347e8.c). */
long func_00151368(char *bank, int id);
/* *w and *h = the texture size in the TEX0 value at tex0 (00126770.c). */
void func_002D5080(long *tex0, int *w, int *h);

#endif
