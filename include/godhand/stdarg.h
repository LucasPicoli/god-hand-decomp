/* include/godhand/stdarg.h - variable arguments on the EE: one 8-byte slot per argument. */
#ifndef GODHAND_STDARG_H
#define GODHAND_STDARG_H

typedef char *va_list;
/* no fixed layout: va_arg steps to the next slot and reads it as `type`. */
#define va_arg(ap, type) (*(type *)((ap += 8) - 8))

#endif
