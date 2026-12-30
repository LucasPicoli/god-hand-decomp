/* cygnus-2.96 matched TU. */
#include "godhand/sftim.h"

/* cygnus-2.96 */

typedef void (*TcFn)(int, SftimTc *, int *, int *);

extern TcFn D_00459948[][2];


__attribute__((section(".text.SFTIM_Tc2Time")))
void SFTIM_Tc2Time(SftimTc *tc, int *sec, int *flag)
{
    TcFn fn;

    int arg;

    arg = D_00459920[tc->rate];
    fn = D_00459948[tc->rate][tc->drop];
    if (fn == 0) {
        SFLIB_SetErr(0, 0xFF000221U);
        *sec = 0;
        *flag = 1;
        return;
    }
    fn(arg, tc, sec, flag);
}
