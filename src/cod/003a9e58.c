/* sn-2.95.3-136 matched TU. */
/* 0x003A9E58, 4164 bytes, newlib _vfprintf_r with floating point, writing straight into the string
 * buffer or through the buffered writer. */
/* Transcribed from libc/stdio/vfprintf.c in newlib 1.8.2.  The control flow is upstream's,
 * gotos and labels included.  Retail settles the #ifdefs: FLOATING_POINT (BUF 348),
 * !_NO_LONGLONG, MB_CUR_MAX read from __mb_cur_max, _REENT for _mbtowc_r.  Upstream's notice
 * follows.
 * Differences from upstream:
 * - _DEFUN and `register` written as ANSI C;
 * - PRINT writes into _p/_w for __SSTR and calls func_003A9C80 otherwise, and FLUSH is one
 *   last call to it (no uio or iov, __sfvwrite, cantwrite or __sbprintf);
 * - %p reads the pointer as an int, without upstream's u_long and _POINTER_INT casts;
 * - an added stop when a __SSTR buffer is full (0x3A9FA0);
 * - no `error` label and no __sferror test: it returns ret;
 * - the '\'' flag (add_separators), on decimal integers and e/f/g results;
 * - blanks, zeroes, the digit strings, "(null)" and the bad-base message are retail data;
 * - localeconv and memchr by their retail names, func_003AD130 and func_003A4FC8;
 * - e/f/g go through fftoa: no cvt, exponent, softsign or Inf/NaN tests;
 * - L sets LONGDBL, but a double is always read;
 * - %g picks e or f with sn_log10 before converting;
 * - precision 0 becomes 1 only under `#`;
 * - decimal_point is never read, and expstr is unused. */

/*-
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * This code is derived from software contributed to Berkeley by
 * Chris Torek.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *	This product includes software developed by the University of
 *	California, Berkeley and its contributors.
 * 4. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

#include "godhand/newlibMath.h"
#include "godhand/newlibStdio.h"
#include "godhand/newlibStdlib.h"
#include "godhand/globals.h"
#include "godhand/stdarg.h"

#define WRITER func_003A9C80

/* retail's strings: D_0045F7A0 holds 16 blanks, 16 zeroes and "0123456789abcdef" */
#define blanks       D_0045F7A0
#define zeroes       (D_0045F7A0 + 16)
#define xdigs_lower  (D_0045F7A0 + 32)
#define null_str     D_0045F7D8
#define xdigs_upper  D_0045F7E0
#define bad_base_str D_0045F7F8

#define MAXEXP 308
#define MAXFRACT 39
#define	BUF		(MAXEXP+MAXFRACT+1)
#define	DEFPREC		6

#define	to_digit(c)	((c) - '0')
/* upstream's cast: one unsigned compare covers both ends */
#define is_digit(c)	((unsigned)to_digit(c) <= 9)
#define	to_char(n)	((n) + '0')

#define	ALT		0x001		/* alternate form */
#define	HEXPREFIX	0x002		/* add 0x or 0X prefix */
#define	LADJUST		0x004		/* left adjustment */
#define	LONGDBL		0x008		/* long double */
#define	LONGINT		0x010		/* long integer */
#define	QUADINT		0x020		/* quad integer */
#define	SHORTINT	0x040		/* short integer */
#define	ZEROPAD		0x080		/* zero (as opposed to blank) pad */
#define	GROUPING	0x200		/* ours: the ' flag */

/* ours: long long is 128-bit under this compiler ("unsupported wide integer operation"); retail's
 * quad type is 64-bit, so it is long here. */
#define	quad_t	  long
#define	u_quad_t  unsigned long

