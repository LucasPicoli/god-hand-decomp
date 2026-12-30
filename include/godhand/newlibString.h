/* include/godhand/newlibString.h - newlib string functions the game code calls. */
#ifndef GODHAND_NEWLIBSTRING_H
#define GODHAND_NEWLIBSTRING_H

/* memset */
void *func_003A52F0(void *dst, int c, unsigned int n);
/* memcmp */
int func_003A50B4(const void *a, const void *b, int n);
/* memmove */
void *func_003A51F4(void *dst, const void *src, unsigned int n);

#endif /* GODHAND_NEWLIBSTRING_H */
