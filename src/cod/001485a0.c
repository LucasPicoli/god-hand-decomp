/* sn-2.95.3-136: model node setup; fills the node's packet data and returns the end of it (0x1485A0). */
#include "godhand/cModel.h"

extern int func_00155138(cModelNode *node);
extern int func_00155248(cModelNode *node);
extern void func_00154A90(cModelNode *node, int buf, int c);
extern void func_00155358(cModelNode *node, int buf, int c);
extern void func_00148F50(cModelNode *node, cScrHeader **data, void *box);
extern void func_001490B0(cModelNode *node, cScrHeader **data, void *box);

__attribute__((section(".text.func_001485A0")))
int func_001485A0(cModelNode *node, cScrHeader *data, int b, int flags, int n, void *box, int buf)
{
    cScrHeader *ref;
    int big;
    unsigned short num;

    node->unk400 = b;
    node->unk384 = 0;
    node->dispFlags = flags;
    node->tag = 0;
    node->data = data;
    ref = data;
    num = data->partNum;
    node->meshNum = num;
    big = data->partNum >= 2;
    if (big) {
        int size = func_00155138(node);
        node->pktBuf = buf;
        func_00154A90(node, buf, 0);
        buf += size;
    } else {
        int size = func_00155248(node);
        node->pktBuf = buf;
        func_00155358(node, buf, 0);
        buf += size;
    }
    if (flags & 0x01000000) {
        func_00148F50(node, &ref, box);
    } else {
        func_001490B0(node, &ref, box);
    }
    return buf;
}
