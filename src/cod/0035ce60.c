#include "godhand/mwsfd.h"

extern int Obj34D8_SetGlobalEE0B8_IfField48(SftimHn *hn);
extern void Obj35D0_SetFields_0_4_8_C_D1B0(char *p, int a1, int a2, int a3, int a4);
extern void SFBUF_SetUoch(SftimHn *hn, int ch, int idx, char *a3);

__attribute__((section(".text.SFD_SetUsrSj")))
int SFD_SetUsrSj(SftimHn *hn, int idx, SjObj *sj, int a3)
{
    SfdUsrStg *usr = &hn->usr;
    int ch;
    char *p;
    char *e;

    if (Obj34D8_SetGlobalEE0B8_IfField48(hn) != 0)
        return SFLIB_SetErr(0, 0xFF000191);
    ch = usr->ch;
    e = usr->sj;
    if (ch == SFD_CH_NONE)
        return SFLIB_SetErr(hn, 0xFF000602);
    p = e + idx * 16 + 4;
    /* (int): the entry keeps the joint in an int word */
    Obj35D0_SetFields_0_4_8_C_D1B0(p, (int)sj, a3, 0, 0);
    SFBUF_SetUoch(hn, ch, idx, p);
    return 0;
}
