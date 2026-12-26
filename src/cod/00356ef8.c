/* cygnus-2.96 matched TU. */

extern int Obj34D8_SetGlobalEE0B8_IfField48(void *obj);
extern void SFLIB_SetErr(int a0, unsigned int a1);

__attribute__((section(".text.SFD_GetPaStat")))
int SFD_GetPaStat(void *obj) {
    if (Obj34D8_SetGlobalEE0B8_IfField48(obj)) {
        SFLIB_SetErr(0, 0xFF000141);
        return 0;
    }
    return *(int *)((char*)obj + 0x50);
}
