/* include/godhand/stlString.h - C++ view of EGCS's libstdc++ string and SGI vector (gcc-mirror
 * e6cfb550ab17, 1998-12-08; gcc 2.95.3 has the same code except for __destroy_aux's test),
 * reduced to the members the game's units use: std/bastring.h (basic_string<char>),
 * stl/stl_alloc.h (__default_alloc_template), stl/stl_construct.h and stl/stl_vector.h. */
/* The notices of the transcribed sources follow. */

/* libstdc++/stl/stl_vector.h: */
/*
 *
 * Copyright (c) 1994
 * Hewlett-Packard Company
 *
 * Permission to use, copy, modify, distribute and sell this software
 * and its documentation for any purpose is hereby granted without fee,
 * provided that the above copyright notice appear in all copies and
 * that both that copyright notice and this permission notice appear
 * in supporting documentation.  Hewlett-Packard Company makes no
 * representations about the suitability of this software for any
 * purpose.  It is provided "as is" without express or implied warranty.
 *
 *
 * Copyright (c) 1996
 * Silicon Graphics Computer Systems, Inc.
 *
 * Permission to use, copy, modify, distribute and sell this software
 * and its documentation for any purpose is hereby granted without fee,
 * provided that the above copyright notice appear in all copies and
 * that both that copyright notice and this permission notice appear
 * in supporting documentation.  Silicon Graphics makes no
 * representations about the suitability of this software for any
 * purpose.  It is provided "as is" without express or implied warranty.
 */

/* libstdc++/stl/stl_alloc.h: */
/*
 * Copyright (c) 1996-1997
 * Silicon Graphics Computer Systems, Inc.
 *
 * Permission to use, copy, modify, distribute and sell this software
 * and its documentation for any purpose is hereby granted without fee,
 * provided that the above copyright notice appear in all copies and
 * that both that copyright notice and this permission notice appear
 * in supporting documentation.  Silicon Graphics makes no
 * representations about the suitability of this software for any
 * purpose.  It is provided "as is" without express or implied warranty.
 */

/* libstdc++/stl/stl_construct.h: */
/*
 *
 * Copyright (c) 1994
 * Hewlett-Packard Company
 *
 * Permission to use, copy, modify, distribute and sell this software
 * and its documentation for any purpose is hereby granted without fee,
 * provided that the above copyright notice appear in all copies and
 * that both that copyright notice and this permission notice appear
 * in supporting documentation.  Hewlett-Packard Company makes no
 * representations about the suitability of this software for any
 * purpose.  It is provided "as is" without express or implied warranty.
 *
 *
 * Copyright (c) 1996,1997
 * Silicon Graphics Computer Systems, Inc.
 *
 * Permission to use, copy, modify, distribute and sell this software
 * and its documentation for any purpose is hereby granted without fee,
 * provided that the above copyright notice appear in all copies and
 * that both that copyright notice and this permission notice appear
 * in supporting documentation.  Silicon Graphics makes no
 * representations about the suitability of this software for any
 * purpose.  It is provided "as is" without express or implied warranty.
 */

/* libstdc++/stl/stl_uninitialized.h: */
/*
 *
 * Copyright (c) 1994
 * Hewlett-Packard Company
 *
 * Permission to use, copy, modify, distribute and sell this software
 * and its documentation for any purpose is hereby granted without fee,
 * provided that the above copyright notice appear in all copies and
 * that both that copyright notice and this permission notice appear
 * in supporting documentation.  Hewlett-Packard Company makes no
 * representations about the suitability of this software for any
 * purpose.  It is provided "as is" without express or implied warranty.
 *
 *
 * Copyright (c) 1996,1997
 * Silicon Graphics Computer Systems, Inc.
 *
 * Permission to use, copy, modify, distribute and sell this software
 * and its documentation for any purpose is hereby granted without fee,
 * provided that the above copyright notice appear in all copies and
 * that both that copyright notice and this permission notice appear
 * in supporting documentation.  Silicon Graphics makes no
 * representations about the suitability of this software for any
 * purpose.  It is provided "as is" without express or implied warranty.
 */

