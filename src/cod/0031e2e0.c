/* ee-2.9-991111 matched TU. */

extern void __unpack_d(double *a0, struct fp *a1);

struct fp { int a; int b; int c; int d; long long e; long long f; };




__attribute__((section(".text.dpsub")))
int dpsub(double a0, double a1) {
    struct fp bufA;
    struct fp bufB;
    struct fp bufC;
    __unpack_d(&a0, &bufA);
    __unpack_d(&a1, &bufB);
    bufB.b = bufB.b ^ 1;
    return __pack_d(_fpadd_parts(&bufA, &bufB, &bufC));
}