/* Format fmt0 with the arguments at ap into fp; returns the number of characters. */
__attribute__((section(".text._vfprintf_r")))
int _vfprintf_r(struct _reent *data, FILE *fp, const char *fmt0, va_list ap)
{
	char *fmt;	/* format string */
	int ch;		/* character from fmt */
	int n, m;	/* handy integers (short term usage) */
	char *cp;	/* handy char pointer (short term usage) */
	int flags;	/* flags as above */
	int ret;		/* return value accumulator */
	int width;		/* width from format (%8d), or 0 */
	int prec;		/* precision from format (%.3d), or -1 */
	char sign;		/* sign prefix (' ', '+', '-', or \0) */
	wchar_t wc;
	/* decimal_point is never read below; retail keeps the localeconv call */
	char *decimal_point = func_003AD130()->decimal_point;
	double _fpvalue;
	int strip;
	/* upstream's exponent buffer, unused here; it keeps buf at sp+0x10 (without it 127 words
	 * differ, of 1041) */
	char expstr[7];
	u_quad_t _uquad;	/* integer arguments %[diouxX] */
	enum { OCT, DEC, HEX } base;/* base for [diouxX] conversion */
	int dprec;		/* a copy of prec if [diouxX], 0 otherwise */
	int realsz;		/* field size expanded by dprec */
	int size;		/* size of converted field or string */
	char *xdigs;		/* digits for [xX] conversion */
	char buf[BUF];		/* space for %c, %[diouxX], %[eEfgG] */
	char ox[2];		/* space for 0x hex-prefix */
	int state = 0;          /* mbtowc calls from library must not change state */

#define	PADSIZE	16		/* pad chunk size */

/* The test is written `fp->_w > (len)`: with `(len) < fp->_w` 15 words differ (of 1041), in the
 * load order of the last PRINT's size and _w. */
#define	PRINT(ptr, len) { \
	if (fp->_flags & __SSTR) { \
		if (fp->_w > (len)) { \
			memcpy(fp->_p, (ptr), (len)); \
			fp->_p += (len); \
			fp->_w -= (len); \
		} else { \
			memcpy(fp->_p, (ptr), fp->_w); \
			fp->_p += fp->_w; \
			fp->_w = 0; \
		} \
	} else { \
		if (fp->_flags == 0 && fp->_file == 0) \
			fp->_file = 1; \
		WRITER(fp->_file, (ptr), (len), 0); \
	} \
}
#define	PAD(howmany, with) { \
	if ((n = (howmany)) > 0) { \
		while (n > PADSIZE) { \
			PRINT(with, PADSIZE); \
			n -= PADSIZE; \
		} \
		PRINT(with, n); \
	} \
}
#define	SARG() \
	(flags&QUADINT ? va_arg(ap, quad_t) : \
	    flags&LONGINT ? va_arg(ap, long) : \
	    /* upstream's casts: widen as the length modifier says */ \
	    flags&SHORTINT ? (long)(short)va_arg(ap, int) : \
	    /* upstream's cast */ \
	    (long)va_arg(ap, int))
