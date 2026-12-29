/*
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms are permitted
 * provided that the above copyright notice and this paragraph are
 * duplicated in all such forms and that any documentation,
 * advertising materials, and other materials related to such
 * distribution and use acknowledge that the software was developed
 * by the University of California, Berkeley.  The name of the
 * University may not be used to endorse or promote products derived
 * from this software without specific prior written permission.
 * THIS SOFTWARE IS PROVIDED ``AS IS'' AND WITHOUT ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 */

/* sn-2.95.3-136 matched TU. */
#include "godhand/newlibStdio.h"

/* newlib libc/stdio -- transcribed. */

extern long func_003AE008(void *, int, long, int);	/* _lseek_r */
extern long func_003AE128(void *, int, char const *, int);	/* _write_r */

__attribute__((section(".text.__swrite")))
int __swrite(void *cookie, char const *buf, int n)
{
  register FILE *fp = (FILE *) cookie;

  if (fp->_flags & __SAPP)
    (void) func_003AE008 (fp->_data, fp->_file, (int) 0, SEEK_END);
  fp->_flags &= ~__SOFF;	/* in case FAPPEND mode is set */
  return func_003AE128 (fp->_data, fp->_file, buf, n);
}
