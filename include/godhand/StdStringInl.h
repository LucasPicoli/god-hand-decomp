/* include/godhand/StdStringInl.h - C versions of basic_string's inline members (std/bastring.h of
 * EGCS), for the C units whose retail code has them inlined. stlString.h has the C++ ones. */
/* Main templates for the -*- C++ -*- string classes.
 * Copyright (C) 1994, 1995 Free Software Foundation
 *
 * This file is part of the GNU ANSI C++ Library.  This library is free
 * software; you can redistribute it and/or modify it under the
 * terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2, or (at your option)
 * any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this library; see the file COPYING.  If not, write to the Free
 * Software Foundation, 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
 *
 * As a special exception, if you link this library with files
 * compiled with a GNU compiler to produce an executable, this does not cause
 * the resulting executable to be covered by the GNU General Public License.
 * This exception does not however invalidate any other reasons why
 * the executable file might be covered by the GNU General Public License. */
#ifndef GODHAND_STDSTRINGINL_H
#define GODHAND_STDSTRINGINL_H

#include "godhand/StdString.h"
#include "godhand/globals.h"
#include "godhand/newlibMalloc.h"
#include "godhand/newlibStdlib.h"
#include "godhand/stlAlloc.h"

/* Rep::grab: the characters for one more owner. */
static __inline__ char *StdStringRep_grab(StdStringRep *r)
{
    if (r->selfish)
        return func_003BB058(r);
    r->ref = r->ref + 1;
    /* the characters follow the header */
    return (char *)(r + 1);
}

/* Rep::release: one owner less; the last one gives the block back to its free list. */
static __inline__ void StdStringRep_release(StdStringRep *r)
{
    if (--r->ref == 0) {
        size_t n = r->res + sizeof(StdStringRep);

        if (n > 128) {
            free(r);
        } else {
            size_t i = (n + 7) / 8;
            void **list;

            i = i - 1;
            list = D_003C4030 + i;
            /* the freed block becomes a free-list entry */
            ((StlObj *)r)->free_list_link = *list;
            *list = r;
        }
    }
}

/* operator= */
static __inline__ void StdString_assign(StdString *dst, const StdString *src)
{
    if (src != dst) {
        StdStringRep_release(STDSTRING_REP(dst));
        dst->dat = StdStringRep_grab(STDSTRING_REP(src));
    }
}

/* c_str. Each retail unit has its own "" for the empty string: the unit defines
 * STDSTRING_EMPTY as it before the include. */
#ifdef STDSTRING_EMPTY
static __inline__ const char *StdString_cStr(StdString *s)
{
    if (STDSTRING_REP(s)->len == 0)
        return STDSTRING_EMPTY;
    s->dat[STDSTRING_REP(s)->len] = 0;
    return s->dat;
}
#endif

/* operator+= */
static __inline__ void StdString_append(StdString *s, const char *text)
{
    size_t n = strlen(text);

    func_003BB178(s, STDSTRING_REP(s)->len, 0, text, n);
}

/* The default constructor: one more owner of nilRep, the empty string. */
static __inline__ void StdString_init(StdString *s)
{
    /* D_003BB168 is nilRep */
    s->dat = StdStringRep_grab((StdStringRep *)D_003BB168);
}

/* The constructor from text. */
static __inline__ void StdString_initText(StdString *s, const char *text)
{
    StdString_init(s);
    func_003BB178(s, 0, 0xFFFFFFFFU, text, strlen(text));
}

#endif