#define	UARG() \
	(flags&QUADINT ? va_arg(ap, u_quad_t) : \
	    flags&LONGINT ? va_arg(ap, unsigned long) : \
	    /* upstream's casts: widen as the length modifier says */ \
	    flags&SHORTINT ? (unsigned long)(unsigned short)va_arg(ap, int) : \
	    /* upstream's cast */ \
	    (unsigned long)va_arg(ap, unsigned int))

	/* upstream's cast: fmt is not const */
	fmt = (char *)fmt0;
	ret = 0;

	/*
	 * Scan the format for conversions (`%' character).
	 */
	for (;;) {
		cp = fmt;
		while ((n = _mbtowc_r(_REENT, &wc, fmt, D_003FAE28, &state)) > 0) {
			fmt += n;
			if (wc == '%') {
				fmt--;
				break;
			}
		}
		if ((m = fmt - cp) != 0) {
			PRINT(cp, m);
			ret += m;
		}
		if (n <= 0)
			goto done;
		if (fp->_w <= 0 && (fp->_flags & __SSTR))
			break;
		fmt++;		/* skip over '%' */

		flags = 0;
		dprec = 0;
		width = 0;
		prec = -1;
		sign = '\0';

rflag:		ch = *fmt++;
reswitch:	switch (ch) {
		case ' ':
			if (!sign)
				sign = ' ';
			goto rflag;
		case '#':
			flags |= ALT;
			goto rflag;
		case '\'':
			flags |= GROUPING;
			goto rflag;
		case '*':
			if ((width = va_arg(ap, int)) >= 0)
				goto rflag;
			width = -width;
			/* FALLTHROUGH */
		case '-':
			flags |= LADJUST;
			goto rflag;
		case '+':
			sign = '+';
			goto rflag;
		case '.':
			if ((ch = *fmt++) == '*') {
				n = va_arg(ap, int);
				prec = n < 0 ? -1 : n;
				goto rflag;
			}
			n = 0;
			while (is_digit(ch)) {
				n = 10 * n + to_digit(ch);
				ch = *fmt++;
			}
			prec = n < 0 ? -1 : n;
			goto reswitch;
		case '0':
			flags |= ZEROPAD;
			goto rflag;
		case '1': case '2': case '3': case '4':
		case '5': case '6': case '7': case '8': case '9':
			n = 0;
			do {
				n = 10 * n + to_digit(ch);
				ch = *fmt++;
			} while (is_digit(ch));
			width = n;
			goto reswitch;
		case 'L':
			flags |= LONGDBL;
			goto rflag;
		case 'h':
			flags |= SHORTINT;
			goto rflag;
		case 'l':
			if (*fmt == 'l') {
				fmt++;
				flags |= QUADINT;
			} else {
				flags |= LONGINT;
			}
			goto rflag;
		case 'q':
			flags |= QUADINT;
			goto rflag;
		case 'c':
			*(cp = buf) = va_arg(ap, int);
			size = 1;
			sign = '\0';
			break;
		case 'D':
			flags |= LONGINT;
			/*FALLTHROUGH*/
		case 'd':
		case 'i':
			_uquad = SARG();
			if ((quad_t)_uquad < 0)
			{
				_uquad = -_uquad;
				sign = '-';
			}
			base = DEC;
			goto number;
		case 'e':
		case 'E':
		case 'f':
		case 'g':
		case 'G':
			if (prec == -1)
				prec = DEFPREC;
			_fpvalue = va_arg(ap, double);
			strip = 0;	/* ours: fftoa's fourth argument, set for %g without # */
			if (ch == 'g' || ch == 'G') {
				double lg;

				if (_fpvalue != 0)
					lg = sn_log10(_fpvalue < 0 ? -_fpvalue : _fpvalue);
				else
					lg = 1.0;
				if (lg < -4.0 || lg >= prec)
					ch = (ch == 'g') ? 'e' : 'E';
				else
					ch = 'f';
				strip = 1;
			}
			if (flags & ALT) {
				strip = 0;
				if (prec == 0)
					prec = 1;
			}
			cp = fftoa(_fpvalue, prec, ch, strip, &sign);
			size = strlen(cp);
			if (flags & GROUPING)
				cp = add_separators(cp, cp, cp + size, &size);
			break;
		case 'n':
			if (flags & QUADINT)
				*va_arg(ap, quad_t *) = ret;
			else if (flags & LONGINT)
				*va_arg(ap, long *) = ret;
			else if (flags & SHORTINT)
				*va_arg(ap, short *) = ret;
			else
				*va_arg(ap, int *) = ret;
			continue;	/* no output */
		case 'O':
			flags |= LONGINT;
			/*FALLTHROUGH*/
		case 'o':
			_uquad = UARG();
			base = OCT;
			goto nosign;
		case 'p':
			/* upstream's cast goes straight to 64 bits, which gcc warns about */
			_uquad = (int)va_arg(ap, void *);
			base = HEX;
			xdigs = xdigs_lower;
			flags |= HEXPREFIX;
			ch = 'x';
			goto nosign;
		case 's':
			if ((cp = va_arg(ap, char *)) == NULL)
				cp = null_str;
			if (prec >= 0) {
				char *p = func_003A4FC8(cp, 0, prec);

				if (p != NULL) {
					size = p - cp;
					if (size > prec)
						size = prec;
				} else
					size = prec;
			} else
				size = strlen(cp);
			sign = '\0';
			break;
		case 'U':
			flags |= LONGINT;
			/*FALLTHROUGH*/
		case 'u':
			_uquad = UARG();
			base = DEC;
			goto nosign;
		case 'X':
			xdigs = xdigs_upper;
			goto hex;
		case 'x':
			xdigs = xdigs_lower;
hex:			_uquad = UARG();
			base = HEX;
			/* leading 0x/X only if non-zero */
			if (flags & ALT && _uquad != 0)
				flags |= HEXPREFIX;

			/* unsigned conversions */
nosign:			sign = '\0';
number:			if ((dprec = prec) >= 0)
				flags &= ~ZEROPAD;

			cp = buf + BUF;
			if (_uquad != 0 || prec != 0) {
				switch (base) {
				case OCT:
					do {
						*--cp = to_char(_uquad & 7);
						_uquad >>= 3;
					} while (_uquad);
					/* handle octal leading 0 */
					if (flags & ALT && *cp != '0')
						*--cp = '0';
					break;

				case DEC:
					/* many numbers are 1 digit */
					while (_uquad >= 10) {
						*--cp = to_char(_uquad % 10);
						_uquad /= 10;
					}
					*--cp = to_char(_uquad);
					break;

				case HEX:
					do {
						*--cp = xdigs[_uquad & 15];
						_uquad >>= 4;
					} while (_uquad);
					break;

				default:
					cp = bad_base_str;
					size = strlen(cp);
					goto skipsize;
				}
			}
			if (base == DEC && (flags & GROUPING))
				cp = add_separators(buf, cp, buf + BUF, &size);
			else
				size = buf + BUF - cp;
		skipsize:
			break;
		default:	/* "%?" prints ?, unless ? is NUL */
			if (ch == '\0')
				goto done;
			/* pretend it was %c with argument ch */
			cp = buf;
			*cp = ch;
			size = 1;
			sign = '\0';
			break;
		}

		realsz = dprec > size ? dprec : size;
		if (sign)
			realsz++;
		else if (flags & HEXPREFIX)
			realsz+= 2;

		/* right-adjusting blank padding */
		if ((flags & (LADJUST|ZEROPAD)) == 0)
			PAD(width - realsz, blanks);

		/* prefix */
		if (sign) {
			PRINT(&sign, 1);
		} else if (flags & HEXPREFIX) {
			ox[0] = '0';
			ox[1] = ch;
			PRINT(ox, 2);
		}

		/* right-adjusting zero padding */
		if ((flags & (LADJUST|ZEROPAD)) == ZEROPAD)
			PAD(width - realsz, zeroes);

		/* leading zeroes from decimal precision */
		PAD(dprec - size, zeroes);

		/* the string or number proper */
		PRINT(cp, size);

		/* left-adjusting padding (always blank) */
		if (flags & LADJUST)
			PAD(width - realsz, blanks);

		/* finally, adjust ret */
		ret += width > realsz ? width : realsz;
	}
done:
	if (!(fp->_flags & __SSTR))
		WRITER(fp->_file, 0, 0, 1);
	return (ret);
	/* NOTREACHED */
}
