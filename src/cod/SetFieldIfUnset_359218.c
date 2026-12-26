extern int SFLIB_SetErr(char *a0, unsigned int a1);

__attribute__((section(".text.SetFieldIfUnset_359218")))
int SetFieldIfUnset_359218(char *a0, int a1) {
    int v1 = *(int *)(a0 + 0x58);
    if (v1 == 0) {
        *(int *)(a0 + 0x58) = a1;
        return 0;
    }
    if (v1 == a1) {
        return 0;
    }
    return SFLIB_SetErr(a0, 0xFF000207U);
}
