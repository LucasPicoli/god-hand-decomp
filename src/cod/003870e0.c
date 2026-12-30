#include "godhand/SndReq.h"

extern int SdeStrStatusGetByWorkId(int a0);

__attribute__((section(".text.SdeStrPlay")))
int SdeStrPlay(short id)
{
    int st;
    SndReq *node;

    st = SdeStrStatusGetByWorkId(id);
    if (st & 8)
        return -1;
    node = SdeStrExeOpen();
    if (node == 0)
        return -1;
    node->workId = id;
    node->used = 1;
    node->flags = SNDREQ_F_COMMAND;
    node->state = 2;
    node->cmd = 2;
    node->handle = 0;
    return 0;
}
