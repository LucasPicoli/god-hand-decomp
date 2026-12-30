#include "godhand/criFs.h"
#include "godhand/menuCtl.h"
#include "godhand/globals.h"

typedef struct FileName {
    long a;
    unsigned short b;
    unsigned char c;
} FileName;

extern int func_00381B38(MenuCtl *self, MenuSndInfo *info, MenuSnd *snd);
extern void func_0032DE88(void *ply, int a1);
extern void func_0032DEF8(void *ply, int a1);
extern void func_0032DF70(void *ply, int a1, int a2);
extern void func_003821D8(MenuCtl *self, SndMixer *mix);
extern void func_003825A8(MenuCtl *self, SndMixer *mix);
extern void func_0032D9B8(void *ply, char *name, int a2);
extern int func_0032E040(void *ply, int a1);
extern FileName D_0045C7F0;
extern FileName D_0077BF80;

__attribute__((section(".text.func_00381BC8")))
int func_00381BC8(MenuCtl *self, MenuSnd *snd)
{
    MenuSndInfo *info = (MenuSndInfo *)(snd + 1); /* cast: sndInfo follows snd in MenuCtl */
    int r;
    int len;
    char *src;
    FileName *d;

    r = func_00381B38(self, info, snd);
    if (r != 0) {
        snd->result = r;
        return 1;
    }
    func_0032DE88(info->ply, 1);
    func_0032DEF8(info->ply, 1);
    func_0032DF70(info->ply, 1, 1);
    /* (SndMixer *): snd and the sndInfo after it, passed as one */
    func_003821D8(self, (SndMixer *)snd);
    func_003825A8(self, (SndMixer *)snd);
    d = &D_0077BF80;
    d->a = D_0045C7F0.a;
    d->b = D_0045C7F0.b;
    d->c = D_0045C7F0.c;
    len = STDSTRING_REP(&self->aixName)->len;
    if (len == 0) {
        src = D_0045C800;
    } else {
        self->aixName.dat[len] = 0;
        src = self->aixName.dat;
    }
    func_003A53A8((char *)d, src);
    func_0032D9B8(info->ply, (char *)&D_0077BF80, 0);
    snd->kind = 0;
    func_0032E040(info->ply, 0);
    return 0;
}
