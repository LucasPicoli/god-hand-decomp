/* cygnus-2.96 matched TU. */
#include "godhand/globals.h"

typedef struct Timer360 {
    unsigned long long count;
    unsigned short last;
    unsigned short pad[3];
} Timer360;

extern char D_0045A280[];
extern char D_0045A288[];
extern volatile unsigned int *D_0045A270[];
/* The tick state is volatile: func_00360B18 can run inside another call of itself (D_00766CCC counts
 * the nesting and a nested call reads the copy at D_00766CB8), so it changes under a reader.
 * plain D_00766CA8: 84 vs 85 words; CB8: 15 differ; CC8: 84 vs 85; CCC: 84 vs 85. */
extern volatile Timer360 D_00766CA8;
extern volatile Timer360 D_00766CB8;
extern volatile Timer360 *volatile D_00766CC8;
extern volatile int D_00766CCC;

extern int NameTable_getValue(const char *name, int *out);
extern void Obj0000_Set_D_003EEA70_360C80(long long v);

/* Initialize the EE hardware timer channel and double-buffered 64-bit tick state. */
__attribute__((section(".text.func_00360950")))
void func_00360950(int id)
{
    int val;

    if (NameTable_getValue(D_0045A280, &val) == 0) {
        id = val;
    }

    D_003EEA78++;
    if (D_003EEA78 >= 2 && D_003EEA7C == id) {
        return;
    }

    D_003EEA7C = id;
    if (id == -1) {
        Obj0000_Set_D_003EEA70_360C80(1);
        return;
    }

    Obj0000_Set_D_003EEA70_360C80((NameTable_getValue(D_0045A288, &val) == 0) ? (long long)(unsigned int)val : 0x8CA00LL);

    D_003EEA80 = *D_0045A260[id];
    if ((D_003EEA80 & 0xC7) != 0x82) {
        *D_0045A270[id] = 0;
        *D_0045A260[id] = 0x82;
    }

    D_00766CA8.last = (unsigned short)*D_0045A270[id];
    D_00766CA8.count = 0;
    D_00766CB8 = D_00766CA8;
    D_00766CC8 = &D_00766CA8;
    D_00766CCC = 0;
}
