/* cygnus-2.96 matched TU. */

/* cygnus-2.96 */

typedef struct ErrInf { int w[5]; } ErrInf;
typedef struct H_36D868 { int f0; ErrInf err; } H_36D868;

extern int Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(H_36D868 *h);
extern void M2VERR_SetCode(int a, int b);

__attribute__((section(".text.m2v_GetErrInf")))
void m2v_GetErrInf(H_36D868 *h, ErrInf *out)
{
    if (Obj0000_Set_D_0076A5D8_Check_Field_0_EQ_2(h) != 0) {
        M2VERR_SetCode(0, 0xFF030204);
        return;
    }
    *out = h->err;
}
