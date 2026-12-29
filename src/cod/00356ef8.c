/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

extern int Obj34D8_SetGlobalEE0B8_IfField48(void *obj);

__attribute__((section(".text.SFD_GetPaStat")))
int SFD_GetPaStat(void *obj) {
    if (Obj34D8_SetGlobalEE0B8_IfField48(obj)) {
        SFLIB_SetErr(0, 0xFF000141);
        return 0;
    }
    return *(int *)((char*)obj + 0x50);
}
