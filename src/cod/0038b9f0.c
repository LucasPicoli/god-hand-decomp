#include "include_asm.h"

/* func_0038B9F0 (bulletNum): forwards to _IO_getc(a0). ee-2.9-991111. */
extern int _IO_getc(char *a0);

__attribute__((section(".text.func_0038B9F0")))
int func_0038B9F0(char *a0) { return _IO_getc(a0); }
