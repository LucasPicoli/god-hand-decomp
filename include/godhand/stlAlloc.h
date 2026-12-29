/* include/godhand/stlAlloc.h - SGI STL __malloc_alloc_template<0> support (0x31D6E8..). */
#ifndef GODHAND_STLALLOC_H
#define GODHAND_STLALLOC_H

#include "godhand/newlibStddef.h"

/* __default_alloc_template's obj: a free block's first word links the next one. */
typedef union StlObj {
    union StlObj *free_list_link;
    char client_data[1];
} StlObj;

extern char D_003F3D60[];               /* cerr */
extern void (*D_003C4070)(void);        /* __malloc_alloc_oom_handler */
extern void *__ls__7ostreamPCc(void *os, const char *s);
extern void *endl__FR7ostream(void *os);
extern void func_0031DB70(int status) __attribute__((noreturn));  /* exit */

#ifdef __cplusplus
extern "C" {
#endif
void *func_0031D6E8(size_t n);          /* __malloc_alloc_template::_S_oom_malloc */
/* __default_alloc_template::_S_chunk_alloc */
char *func_0031D778(size_t size, int *nobjs);
void *func_0031D928(size_t n);          /* __default_alloc_template::_S_refill */
#ifdef __cplusplus
}
#endif

#endif
