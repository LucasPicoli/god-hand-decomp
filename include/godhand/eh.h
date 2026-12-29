/* include/godhand/eh.h - libgcc exception handling: exception.cc's hooks and
 * libgcc2.c's per-thread eh_context. */
#ifndef GODHAND_EH_H
#define GODHAND_EH_H

typedef void (*eh_handler)(void) __attribute__((noreturn));

/* libgcc's language-neutral exception info (eh-common.h). */
typedef void *(*__eh_matcher)(void *, void *, void *);

typedef struct __eh_info {
    __eh_matcher match_function;
    short language;
    short version;
} __eh_info;

typedef void (*cleanup_fn)(void *, int);

/* exception.cc's cp_eh_info; bool is a word on this target. */
typedef struct cp_eh_info {
    __eh_info eh_info;
    void *value;
    void *type;
    cleanup_fn cleanup;
#ifdef __cplusplus
    bool caught;                        /* 0x14 */
#else
    int caught;                         /* 0x14 */
#endif
    struct cp_eh_info *next;
    long handlers;
    void *original_value;
} cp_eh_info;

#ifndef __cplusplus

/* libgcc2.c's per-thread eh_context. eh_context_static clears 0x10 bytes. */
struct eh_context {
    void *handler_label;                /* 0x0 */
    void **dynamic_handler_chain;       /* 0x4 */
    cp_eh_info *info;                   /* 0x8 */
    void *table_index;                  /* 0xC */
};

/* What new_eh_context allocates: the context and the first link of its handler chain. */
struct eh_full_context {
    struct eh_context c;
    void *top_elt[2];                   /* 0x10 */
};

typedef char eh_context_size_check[(sizeof(struct eh_context) == 0x10) ? 1 : -1];

/* Returns the thread's context. Starts as eh_context_initialize, which
 * installs eh_context_static here. */
extern struct eh_context *(*get_eh_context)(void);

/* Installs eh_context_static in get_eh_context and returns its context. */
struct eh_context *eh_context_initialize(void);

/* The one context, set up on the first call. */
struct eh_context *eh_context_static(void);

/* The current thread's context. */
struct eh_context *__get_eh_context(void);

/* The address of the current thread's dynamic handler chain. */
void ***__get_dynamic_handler_chain(void);

#endif

/* One region of an old-model exception table. */
typedef struct old_exception_table {
    void *start_region;
    void *end_region;
    void *exception_handler;
} old_exception_table;

/* One region of a new-model table; match_info says which types it catches. */
typedef struct exception_table {
    void *start_region;
    void *end_region;
    void *exception_handler;
    void *match_info;
} exception_table;

/* The language of an exception table. */
typedef struct exception_lang_info {
    short language;
    short version;
} exception_lang_info;

typedef struct exception_descriptor {
    void *runtime_id_field;             /* NEW_EH_RUNTIME in a new-model table */
    exception_lang_info lang;
    exception_table table[1];
} exception_descriptor;

/* libgcc2.c's marker value, a pointer no table holds */
#define NEW_EH_RUNTIME ((void *)-2)

#ifdef __cplusplus
extern "C" {
#endif
/* The handler of the region of `table` that covers pc, or 0. With rethrow, pc is the region
 * being rethrown from and the search starts there. *cleanup is 0 when a catch type matched. */
void *find_exception_handler(void *pc, exception_descriptor *table, __eh_info *eh_info,
                             int rethrow, int *cleanup);
/* The handler of the narrowest old-model region of `table` that covers pc, or 0. */
void *old_find_exception_handler(void *pc, old_exception_table *table);
/* The address of the current thread's exception info. */
cp_eh_info **__get_eh_info(void);
/* The caught exception's info. A catch block calls it, and __exception_info gets its type from
 * this declaration. */
cp_eh_info *__start_cp_handler(void);
/* Call the installed unexpected handler (__unexpected_func); never returns. */
void unexpected(void) __attribute__((noreturn));
#ifndef __cplusplus
/* Call the installed terminate handler (__terminate_func); never returns. cc1plus declares it. */
void terminate(void) __attribute__((noreturn));
#endif
/* Calls __terminate_func. */
void __terminate(void);
/* Throw or rethrow the current exception (libgcc2.c): __throw and __rethrow with the DWARF 2
 * unwinder, the __sj pair with setjmp and longjmp. */
void __throw(void);
void __rethrow(void *index);
void __sjthrow(void) __attribute__((noreturn));
void __sjpopnthrow(void) __attribute__((noreturn));
/* 1 when the current exception's language matches it to the catch type `rtime`. */
int __eh_rtime_match(void *rtime);
/* libgcc's empty function. */
void func_00320AE0(void);
/* The thrown object, converted to the catch clause's type, or 0 (tinfo2.cc). */
void *__throw_type_match_rtti(const void *catch_type, const void *throw_type, void *objptr);
#ifdef __cplusplus
}
#endif

extern eh_handler D_003C4908;           /* __terminate_func */
extern eh_handler D_003C4F00;           /* __unexpected_func */

extern struct eh_context D_00755BF8; /* the context */

#endif
