/* sn-2.95.3-136 matched TU. */

__attribute__((section(".text.SFSEE_FixAvPlay")))
void SFSEE_FixAvPlay(char *a0, int a1, int a2) {
    int *p = *(int **)(a0 + 0x36B0);
    if (p != 0) {
        if (p[0x36E] < 0) p[0x36E] = a1;
        if (p[0x36F] < 0) p[0x36F] = a2;
    }
}
