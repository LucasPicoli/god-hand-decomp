/* include/godhand/pl2enc.h - the Dolby Pro Logic II encoder library's start-up (CRI, code at
 * 0x340480..0x340538). Names are ours. */
#ifndef GODHAND_PL2ENC_H
#define GODHAND_PL2ENC_H

/* The library's version text, "\nPL2ENC Ver.1.02 Build:Nov  4 2005 20:08:00\n" (45 bytes with its
 * NUL), read and thrown away by func_003404B0. volatile for that read only. */
extern const volatile char D_003EC420[45];
/* Counts the library's users: PL2ENC_Init adds one, PL2ENC_Finish takes one off. */
extern int D_003EC450;

/* PL2ENC_Init hands its argument on in a0 (0x340498); nothing reads it. */
extern void func_003404B0(int unused);

#endif /* GODHAND_PL2ENC_H */
