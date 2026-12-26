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

int func_003A5678(const char *a, const char *b);                                        /* strcmp */
double func_003A7C28(const char *s);                                                    /* atof */
int _mbtowc_r(struct _reent *r, wchar_t *pwc, const char *s, size_t n, int *state);
double _strtod_r(struct _reent *ptr, const char *s, char **endptr);
double strtod(const char *s, char **endptr);
unsigned long _strtoul_r(struct _reent *rptr, const char *nptr, char **endptr, int base);
unsigned long func_003A9228(const char *nptr, char **endptr, int base);                 /* strtoul */
long _strtol_r(struct _reent *rptr, const char *nptr, char **endptr, int base);
long func_003AD0C0(const char *nptr, char **endptr, int base);                          /* strtol */
void func_003A7B48(void) __attribute__((noreturn));                                       /* abort: _exit(1) */

#endif /* GODHAND_NEWLIBSTDLIB_H */
