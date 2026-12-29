/* include/godhand/exception.h - g++'s exception classes (gcc/cp/inc/exception and typeinfo as of
 * gcc-mirror e6cfb550ab17), the parts 00321500.cc uses. gcc's terms are in that file. */
// Exception Handling support header for -*- C++ -*-
// Copyright (C) 1995, 96-97, 1998 Free Software Foundation
// RTTI support for -*- C++ -*-
// Copyright (C) 1994, 95-97, 1998 Free Software Foundation

#ifndef GODHAND_EXCEPTION_H
#define GODHAND_EXCEPTION_H

/* as in exception: the inline members and tables are emitted elsewhere */
#pragma interface

class exception {
public:
    exception () { }
    virtual ~exception () { }
    virtual const char* what () const;
};

class bad_exception : public exception {
public:
    bad_exception () { }
    virtual ~bad_exception () { }
};

class bad_cast : public exception {
public:
    bad_cast () { }
    virtual ~bad_cast () { }
};

class bad_typeid : public exception {
public:
    bad_typeid () { }
    virtual ~bad_typeid () { }
};

#endif
