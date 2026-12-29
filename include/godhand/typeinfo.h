/* include/godhand/typeinfo.h - g++ 2.95.3's type_info classes (gcc/cp/inc/typeinfo,
 * gcc/cp/tinfo.h), the parts the units here use. Both upstream files
 * carry only these lines; gcc's terms are in 0031f508.cc. */
// RTTI support for -*- C++ -*-
// Copyright (C) 1994, 95-97, 1998 Free Software Foundation
// RTTI support internals for -*- C++ -*-
// Copyright (C) 1994, 1995, 1996, 1998 Free Software Foundation

#ifndef GODHAND_TYPEINFO_H
#define GODHAND_TYPEINFO_H

/* as in typeinfo: the inline members and tables are emitted elsewhere */
#pragma interface

class type_info {
private:
    type_info& operator= (const type_info&);
    type_info (const type_info&);
protected:
    explicit type_info (const char *n): _name (n) { }
    const char *_name;
public:
    virtual ~type_info ();
    bool before (const type_info& arg) const;
    const char* name () const { return _name; }
    bool operator== (const type_info& arg) const;
    bool operator!= (const type_info& arg) const;
};

struct __user_type_info : public type_info {
    __user_type_info (const char *n) : type_info (n) {}
    virtual void* dcast (const type_info &, int, void *, const type_info * = 0, void * = 0) const;
};

struct __builtin_type_info : public type_info {
    __builtin_type_info (const char *n) : type_info (n) {}
};

struct __pointer_type_info : public type_info {
    const type_info& type;
    __pointer_type_info (const char *n, const type_info& ti) : type_info (n), type (ti) {}
};

struct __attr_type_info : public type_info {
    enum cv { NONE = 0, CONST = 1, VOLATILE = 2, CONSTVOL = 1 | 2 };
    const type_info& type;
    cv attr;
    __attr_type_info (const char *n, cv a, const type_info& t)
        : type_info (n), type (t), attr (a) {}
};

struct __func_type_info : public type_info {
    __func_type_info (const char *n) : type_info (n) {}
};

#endif
