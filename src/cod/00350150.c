/* cygnus-2.96 matched TU. */

extern struct S24 { int w[9]; } D_00766BA8;
extern int D_00766BD0[];
extern int D_00766BD8[];

/* Copy *src with words 4 and 8 cleared, then the two buffers of b and the
 * first src->w[7] of the 16 in c, each rounded up to 64 bytes; the rest of
 * the 16 are 0. */
__attribute__((section(".text.SFD_SetMpvParaTbl")))
void SFD_SetMpvParaTbl(struct S24 *src, int *b, void **c) {
    int i, n;
    D_00766BA8 = *src;
    D_00766BA8.w[4] = 0;
    D_00766BA8.w[8] = 0;
    for (i = 0; i < 2; i++) D_00766BD0[i] = (b[i] + 0x3F) & -0x40;
    n = src->w[7];
    for (i = 0; i < 0x10; i++) {
        /* (int): the address is rounded up as a number */
        if (i < n) D_00766BD8[i] = ((int)c[i] + 0x3F) & -0x40;
        else D_00766BD8[i] = 0;
    }
}
