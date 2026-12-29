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

#include "godhand/criStm.h"
#include "godhand/ehFrameObj.h"

__attribute__((section(".text.copy_reg")))
void *copy_reg(unsigned int reg, FrameState *udata, FrameState *target_udata)
{
    long *from = get_reg_addr(reg, udata, 0);
    long *to = get_reg_addr(reg, target_udata, 0);
    /* __builtin_dwarf_reg_size: signed compares in retail (slti) */
    int n = ((int)reg <= 30) ? 16 : ((int)reg <= 63) ? 4 : 8;
    /* memcpy. Upstream is void; the result is returned for the reason given in get_reg_addr */
    return func_003A5148(to, from, n);
}
