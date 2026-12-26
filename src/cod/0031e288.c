/* ee-2.9-991111 matched TU. */

extern void __unpack_d(void *a0, void *a1);

struct s20 { char b[0x20]; };

__attribute__((section(".text.dpadd")))
int dpadd(long long a0, long long a1) {
    struct s20 b00;
    struct s20 b20;
    struct s20 b40;
    __unpack_d(&a0, &b00);
    __unpack_d(&a1, &b20);
    return __pack_d(_fpadd_parts(&b00, &b20, &b40));
}
