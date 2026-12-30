/* include/godhand/typeFn.h - g++ 2.95's RTTI functions, for the C files that call them: the ones
 * that return a class's type_info, and __dynamic_cast. typeinfo.h has the type_info classes, for
 * C++ only; the types here are void * in their place. */
#ifndef GODHAND_TYPEFN_H
#define GODHAND_TYPEFN_H

typedef void *(*TypeFn)(void);

void *cObj__tf(void);                   /* 0014e8d8.c */
void *func_00319FC8(void);              /* objScroll's (00133888.c) */
void *func_003201F0(void);              /* __pointer_type_info's (003201f0.c) */
void *func_0031F4A0(void);              /* type_info's (0031f4a0.c) */

/* from and address: the object's own type and its start, from vtable entry 0; sub and subptr: the
 * type the caller has it as. Returns the object as a to, or 0 (0031fae8.cc). */
void *__dynamic_cast(TypeFn from, TypeFn to, int require_public, void *address, TypeFn sub,
                     void *subptr);

#endif
