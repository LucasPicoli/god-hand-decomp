/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"
#include "godhand/cMessDrawFont.h"

extern char D_00455920[];
extern char D_00455950[];
extern char D_00455BD8[];
extern char D_00455C08[];

__attribute__((section(".text.sjmem_GetUuid")))
int sjmem_GetUuid(int *a0) {
    if (a0 == 0) {
        func_00338A48(D_00455970, D_00455920);
        return 0;
    }
    if (a0[1] != 0) {
        return a0[2];
    }
    func_00338A48(D_00455980, D_00455950);
    return 0;
}

__attribute__((section(".text.sjuni_GetUuid")))
int sjuni_GetUuid(char *a0) {
    if (a0 == 0) {
        func_0033A048(D_00455C28, D_00455BD8);
        return 0;
    }
    if (*(char *)(a0 + 4) != 0) {
        return *(int *)(a0 + 8);
    }
    func_0033A048(D_00455C38, D_00455C08);
    return 0;
}

__attribute__((section(".text.func_002AFC08")))
unsigned short *func_002AFC08(cMessDrawFont *self, cMessDrawFrame *frame)
{
    return func_002AFC48(self, self->unk88, self->unk8C, self->body, self->cursor,
                         self->rubyCursor, frame, self->drawLimit - self->charNum);
}

__attribute__((section(".text.func_002B0480")))
void func_002B0480(cMessDrawFont *self, cMessDrawFrame *frame)
{
    frame->scale = 1.0f;
    frame->colour = D_003C23B0[self->unk4C[0]][self->unk4C[1]];
    frame->unk8 = 0;
}
