/* ee-2.9-991111 matched TU. */

extern int _IO_sputbackc();

__attribute__((section(".text.sputbackc__9streambufc")))
int sputbackc__9streambufc(void *a0, int a1) {
    return _IO_sputbackc(a0, (char)a1);
}
