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

/* throw_helper from EGCS gcc/libgcc2.c as of gcc-mirror e6cfb550ab17 (1998-12-08), line 3698. Later
 * versions (51980de69e7a on, gcc 2.95.3 included) return an SP offset instead of the record in
 * *udata_p. Differences: ANSI definition; __unwinding_cleanup is func_00320AE0. */
#include "godhand/eh.h"
#include "godhand/ehFrameObj.h"
#include "godhand/newlibStdlib.h"

#define FIRST_PSEUDO_REGISTER   79

static inline void *get_return_addr(FrameState *udata, FrameState *sub_udata)
{
    return get_reg(udata->retaddr_column, udata, sub_udata);
}

static inline int in_reg_window(int reg, FrameState *udata)
{
    return 0;
}

/* The handler for a throw at pc, taken from the first frame outward that has one, so a cleanup
 * wins over a catch further out; terminates when there is none. The saved registers of the frames
 * between are copied into my_udata. */
__attribute__((section(".text.throw_helper")))
void *throw_helper(struct eh_context *eh, void *pc, FrameState *my_udata, FrameState **udata_p)
{
    FrameState *udata = *udata_p;
    FrameState ustruct;
    FrameState *sub_udata = &ustruct;
    void *saved_pc = pc;
    void *handler;
    void *handler_p;
    void *pc_p;
    FrameState saved_ustruct;
    int new_eh_model;
    int cleanup = 0;
    int only_cleanup = 0;
    int rethrow = 0;
    int saved_state = 0;
    __eh_info *eh_info = &eh->info->eh_info;

    if (eh->table_index != 0)
        rethrow = 1;

    handler = 0;
    for (;;) {
        FrameState *p = udata;
        udata = next_stack_level(pc, udata, sub_udata);
        sub_udata = p;

        if (!udata)
            break;

        if (udata->eh_ptr == 0)
            new_eh_model = 0;
        else
            new_eh_model = (((exception_descriptor *)(udata->eh_ptr))->runtime_id_field
                            == NEW_EH_RUNTIME);

        if (rethrow) {
            rethrow = 0;
            handler = find_exception_handler(eh->table_index, udata->eh_ptr, eh_info, 1, &cleanup);
            eh->table_index = 0;
        } else if (new_eh_model)
            handler = find_exception_handler(pc, udata->eh_ptr, eh_info, 0, &cleanup);
        else
            handler = old_find_exception_handler(pc, udata->eh_ptr);

        if (handler) {
            if (cleanup) {
                if (!saved_state) {
                    saved_ustruct = *udata;
                    handler_p = handler;
                    pc_p = pc;
                    saved_state = 1;
                    only_cleanup = 1;
                }
            } else {
                only_cleanup = 0;
                break;
            }
        }

        pc = get_return_addr(udata, sub_udata) - 1;
    }

    if (saved_state) {
        udata = &saved_ustruct;
        handler = handler_p;
        pc = pc_p;
        if (only_cleanup)
            func_00320AE0();
    }

    if (!handler)
        __terminate();

    eh->handler_label = handler;

    if (pc == saved_pc)
        udata = my_udata;
    else {
        int i;
        void *handler_pc = pc;

        pc = saved_pc;
        memcpy(udata, my_udata, sizeof(*udata));

        while (pc != handler_pc) {
            FrameState *p = udata;
            udata = next_stack_level(pc, udata, sub_udata);
            sub_udata = p;

            for (i = 0; i < FIRST_PSEUDO_REGISTER; ++i)
                if (i != udata->retaddr_column && udata->saved[i]) {
                    if (in_reg_window(i, udata)
                        && udata->saved[udata->retaddr_column] == REG_SAVED_REG
                        && udata->reg_or_offset[udata->retaddr_column] == i)
                        continue;
                    copy_reg(i, udata, my_udata);
                }

            pc = get_return_addr(udata, sub_udata) - 1;
        }

        if (udata->saved[udata->retaddr_column] == REG_SAVED_REG) {
            i = udata->reg_or_offset[udata->retaddr_column];
            if (in_reg_window(i, udata))
                copy_reg(i, udata, my_udata);
        }
    }

    *udata_p = udata;
    return handler;
}
