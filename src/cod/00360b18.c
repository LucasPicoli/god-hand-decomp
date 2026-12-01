/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"

typedef struct Timer360 {
    unsigned long long count;
    unsigned short last;
    unsigned short pad[3];
} Timer360;

extern volatile unsigned int *D_0045A270[];
/* The tick state is volatile: func_00360B18 can run inside another call of itself (D_00766CCC counts
 * the nesting and a nested call reads the copy at D_00766CB8), so it changes under a reader.
 * plain D_00766CA8: 32 differ; CB8: 23 differ; CC8: 70 vs 73 words; CCC: 72 vs 73. */
extern volatile Timer360 D_00766CA8;
extern volatile Timer360 D_00766CB8;
extern volatile Timer360 *volatile D_00766CC8;
extern volatile int D_00766CCC;

/* Read the current 64-bit hardware timer count, handling 16-bit wraparound and re-entrancy. */
__attribute__((section(".text.func_00360B18")))
unsigned long long func_00360B18(void)
{
    unsigned int hw;
    unsigned long long ret;

    if (D_003EEA78 <= 0 || D_003EEA7C == -1) {
        return 0;
    }

    D_00766CCC++;
    if (D_00766CCC == 1) {
        D_00766CB8 = D_00766CA8;
        D_00766CC8 = &D_00766CB8;
        hw = *D_0045A270[D_003EEA7C] & 0xFFFF;
        if (hw < D_00766CA8.last) {
            D_00766CA8.count += 0x10000;
        }
        D_00766CA8.last = hw;
        ret = hw + D_00766CA8.count;
        D_00766CC8 = &D_00766CA8;
    } else {
        hw = *D_0045A270[D_003EEA7C] & 0xFFFF;
        ret = hw + D_00766CC8->count;
        if (hw < D_00766CC8->last) {
            ret += 0x10000;
        }
    }
    D_00766CCC--;
    return ret;
}
