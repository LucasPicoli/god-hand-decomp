/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"
#include "godhand/sceSnprintf.h"
#include "godhand/criAix.h"

extern void __unpack_f(float *, void *);
extern double __make_dp(int, unsigned int, int, unsigned long long);
extern void func_0031EEC8(void *a, void *b);
extern int D_00460DB0;

__attribute__((section(".text.func_0032DC90")))
int func_0032DC90(AixpHn *hn) {
    if (hn == 0) {
        Obj33F8_Tramp_0033F130_FCB0(D_00452B48);
        return -1;
    }
    return hn->stat;
}

__attribute__((section(".text.func_00335AD8")))
int func_00335AD8(char *a0) {
    if (a0 == 0) {
        LSC_CallErrFunc(&D_00454D38);
        return -1;
    }
    return *(char *)(a0 + 1);
}

typedef enum { CLASS_SNAN, CLASS_QNAN, CLASS_ZERO, CLASS_NUMBER, CLASS_INFINITY } fp_class_type;
typedef int SItype;
typedef short HItype;

typedef struct {
  fp_class_type class;
  unsigned int sign;
  int normal_exp;
  union { SItype ll; HItype l[2]; } fraction;
} fp_number_type_sf;




__attribute__((section(".text.fptodp")))
double fptodp(float arg_a)
{
  fp_number_type_sf in;
  __unpack_f(&arg_a, &in);
  return __make_dp(in.class, in.sign, in.normal_exp,
                   (unsigned long long)(unsigned int)in.fraction.ll << 30);
}

__attribute__((section(".text.func_0038C168")))
void *func_0038C168(void)
{
    if (D_00460DB0 == 0) {
        func_0031EEC8(&D_00460DB0, &D_0045D388);
    }
    return &D_00460DB0;
}

__attribute__((section(".text._sceMpegError1")))
void _sceMpegError1(void *m, const char *fmt, int a)
{
    char buf[0x100];
    sceSnprintf(buf, 0x100, fmt, a);
    _sceMpegError(m, buf);
}
