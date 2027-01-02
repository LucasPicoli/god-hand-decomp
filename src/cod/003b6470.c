/* ee-2.9-991111 matched TU. */

__attribute__((section(".text.func_003B6470")))
int func_003B6470(int *a0, int *a1, unsigned int a2) {
    unsigned int n;
    unsigned int i;
    n = a2 >> 2;
    if (n != 0) {
        i = 0;
        do {
            *a0 = *a1;
            a1++;
            i++;
            a0++;
        } while (i < n);
    }
    return 0;
}
