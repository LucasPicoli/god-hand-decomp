/* cygnus-2.96 */
#include "godhand/globals.h"
#include "godhand/criCbTbl.h"

extern void svm_reset_variable(void);

__attribute__((section(".text.SVM_Init")))
void SVM_Init(void)
{
    if (D_003E9944 == 0)
        svm_reset_variable();
    D_003E9944++;
}
