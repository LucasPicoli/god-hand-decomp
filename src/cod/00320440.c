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

/* __sjthrow, __sjpopnthrow and __eh_rtime_match from EGCS gcc/libgcc2.c as of gcc-mirror
 * e6cfb550ab17 (1998-12-08), lines 3251, 3329 and 3385. Differences: DONT_USE_BUILTIN_SETJMP's
 * branches are left out, and so is the fprintf under inhibit_libc (0x3206EC returns 0 without a
 * call).
 * gcc builds its L_eh part with -fexceptions (gcc/Makefile.in line 1045 there), and so do we. */
#include "godhand/eh.h"

/* This is used to throw an exception when the setjmp/longjmp codegen method is used for exception
 * handling. We call __terminate if there are no handlers left. Otherwise we run the cleanup actions
 * off the dynamic cleanup stack, and pop the top of the dynamic handler chain, and use longjmp to
 * transfer back to the associated handler. */
__attribute__((section(".text.__sjthrow")))
void __sjthrow(void)
{
    struct eh_context *eh = (*get_eh_context)();
    void ***dhc = &eh->dynamic_handler_chain;
    void *jmpbuf;
    void (*func)(void *, int);
    void *arg;
    void ***cleanup;

    /* The cleanup chain is one word into the buffer. Get the cleanup chain. */
    cleanup = (void ***)&(*dhc)[1];

    /* If there are any cleanups in the chain, run them now. */
    if (cleanup[0]) {
        double store[200];
        void **buf = (void **)store;
        buf[1] = 0;
        buf[0] = (*dhc);

        /* try { */
        if (!__builtin_setjmp(&buf[2])) {
            *dhc = buf;
            while (cleanup[0]) {
                func = (void (*)(void *, int))cleanup[0][1];
                arg = (void *)cleanup[0][2];

                /* Update this before running the cleanup. */
                cleanup[0] = (void **)cleanup[0][0];

                (*func)(arg, 2);
            }
            *dhc = buf[0];
        }
        /* catch (...) */
        else {
            __terminate();
        }
    }

    /* We must call terminate if we try and rethrow an exception, when there is no exception
     * currently active and when there are no handlers left. */
    if (!eh->info || (*dhc)[0] == 0)
        __terminate();

    /* Find the jmpbuf associated with the top element of the dynamic handler chain. The jumpbuf
     * starts two words into the buffer. */
    jmpbuf = &(*dhc)[2];

    /* Then we pop the top element off the dynamic handler chain. */
    *dhc = (void **)(*dhc)[0];

    /* And then we jump to the handler. */
    __builtin_longjmp(jmpbuf, 1);
}

/* Run cleanups on the dynamic cleanup stack for the current dynamic handler, then pop the handler
 * off the dynamic handler stack, and then throw. */
__attribute__((section(".text.__sjpopnthrow")))
void __sjpopnthrow(void)
{
    struct eh_context *eh = (*get_eh_context)();
    void ***dhc = &eh->dynamic_handler_chain;
    void (*func)(void *, int);
    void *arg;
    void ***cleanup;

    /* The cleanup chain is one word into the buffer. Get the cleanup chain. */
    cleanup = (void ***)&(*dhc)[1];

    /* If there are any cleanups in the chain, run them now. */
    if (cleanup[0]) {
        double store[200];
        void **buf = (void **)store;
        buf[1] = 0;
        buf[0] = (*dhc);

        /* try { */
        if (!__builtin_setjmp(&buf[2])) {
            *dhc = buf;
            while (cleanup[0]) {
                func = (void (*)(void *, int))cleanup[0][1];
                arg = (void *)cleanup[0][2];

                /* Update this before running the cleanup. */
                cleanup[0] = (void **)cleanup[0][0];

                (*func)(arg, 2);
            }
            *dhc = buf[0];
        }
        /* catch (...) */
        else {
            __terminate();
        }
    }

    /* Then we pop the top element off the dynamic handler chain. */
    *dhc = (void **)(*dhc)[0];

    __sjthrow();
}

/* Support code for all exception region-based exception handling. */
__attribute__((section(".text.__eh_rtime_match")))
int __eh_rtime_match(void *rtime)
{
    void *info;
    __eh_matcher matcher;
    void *ret;

    info = *(__get_eh_info());
    matcher = ((__eh_info *)info)->match_function;
    if (!matcher) {
        return 0;
    }
    ret = (*matcher)(info, rtime, (void *)0);
    return (ret != 0);
}
