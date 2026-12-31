/* include/godhand/newlibStdlib.h - newlib string conversions, multibyte decoding and ctype table (sn code at 0x3A7C28..).
 *
 * Names are newlib's.
 */
#ifndef GODHAND_NEWLIBSTDLIB_H
#define GODHAND_NEWLIBSTDLIB_H

#include "godhand/newlibStddef.h"

struct _reent;

extern unsigned char D_0045F039[];      /* _ctype_ + 1: bit 1 upper, 2 lower, 4 digit, 8 space */
extern int D_003FAE28;                  /* __mb_cur_max */

/* newlib's tolower through that table; the name is ours. */
static __inline__ int ctype_tolower(int c)
{
    return (D_0045F039[c] & 1) ? c + 0x20 : c;
}

int func_003A5678(const char *a, const char *b);                                        /* strcmp */
/* memcpy: the printf units call it by its library name, which gets the builtin. */
void *memcpy(void *dst, const void *src, size_t n);
size_t strlen(const char *s);
void *func_003A4FC8(const void *s, int c, size_t n);                                    /* memchr */
/* newlib include/locale.h; the C locale's is at 0x45FB80 (0x30 bytes). */
struct lconv {
    char *decimal_point;                /* 0x00 */
    char *thousands_sep;
    char *grouping;
    char *int_curr_symbol;
    char *currency_symbol;
    char *mon_decimal_point;
    char *mon_thousands_sep;
    char *mon_grouping;
    char *positive_sign;
    char *negative_sign;                /* 0x24 */
    char int_frac_digits;               /* 0x28 CHAR_MAX, as the seven after it */
    char frac_digits;
    char p_cs_precedes;
    char p_sep_by_space;
    char n_cs_precedes;
    char n_sep_by_space;
    char p_sign_posn;
    char n_sign_posn;
};
struct lconv *Obj0000_Get_D_0045FB80_3AD118(struct _reent *data);                /* _localeconv_r */
struct lconv *func_003AD130(void);                                                 /* localeconv */
double func_003A7C28(const char *s);                                                    /* atof */
int _mbtowc_r(struct _reent *r, wchar_t *pwc, const char *s, size_t n, int *state);
double _strtod_r(struct _reent *ptr, const char *s, char **endptr);
double strtod(const char *s, char **endptr);
unsigned long _strtoul_r(struct _reent *rptr, const char *nptr, char **endptr, int base);
unsigned long func_003A9228(const char *nptr, char **endptr, int base);                 /* strtoul */
long _strtol_r(struct _reent *rptr, const char *nptr, char **endptr, int base);
long func_003AD0C0(const char *nptr, char **endptr, int base);                          /* strtol */
char *func_003A9498(char *s, const char *delim, char **lasts);                        /* strtok_r */
void func_003A7B48(void) __attribute__((noreturn));                                       /* abort: _exit(1) */

#endif /* GODHAND_NEWLIBSTDLIB_H */
