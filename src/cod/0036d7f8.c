/* cygnus-2.96 matched TU. */

typedef struct E_36D7F8 { void *fn; void *arg; } E_36D7F8;
typedef struct H_36D7F8 { int f0; E_36D7F8 e; } H_36D7F8;

extern int Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(H_36D7F8 *h);
extern void M2VERR_SetCode(int a, int b);

__attribute__((section(".text.M2V_SetErrFunc")))
void M2V_SetErrFunc(H_36D7F8 *h, void *fn, void *arg)
{
    E_36D7F8 *e;
    int ok;

    ok = Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(h);
    e = &h->e;
    if (ok != 0) {
        M2VERR_SetCode(0, 0xFF030203);
        return;
    }
    e->fn = fn;
    e->arg = arg;
}
