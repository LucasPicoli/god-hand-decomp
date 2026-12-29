/* sn-2.95.3-136: file-select menu states and slot info refresh (0x3835A0..). */

#include "godhand/adxPly.h"
#include "godhand/menuCtl.h"
#include "godhand/globals.h"

extern int func_0032DC58(void *ply);
extern int func_0032DCD0(void *ply, int a1);
extern void func_0032A160(int handle, int *info, void *buf);
extern int func_0032B6E0(int handle);
extern float func_0032AE10(int handle);
extern int func_0032D0C0(int handle);
extern void *func_0031C8B8(unsigned int size, unsigned int align);
extern int func_003A6A20(const char *fmt, ...);
extern int func_00323E80(int a0, int a1, int a2);
extern int func_003244C8(int req);

void func_00383708(MenuCtl *self, MenuPad *pad);
void func_003837E8(MenuCtl *self);

__attribute__((section(".text.func_003835A0")))
void func_003835A0(MenuCtl *unused, MenuPage *v)
{
    char buf[16];

    if (v->flags & 1) {
        MenuSndInfo *a = &v->aix;

        if (a->ply != 0) {
            v->status = func_0032DC58(a->ply);
        } else {
            v->status = -1;
        }
        if (v->status < 0) {
            return;
        }
        {
            int h = func_0032DCD0(a->ply, 0);

            if (h != 0) {
                func_0032A160(h, &a->time, buf);
            }
        }
    } else {
        MenuInfo *b = &v->info;

        if (b->handle != 0) {
            v->status = GuardedCall_00329FD0_329F98((AdxPly *)b->handle);
        } else {
            v->status = -1;
        }
        if (v->status < 0) {
            return;
        }
        func_0032A160(b->handle, &b->time, buf);
        b->unk14 = func_0032B6E0(b->handle);
        b->unk18 = func_0032AE10(b->handle);
        b->unk1C = func_0032D0C0(b->handle);
    }
}

__attribute__((section(".text.func_00383708")))
void func_00383708(MenuCtl *self, MenuPad *pad)
{
    MenuPage *w = &self->page;
    FileList *list = w->list;
    void *buf;

    if (pad->trg & 0x8000) {
        self->unk06 = (self->unk06 == 0 ? list->count : self->unk06) - 1;
    } else if (pad->trg & 0x2000) {
        if (self->unk06 < list->count - 1) {
            self->unk06++;
        } else {
            self->unk06 = 0;
        }
    } else {
        return;
    }
    w->slot = 0;
    w->req = func_00323918(0xFF, self->unk06);
    if ((w->buf = buf = func_0031C8B8(0x800, 0x40)) == 0) {
        func_003A6A20(D_0045CA58);
        w->result = 1;
    } else {
        func_00323E80(w->req, 1, buf);
        self->state = 1;
    }
}

__attribute__((section(".text.func_003837E8")))
void func_003837E8(MenuCtl *self)
{
    MenuPage *w = &self->page;

    if (func_003244C8(w->req) != 3) {
        return;
    }
    if (func_0037FD28(self, w)) {
        self->state = 0;
    } else {
        self->state = 2;
    }
}
