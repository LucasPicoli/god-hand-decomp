/* cygnus-2.96 matched TU. */

extern int D_00755E80;

__attribute__((section(".text.cvFsExecServer")))
void cvFsExecServer(void) {
    int *p;
    int i;
    void (**q)(void);
    p = &D_00755E80;
    i = 0x1F;
    do {
        q = (void (**)(void))*p;
        p += 4;
        if (q != 0) {
            if (*q != 0) {
                (*q)();
            }
        }
        i--;
    } while (i >= 0);
}
