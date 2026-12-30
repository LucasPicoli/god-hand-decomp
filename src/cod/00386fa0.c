/* sn-2.95.3-136: SdeStrOpen, queues a copy of a 0x60-byte request in a new node unless the id is
 * already busy or the request is flagged; returns the node's handle. */
#include "godhand/seqNode.h"
#include "godhand/SndReq.h"

extern int SdeStrStatusGetByWorkId(short id);

__attribute__((section(".text.SdeStrOpen")))
int SdeStrOpen(short id, SndStartReq *req)
{
    SndReq *n;

    if (SdeStrStatusGetByWorkId(id) != 0)
        return 0;
    if (req->flags & 0x8000)
        return 0;
    n = SdeStrExeOpen();
    if (n == 0)
        return 0;
    n->used = 1;
    n->handle = SdeSndIdNew();
    n->flags = req->prio;
    n->state = 2;
    n->cmd = -1;
    n->workId = id;
    n->u.start = *req;
    return n->handle;
}
