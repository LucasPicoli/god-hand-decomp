/* sn-2.95.3-136: strFadeSetOne, queues a voice-parameter command: with val 0 or -1 every channel is
 * reset (mask 0xF), otherwise the channels in mask get (prm, val); returns 0, or -1 if the queue is full. */
#include "godhand/SndReq.h"

__attribute__((section(".text.strFadeSetOne")))
int strFadeSetOne(short id, short prm, short val, int mask)
{
    SndReq *c = SdeStrExeOpen();
    unsigned int i;
    int bit;

    if (c == 0)
        return -1;
    c->used = 1;
    c->flags = SNDREQ_F_COMMAND;
    c->state = 2;
    c->workId = id;
    c->handle = 0;
    c->cmd = 0;
    if ((unsigned short)(val + 1) < 2) {
        for (i = 0; i < 4; i++) {
            c->u.cmd.ch[i].prm = 0;
            c->u.cmd.ch[i].val = 1;
        }
        c->u.cmd.mask = 0xF;
        return 0;
    }
    bit = 1;
    for (i = 0; i < 4; i++) {
        if (mask & bit) {
            c->u.cmd.ch[i].prm = prm;
            c->u.cmd.ch[i].val = val;
        }
        bit <<= 1;
    }
    c->u.cmd.mask = mask;
    return 0;
}
