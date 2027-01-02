/* sn-2.95.3-136 matched TU. */

extern char D_0044D1C8[];
extern void __builtin_delete(void *a0);

__attribute__((section(".text.func_002D5CA8")))
void func_002D5CA8(void *a0, int a1) {
    *(char **)((char *)a0 + 0x30) = D_0044D1C8;
    if (a1 & 1) {
        __builtin_delete(a0);
    }
}
