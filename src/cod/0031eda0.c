/* sn-2.95.3-136 matched TU. */

#include "godhand/eh.h"

extern int type_info___eq(void *self, void *arg);
extern float __pack_f(void *);

__attribute__((section(".text.__get_eh_context")))
struct eh_context *__get_eh_context(void)
{
  return (*get_eh_context)();
}

__attribute__((section(".text.__ne__C9type_infoRC9type_info")))
int __ne__C9type_infoRC9type_info(void *self, void *arg)
{
  return type_info___eq(self, arg) ^ 1;
}

typedef enum { CLASS_SNAN, CLASS_QNAN, CLASS_ZERO, CLASS_NUMBER, CLASS_INFINITY } fp_class_type;
typedef int SItype;
typedef unsigned int USItype;
typedef short HItype;
typedef struct {
  fp_class_type class;
  unsigned int sign;
  int normal_exp;
  union { SItype ll; HItype l[2]; } fraction;
} fp_number_type;

__attribute__((section(".text.__make_fp")))
float __make_fp(fp_class_type class, unsigned int sign, int exp, USItype frac)
{
  fp_number_type in;
  in.class = class;
  in.sign = sign;
  in.normal_exp = exp;
  in.fraction.ll = frac;
  return __pack_f(&in);
}
