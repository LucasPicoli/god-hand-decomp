/* sn-2.95.3-136 matched TU. */
#include "godhand/cSubScr.h"

__attribute__((section(".text.func_0015FD18")))
struct cIDObj *func_0015FD18(cSubScr *self, int kind) {
    int i;
    if (kind == -1) return 0;
    for (i = 0; i < SUBSCR_ENTS; i++) {
        if (self->ents[i].kind == kind) return self->ents[i].screen;
    }
    return 0;
}

__attribute__((section(".text.Obj0000_Call_func_0015FD18_Field_48_161288")))
struct cIDObj *Obj0000_Call_func_0015FD18_Field_48_161288(cSubScr *self) {
    return func_0015FD18(self, self->kind);
}

__attribute__((section(".text.func_0028ED28")))
void func_0028ED28(void *a0, int d) {
    char *p = (char *)a0;
    *(int *)(p + 0x5B4) += d;
    if (*(int *)(p + 0x5B4) < 0) *(int *)(p + 0x5B4) = 0;
    if (*(int *)(p + 0x5B4) > 100000) *(int *)(p + 0x5B4) = 100000;
    if (d > 0) *(float *)(p + 0x5B8) = 90.0f;
}
