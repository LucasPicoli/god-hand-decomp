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

/* newlib libc/stdio/makebuf.c -- __smakebuf. */

extern int _fstat_r(void *, int, void *);

__attribute__((section(".text.__smakebuf")))
void __smakebuf(register FILE *fp)
{
  struct stat st;

  if (fp->_flags & __SNBF)
    {
      fp->_bf._base = fp->_p = fp->_nbuf;
      fp->_bf._size = 1;
      return;
    }
  if (fp->_file < 0 || _fstat_r (fp->_data, fp->_file, &st) < 0)
    {
      /* do not try to optimise fseek() */
      fp->_flags |= __SNPT;
    }
  else
    {
      if (S_ISREG (st.st_mode) && fp->_seek == __sseek)
	{
	  fp->_flags |= __SOPT;
	  fp->_blksize = BUFSIZ;
	}
      else
	fp->_flags |= __SNPT;
    }

  fp->_flags |= __SNBF;
  fp->_bf._base = fp->_p = fp->_nbuf;
  fp->_bf._size = 1;
}
