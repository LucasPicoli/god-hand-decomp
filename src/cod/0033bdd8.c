#include "godhand/globals.h"
#include "godhand/criCbTbl.h"
extern void *func_003A52F0(void *d, int c, unsigned int n);
extern char D_003E9970[];
extern char D_007588C0[];
extern char D_007588C8[];

__attribute__((section(".text.svm_reset_variable")))
void svm_reset_variable(void)
{
    int i;
    int *p;

    func_003A52F0(D_003E9970, 0, 0x20);
    func_003A52F0(&D_007588A0, 0, sizeof(D_007588A0));
    func_003A52F0(&D_007588A8, 0, sizeof(D_007588A8));
    func_003A52F0(D_007588C0, 0, 8);
    func_003A52F0(D_007588C8, 0, 8);
    p = D_003E9950;
    for (i = 0; i < 6; i++) {
        *p++ = 0;
    }
    D_007588B8 = 0;
}

/* Undoes one SVM_Init: the last call clears the lock, unlock and other single callbacks, the
 * groups' flags and counters (svm_reset_variable), and the error callback.
 * svm_reset_variable has to be defined above: with only its declaration, the branch at 0x33BEE0
 * comes out as bnel, 1 word differs (of 22). D_003E9944 is volatile because retail loads it again
 * right after storing it (0x33BEDC); as a plain int it's 21 for 22 instructions. */
__attribute__((section(".text.SVM_Finish")))
void SVM_Finish(void)
{
    if (--D_003E9944 == 0) {
        svm_reset_variable();
        func_003A52F0(&D_007588B0, 0, sizeof(D_007588B0));
    }
}
