/* ee-2.9-991111 matched TU. */

extern void __unpack_d(void *a0, void *a1);
extern void __fpcmp_parts_d(void *a0, void *a1);

__attribute__((section(".text.dpcmp")))
void dpcmp(double a0, double a1) {
    char buf0[0x20];
    char buf1[0x20];
    void *s0;

    __unpack_d(&a0, (void *)buf0);
    s0 = (void *)buf1;
    __unpack_d(&a1, s0);
    __fpcmp_parts_d((void *)buf0, s0);
}
