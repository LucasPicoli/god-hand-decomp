/* ee-2.9-991111 matched TU. */
/* Copyright (C) 1989, 92-97, 1998 Free Software Foundation, Inc.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */

/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */

/* get_reg_addr from EGCS gcc/libgcc2.c as of gcc-mirror e6cfb550ab17 (1998-12-08), line 3596.
 * Differences: it isn't static, word_type is long, frame_state is FrameState, NULL is 0 and
 * abort is func_003A7B48.
 * gcc builds its L_eh part with -fexceptions (gcc/Makefile.in line 1045 there), and so do we. */
#include "godhand/ehFrameObj.h"
#include "godhand/newlibStdlib.h"

static inline int in_reg_window(int reg, FrameState *udata) { return 0; }

/* Follows registers saved in another register to the one saved in memory and returns its address,
 * cfa plus offset; aborts for any other kind. */
__attribute__((section(".text.get_reg_addr")))
long *get_reg_addr(unsigned int reg, FrameState *udata, FrameState *sub_udata)
{
    while (udata->saved[reg] == REG_SAVED_REG) {
        reg = udata->reg_or_offset[reg];
        if (in_reg_window(reg, udata)) {
            udata = sub_udata;
            sub_udata = 0;
        }
    }
    if (udata->saved[reg] == REG_SAVED_OFFSET)
        return (long *)(udata->cfa + udata->reg_or_offset[reg]);
    else
        func_003A7B48();
}
