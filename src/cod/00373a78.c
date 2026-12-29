/* sn-2.95.3-136. */
#include "godhand/cSnd.h"
#include "godhand/seqNode.h"
extern int func_00373B20(char *self);

__attribute__((section(".text.func_00373A78")))
int func_00373A78(cSndBgmNode *node)
{
    int i;

    if (func_00373A50(node) == 0) {
        return 1;
    }
    /* (char *): the declaration above takes the node as bytes */
    if (func_00373B20((char *)node) == 1) {
        for (i = 0; i < node->unk58; i++) {
            if (node->unk1C[i] > 0.0f) {
                return 0;
            }
        }
        return 1;
    }
    if (node->unk18 > 0.0f) {
        return 0;
    }
    return 1;
}
