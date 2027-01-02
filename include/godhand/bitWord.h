/* include/godhand/bitWord.h - test, set and clear one bit of a flag word by its number.
 *
 * The names are ours. A bit number outside the word reads as 0 and writes nothing: retail keeps
 * that test where the number varies (sltiu 0x20 at 0x1EC108's loop, 0x1EC0F4).
 */
#ifndef GODHAND_BITWORD_H
#define GODHAND_BITWORD_H

/* Bit b of *w. The word is read unsigned (lwu at 0x1EC108, 0x1F32B0) and the result is a byte
 * (andi 0xFF at 0x1EC114, 0x1EC168). */
static __inline__ unsigned char TestBit(const int *w, int b)
{
    if ((unsigned int)b >= 0x20) { /* (unsigned int): one test rejects b < 0 too */
        return 0;
    }
    return ((long)(unsigned int)*w >> b) & 1; /* (long)(unsigned int): read unsigned, as lwu does */
}

/* Bit b of a word passed by value. 64-bit: retail tests such bits with dsrl (0x140660,
 * 0x1410E8). */
static __inline__ unsigned char TestBitOf(unsigned long w, int b)
{
    if ((unsigned int)b >= 0x20) { /* (unsigned int): as in TestBit */
        return 0;
    }
    return (w >> b) & 1;
}

/* Bit b of flags, b in range. Retail loads the byte that holds the bit (lbu 0x15 and dsrl 7 at
 * 0x272144 and 0x272354), as the byte result gives; the helper is our guess. */
static __inline__ unsigned char TestFlagBit(unsigned int flags, int b)
{
    return (flags >> b) & 1;
}

/* The bits of w that are in mask. The helper is our guess: retail loads a mask before the loop that
 * tests it (0x2D7C84), as for an argument. */
static __inline__ unsigned int MaskBits(unsigned int w, unsigned int mask)
{
    return w & mask;
}

/* Bit b of a signed word, as a 64-bit result: retail shifts with dsra and compares the result with
 * 1 (0x1C0770, 0x1C0A78, 0x1C2184 to 0x1C21A0). The helper is our guess. */
static __inline__ long TestBitLong(long w, int b)
{
    return (w >> b) & 1;
}

static __inline__ void SetBit(int *w, int b)
{
    if ((unsigned int)b < 0x20) { /* (unsigned int): as in TestBit */
        *w |= (int)(1L << b); /* (int): the bit of a 32-bit word */
    }
}

static __inline__ void ClrBit(int *w, int b)
{
    if ((unsigned int)b < 0x20) { /* (unsigned int): as in TestBit */
        *w &= ~(int)(1L << b); /* (int): the bit of a 32-bit word */
    }
}

/* Bit i of a bit array, bit 0 being the top bit of the first word (srlv of 0x80000000). */
static __inline__ int TestBitArray(const unsigned int *bits, unsigned int i)
{
    return (bits[i >> 5] & (0x80000000U >> (i & 0x1F))) != 0;
}

/* Set or clear bit i of such an array. */
static __inline__ void SetBitArray(unsigned int *bits, unsigned int i)
{
    bits[i >> 5] |= 0x80000000U >> (i & 0x1F);
}

static __inline__ void ClrBitArray(unsigned int *bits, unsigned int i)
{
    bits[i >> 5] &= ~(0x80000000U >> (i & 0x1F));
}

#endif /* GODHAND_BITWORD_H */
