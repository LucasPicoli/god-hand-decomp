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

#include "godhand/ehFrameObj.h"

/* Follows registers saved in another register to the one saved in memory and returns its address,
 * cfa plus offset; aborts for any other kind. */
__attribute__((section(".text.get_reg_addr")))
long *get_reg_addr(unsigned int reg, FrameState *udata, FrameState *sub_udata)
{
    while (udata->saved[reg] == REG_SAVED_REG) {
        reg = udata->reg_or_offset[reg];
    }
    if (udata->saved[reg] == REG_SAVED_OFFSET) {
        /* the slot is a byte offset from the frame address */
        return (long *)(udata->cfa + udata->reg_or_offset[reg]);
    }
    /* abort. Upstream ignores its result. gcc builds this file with -fexceptions (Makefile.in),
     * which keeps this a jal (0x3209BC) instead of a tail call; returning the result, undeclared
     * and so an int, does the same without the flag. */
    return (long *)func_003A7B48();
}
