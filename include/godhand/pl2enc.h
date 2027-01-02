/* include/godhand/pl2enc.h - the Dolby Pro Logic II encoder library's start-up (CRI, code at
 * 0x340480..0x340680). Names are ours. */
#ifndef GODHAND_PL2ENC_H
#define GODHAND_PL2ENC_H

/* The library's version text, "\nPL2ENC Ver.1.02 Build:Nov  4 2005 20:08:00\n" (45 bytes with its
 * NUL), read and thrown away by func_003404B0. volatile for that read only. */
extern const volatile char D_003EC420[45];
/* Counts the library's users: PL2ENC_Init adds one, PL2ENC_Finish takes one off. */
extern int D_003EC450;

/* PL2ENC_Init hands its argument on in a0 (0x340498); nothing reads it. */
extern void func_003404B0(int unused);

/* The encoder, at the start of the buffer pl2enc_Create is given. */
typedef struct Pl2Enc {
    char *buf;          /* 0x00 the caller's buffer */
    int size;           /* 0x04 its size */
    int *tab0;          /* 0x08 96 words each, cleared by pl2enc_Reset */
    int *tab1;          /* 0x0C */
    int rate;           /* 0x10 pl2enc_SetFrequency's argument */
    int unk14;          /* 0x14 0 after pl2enc_Reset */
    int unk18;          /* 0x18 rate / 750, 1 to 96; 0x40 after pl2enc_Reset */
    int pan[4];         /* 0x1C pl2enc_SetPos's four distances */
} Pl2Enc; /* 0x2C: the memset at 0x340608 */
typedef char Pl2Enc_size_check[sizeof(Pl2Enc) == 0x2C ? 1 : -1];

/* Makes an encoder in the size bytes at buf; 0 when buf is 0 or the buffer is too small. */
Pl2Enc *pl2enc_Create(char *buf, int size);

/* The messages of its three errors. */
extern char D_00456F18[];
extern char D_00456F40[];
extern char D_00456F68[];

#endif /* GODHAND_PL2ENC_H */
