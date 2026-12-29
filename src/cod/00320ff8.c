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

/* __rethrow from EGCS gcc/libgcc2.c as of gcc-mirror e6cfb550ab17 (1998-12-08), line 3915.
 * Differences: frame_state is FrameState, the parameter is declared in the ANSI way, and the
 * STACK_GROWS_DOWNWARD test, which picks the sign of the last subtraction, is resolved.
 * gcc builds its L_eh part with -fexceptions (gcc/Makefile.in line 1045 there), and so do we. */
#include "godhand/eh.h"
#include "godhand/ehFrameObj.h"
#include "godhand/newlibStdlib.h"

/* As __throw, but the search starts after the exception table entry `index`. */
__attribute__((section(".text.__rethrow")))
void __rethrow(void *index)
{
    struct eh_context *eh = (*get_eh_context)();
    void *pc, *handler;
    FrameState ustruct;
    FrameState *udata = &ustruct;
    FrameState my_ustruct, *my_udata = &my_ustruct;

    /* This is required for C++ semantics.  We must call terminate if we
       try and rethrow an exception, when there is no exception currently
       active.  */
    if (!eh->info)
        __terminate();

    /* This is the table index we want to rethrow from. The value of
       the END_REGION label is used for the PC of the throw, and the
       search begins with the next table entry. */
    eh->table_index = index;

    /* Start at our stack frame.  */
label:
    udata = __frame_state_for(&&label, udata);
    if (!udata)
        __terminate();

    /* We need to get the value from the CFA register. */
    udata->cfa = __builtin_dwarf_cfa();

    memcpy(my_udata, udata, sizeof(*udata));

    /* Do any necessary initialization to access arbitrary stack frames.  */
    __builtin_unwind_init();

    /* Now reset pc to the right throw point.  */
    pc = __builtin_extract_return_addr(__builtin_return_address(0)) - 1;

    handler = throw_helper(eh, pc, my_udata, &udata);

    /* Now go!  */

    __builtin_eh_return((void *)eh, udata->cfa - my_udata->cfa, handler);

    /* Epilogue:  restore the handler frame's register values and return
       to the stub.  */
}