/* libstdc++/stl/stl_algobase.h: */
/*
 *
 * Copyright (c) 1994
 * Hewlett-Packard Company
 *
 * Permission to use, copy, modify, distribute and sell this software
 * and its documentation for any purpose is hereby granted without fee,
 * provided that the above copyright notice appear in all copies and
 * that both that copyright notice and this permission notice appear
 * in supporting documentation.  Hewlett-Packard Company makes no
 * representations about the suitability of this software for any
 * purpose.  It is provided "as is" without express or implied warranty.
 *
 *
 * Copyright (c) 1996-1998
 * Silicon Graphics Computer Systems, Inc.
 *
 * Permission to use, copy, modify, distribute and sell this software
 * and its documentation for any purpose is hereby granted without fee,
 * provided that the above copyright notice appear in all copies and
 * that both that copyright notice and this permission notice appear
 * in supporting documentation.  Silicon Graphics makes no
 * representations about the suitability of this software for any
 * purpose.  It is provided "as is" without express or implied warranty.
 */

/* libstdc++/std/bastring.h: */
// Main templates for the -*- C++ -*- string classes.
// Copyright (C) 1994, 1995 Free Software Foundation

// This file is part of the GNU ANSI C++ Library.  This library is free
// software; you can redistribute it and/or modify it under the
// terms of the GNU General Public License as published by the
// Free Software Foundation; either version 2, or (at your option)
// any later version.

// This library is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License
// along with this library; see the file COPYING.  If not, write to the Free
// Software Foundation, 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

// As a special exception, if you link this library with files
// compiled with a GNU compiler to produce an executable, this does not cause
// the resulting executable to be covered by the GNU General Public License.
// This exception does not however invalidate any other reasons why
// the executable file might be covered by the GNU General Public License.

// Written by Jason Merrill based upon the specification by Takanori Adachi
// in ANSI X3J16/94-0013R2.

#ifndef GODHAND_STLSTRING_H
#define GODHAND_STLSTRING_H

#include "godhand/StdString.h"
#include "godhand/globals.h"
#include "godhand/stlAlloc.h"

extern "C" {
#include "godhand/newlibMalloc.h"
#include "godhand/newlibStdlib.h"
}

inline void *operator new(unsigned int, void *p) throw() { return p; }

/* __default_alloc_template::_S_freelist_index */
static inline unsigned int freelist_index(unsigned int n) { return (n + 8 - 1) / 8 - 1; }

/* __default_alloc_template::allocate, with __malloc_alloc_template::allocate */
static inline void *alloc_allocate(unsigned int n)
{
    if (n > 128) {
        void *r = func_003A7C70(n);
        if (r == 0)
            r = func_0031D6E8(n);
        return r;
    }
    void **list = D_003C4030 + freelist_index(n);
    void *r = *list;
    if (r == 0)
        return func_0031D928((n + 8 - 1) & ~7);
    *list = ((StlObj *)r)->free_list_link;
    return r;
}

/* __default_alloc_template::deallocate */
static inline void alloc_deallocate(void *p, unsigned int n)
{
    if (n > 128) {
        free(p);
        return;
    }
    void **list = D_003C4030 + freelist_index(n);
    ((StlObj *)p)->free_list_link = (StlObj *)*list;
    *list = p;
}

struct StringRep : StdStringRep {
    /* the characters follow the header */
    char *data() { return (char *)(this + 1); }
    char *grab()
    {
        if (selfish)
            return func_003BB058(this);
        ++ref;
        return data();
    }
    void release()
    {
        if (--ref == 0)
            alloc_deallocate(this, sizeof(StringRep) + res);
    }
};

struct BasicString : StdString {
    /* the header sits right before the characters (STDSTRING_REP) */
    StringRep *rep() const { return (StringRep *)STDSTRING_REP(this); }
    unsigned int length() const { return rep()->len; }
    BasicString &replace(unsigned int pos, unsigned int n1, const char *s, unsigned int n2)
    {
        /* replace returns self */
        return *(BasicString *)func_003BB178(this, pos, n1, s, n2);
    }
    BasicString &assign(const char *s) { return replace(0, 0xFFFFFFFFU, s, strlen(s)); }
    BasicString &append(const char *s, unsigned int n) { return replace(length(), 0, s, n); }
    BasicString &operator+=(const char *s) { return append(s, strlen(s)); }
    /* D_003BB168 is nilRep, the empty string's header */
    BasicString() { dat = ((StringRep *)D_003BB168)->grab(); }
    BasicString(const BasicString &str) { dat = str.rep()->grab(); }
    BasicString(const char *s)
    {
        /* nilRep, as in the default constructor */
        dat = ((StringRep *)D_003BB168)->grab();
        assign(s);
    }
    ~BasicString() { rep()->release(); }
    BasicString &operator=(const BasicString &str)
    {
        if (&str != this) {
            rep()->release();
            dat = str.rep()->grab();
        }
        return *this;
    }
    void terminate() const { dat[length()] = 0; }
    const char *c_str() const
    {
        if (length() == 0)
            return D_0045D008;
        terminate();
        return dat;
    }
};

