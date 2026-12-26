/* cygnus-2.96 matched TU. */

extern int Obj34D8_SetGlobalEE0B8_IfField48(void *a0);
extern void SFLIB_SetErr(int a0, unsigned int a1, void *a2, void *a3);
extern void func_00350528(void *a0, void *a1);

__attribute__((section(".text.SFD_SetPicUsrBuf")))
void SFD_SetPicUsrBuf(void *a0, void *a1, void *a2, void *a3) {
    if (Obj34D8_SetGlobalEE0B8_IfField48(a0) != 0) {
        SFLIB_SetErr(0, 0xFF000185, a2, a3);
        return;
    }
    func_00350528(a0, a1);
}
