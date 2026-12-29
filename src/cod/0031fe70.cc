/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/typeinfo.h"

/* gcc-2.95.2 gcc/cp/tinfo2.cc, the BUILTIN(Ux) macro (lines 288-300).
   ee-2.9-991111.  typeinfo.h's `#pragma interface` keeps the vtable extern, so this TU
   references _vt$19__builtin_type_info instead of emitting its own copy. */

/* the default placement form from gcc/cp/inc/new.  `throw()` is load-bearing:
   gcc/cp/init.c:2315 sets check_new from TYPE_NOTHROW_P, and that null check
   is retail's `beqz $a1`. */
inline void *operator new (unsigned int, void *place) throw() { return place; }

extern "C" const type_info &func_0031FE70 (void)
  __attribute__((section(".text.func_0031FE70")));

extern "C" const type_info &func_0031FE70 (void) {
  if ((*(void **) D_003C4470) == 0)
    new (D_003C4470) __builtin_type_info (D_00451138);
  return *(type_info *)D_003C4470;
}