/* stl/stl_construct.h. The destroy loop's `<` is EGCS's own (stl_construct.h:60 at
 * e6cfb550ab17), and retail has it (sltu at 0x385F24); `!=` came in on 1999-01-20
 * (4f6478b76074). */
template <class T> static inline void construct(T *p, const T &value) { new (p) T(value); }
template <class T> static inline void destroy(T *pointer) { pointer->~T(); }
template <class T> inline void __destroy_aux(T *first, T *last)
{
    for (; first < last; ++first)
        destroy(first);
}
template <class T> inline void __destroy(T *first, T *last, T *) { __destroy_aux(first, last); }
template <class T> inline void destroy(T *first, T *last) { __destroy(first, last, first); }

struct FalseType {};                    /* __false_type */

/* A unit that uses push_back or insert_aux declares, for its T, vector_insert_aux(v, pos, x)
 * (the out-of-line _M_insert_aux) and uninitialized_copy_aux (__uninitialized_copy_aux). */
template <class T> struct Vector {
    T *start;
    T *finish;
    T *end_of_storage;

    T *begin() { return start; }
    T *end() { return finish; }
    unsigned int size() { return end() - begin(); }
    T &operator[](unsigned int n) { return *(begin() + n); }
    /* simple_alloc */
    static T *allocate(unsigned int n)
    {
        /* the allocator hands out untyped memory */
        return 0 == n ? 0 : (T *)alloc_allocate(n * sizeof(T));
    }
    static void deallocate(T *p, unsigned int n)
    {
        if (0 != n)
            alloc_deallocate(p, n * sizeof(T));
    }
    static T *copy(T *first, T *last, T *result)
    {
        for (int n = last - first; n > 0; --n) {
            *result = *first;
            ++first;
            ++result;
        }
        return result;
    }
    static T *copy_backward(T *first, T *last, T *result)
    {
        for (int n = last - first; n > 0; --n)
            *--result = *--last;
        return result;
    }
    static T *uninitialized_copy_(T *first, T *last, T *result, T *)
    {
        return uninitialized_copy_aux(first, last, result, FalseType());
    }
    static T *uninitialized_copy(T *first, T *last, T *result)
    {
        return uninitialized_copy_(first, last, result, (T *)0);
    }
    void push_back(const T &x)
    {
        if (finish != end_of_storage) {
            construct(finish, x);
            ++finish;
        } else {
            vector_insert_aux(this, end(), x);
        }
    }
    T *erase(T *first, T *last)
    {
        T *i = copy(last, finish, first);
        ::destroy(i, finish);
        finish = finish - (last - first);
        return first;
    }
    void clear() { erase(begin(), end()); }
    /* _M_insert_aux(position, x): insert x at position, growing the storage when full */
    void insert_aux(T *position, const T &x)
    {
        if (finish != end_of_storage) {
            construct(finish, *(finish - 1));
            ++finish;
            T x_copy = x;
            copy_backward(position, finish - 2, finish - 1);
            *position = x_copy;
        } else {
            const unsigned int old_size = size();
            const unsigned int len = old_size != 0 ? 2 * old_size : 1;
            T *new_start = allocate(len);
            T *new_finish = new_start;
            new_finish = uninitialized_copy(start, position, new_start);
            construct(new_finish, x);
            ++new_finish;
            new_finish = uninitialized_copy(position, finish, new_finish);
            ::destroy(begin(), end());
            deallocate(start, end_of_storage - start);
            start = new_start;
            finish = new_finish;
            end_of_storage = new_start + len;
        }
    }
};

#endif
