#include "godhand/cMessDrawFontCode.h"
#include "godhand/cMessDrawFont.h"
#include "godhand/cMessCommon.h"

extern unsigned short *cMessage_getRubyAddr(cMessage *self, unsigned short id);

__attribute__((section(".text.func_002AFED0")))
void func_002AFED0(cMessDrawFont *self, unsigned short id, float x, float y, cMessDrawFrame *frame,
                   int n)
{
    unsigned short *p;
    unsigned short *msg;
    unsigned short *ruby;
    int count = 0;
    float w;

    p = cMessage_getMessageAddr(D_003C23A4, id);
    msg = p;
    ruby = cMessage_getRubyAddr(D_003C23A4, id);
    while (count <= n) {
        if (*p >> 15) {
            if ((*p & 0xFF00) == 0x8000) {
                break;
            }
        } else {
            ruby = func_002AFC48(self, x, y, msg, p, ruby, frame, n - count);
        }
        w = cMessDrawFont_measureCode(self, p, &frame->scale);
        if (w != 0.0f) {
            x += w + self->unk2C[0] * self->zoomX;
        }
        count += cScriptCmd_getTicks((ScriptCmd *)p);
        p += cMessCommon_getCodeSize(*p);
    }
}
