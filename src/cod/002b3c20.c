#include "godhand/cObjBase.h"
#include "godhand/cMessage.h"
typedef struct {
    unsigned short unk0;
    unsigned short lo;
    unsigned short hi;
    unsigned short no;
    char data[1];
} EffCmd;

/* cast: this command's record goes on past ScriptCmd */
#define EFF_CMD(o) ((EffCmd *)(o)->cmd)

extern void *func_002B4690(cMessageWin *o, void *p);

__attribute__((section(".text.func_002B3C20")))
int func_002B3C20(cMessageWin *o)
{
    void *p = func_002B4690(o, EFF_CMD(o)->data);
    int no = EFF_CMD(o)->no + 1;
    unsigned int tag = (EFF_CMD(o)->hi << 16) | EFF_CMD(o)->lo;

    switch (tag) {
    case 0x45524F43:
    case 0x65726F63:
        SetEffect(0, no, p, 0, -1, EFFECT_FOLLOW_OWNER);
        break;
    case 0x4D4F4F52:
    case 0x6D6F6F72:
        SetEffect(1, no, p, 0, -1, EFFECT_FOLLOW_OWNER);
        break;
    }
    return 0;
}
