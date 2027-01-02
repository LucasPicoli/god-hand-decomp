/* include/godhand/mpvBits.h - the bit reader of CRI libmpv's header decoders (mpvhdec_*).
 *
 * The macros work on the caller's locals: p, the stream as char *; acc, the bits not read yet, at
 * the top; nxt, the word after acc; and bitpos, how many bits of acc are used up. The macros and
 * their names are our guess; retail has the code in line (0x36B1C4 to 0x36B25C is one read).
 */
#ifndef GODHAND_MPVBITS_H
#define GODHAND_MPVBITS_H

/* Load the next big-endian word of the stream into w. (unsigned char): p is a char *, and only the
 * first byte is read signed (lb at 0x36B150, lbu at 0x36B158). */
#define MPV_LOADW(w)                    \
    w = *p++;                           \
    w <<= 8;                            \
    w |= (unsigned char)*p++; /* (unsigned char): lbu */ \
    w <<= 8;                            \
    w |= (unsigned char)*p++; /* as above */ \
    w <<= 8;                            \
    w |= (unsigned char)*p++  /* as above */

/* Start the bit reader: acc holds nxt less the n bits already used. The function and its name
 * are our guess. */
static inline void mpvAlignP(unsigned int *d, unsigned int w, int n)
{
    if (n != 0)
        *d = w << n;
    else
        *d = w;
}

/* v = the next n bits (n > 0). */
#define MPV_GETBITS(v, n)                       \
    if (bitpos >= 32 - (n)) {                   \
        bitpos -= 32 - (n);                     \
        if (bitpos != 0) {                      \
            acc |= nxt >> ((n) - bitpos);       \
            v = acc >> (32 - (n));              \
            acc = nxt << bitpos;                \
        } else {                                \
            v = acc >> (32 - (n));              \
            acc = nxt;                          \
        }                                       \
        MPV_LOADW(nxt);                         \
    } else {                                    \
        v = acc >> (32 - (n));                  \
        acc <<= (n);                            \
        bitpos += (n);                          \
    }

/* v = the next bit. */
#define MPV_GETBIT(v)                           \
    v = acc >> 31;                              \
    if (bitpos == 31) {                         \
        acc = nxt;                              \
        bitpos = 0;                             \
        MPV_LOADW(nxt);                         \
    } else {                                    \
        bitpos++;                               \
        acc <<= 1;                              \
    }

/* Skip n bits (0 < n < 32). */
#define MPV_SKIPBITS(n)                         \
    bitpos += (n);                              \
    if (bitpos >= 32) {                         \
        bitpos -= 32;                           \
        acc = nxt << bitpos;                    \
        MPV_LOADW(nxt);                         \
    } else {                                    \
        acc <<= (n);                            \
    }

#endif
