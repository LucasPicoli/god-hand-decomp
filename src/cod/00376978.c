/* ee-2.9-991111 matched TU. */
#include "godhand/libio.h"
#include "godhand/seqNode.h"
#include "godhand/SndEntry.h"
#include "godhand/SndReq.h"

__attribute__((section(".text.func_00376978")))
SndVoice *func_00376978(void) {
    SndVoice *p = D_0076F050;
    int i = 0;

    do {
        if (p->active == 0) {
            return p;
        }
        i++;
        p++;
    } while (i < SND_VOICE_NUM);
    return 0;
}

__attribute__((section(".text.SdeStrExeOpen")))
SndReq *SdeStrExeOpen(void) {
    SndReq *p = D_0076E590;
    SndReq *end = D_0076E590 + SNDREQ_NUM;

    for (;;) {
        if (p->used == 0) {
            return p;
        }
        p++;
        /* (int): a signed address compare, as retail makes */
        if (!((int)p < (int)end)) {
            return 0;
        }
    }
}

__attribute__((section(".text.func_0037D170")))
SeqCmd *func_0037D170(void) {
    SeqCmd *p = D_0076B9C0;
    SeqCmd *end = D_0076B9C0 + SEQCMD_NUM;

    for (;;) {
        if (p->used == 0) {
            return p;
        }
        p++;
        /* (int): a signed address compare, as retail makes */
        if (!((int)p < (int)end)) {
            return 0;
        }
    }
}

__attribute__((section(".text.func_0037D2D8")))
SeqNode *func_0037D2D8(void) {
    SeqNode *p = D_0076CF20;
    SeqNode *end = D_0076CF20 + SEQ_NUM;

    for (;;) {
        if (p->flags == 0) {
            return p;
        }
        p++;
        /* (int): a signed address compare, as retail makes */
        if (!((int)p < (int)end)) {
            return 0;
        }
    }
}

__attribute__((section(".text.memclr")))
void memclr(char *p, int n) {
    int i;

    for (i = n - 1; i != -1; i--) {
        *p = 0;
        p++;
    }
}

/* Unlink marker from its stream's marker list. */
__attribute__((section(".text._IO_remove_marker")))
void _IO_remove_marker(struct _IO_marker *marker) {
    struct _IO_marker **ptr = &marker->_sbuf->_markers;

    for (; ; ptr = &(*ptr)->_next) {
        if (*ptr == 0) {
            break;
        } else if (*ptr == marker) {
            *ptr = marker->_next;
            return;
        }
    }
}

/* ee-2.9-991111 */
__attribute__((section(".text.is_reading__7filebuf")))
int is_reading__7filebuf(char *p)
{
    int a = (*(int *)p & 0x100) ? *(int *)(p + 0x24) : *(int *)(p + 0xC);
    int b = (*(int *)p & 0x100) ? *(int *)(p + 0x2C) : *(int *)(p + 0x8);

    return (a ^ b) != 0;
}
