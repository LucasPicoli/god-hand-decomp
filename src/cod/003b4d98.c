/* ee-2.9-991111 matched TU. */

/* ee-2.9-991111: sceIoctl(fd, req, arg) over the SIF RPC packet at D_0077FFC0 (0x3B4D98). */
#include "godhand/globals.h"


typedef struct { int f0; int f4; int f8; int fC; } Iob;
typedef struct { char b[0x400]; } IoctlData;
typedef struct {
    int sema;               /* 0x000 */
    void *dst;              /* 0x004 */
    int size;               /* 0x008 */
    int fd;                 /* 0x00C */
    int req;                /* 0x010 */
    IoctlData data;         /* 0x014 */
    int unk414;             /* 0x414 */
    int unk418;             /* 0x418 */
    int dataSize;           /* 0x41C */
} IoctlPkt;

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

extern Iob *get_iob(int fd);
extern void sceFsInit(void);
extern int sceFsSifCallRpc(void *, int, int, void *, int, void *, int, int, int, int);
extern void func_003B2850(void *p, int size);

extern void SignalSema_3B3EF8(void);
extern int CreateSema(struct SemaParam *p);
extern int DeleteSema(int id);
extern int WaitSema(int id);
extern int SignalSema(int id);

extern IoctlPkt D_0077FFC0;
extern void *D_0077FF88;
extern volatile int D_003FAE58[32];    /* the async slot table: a semaphore id, or -1 when free */
extern int D_003FAED8;
extern char D_00780C50[];
extern char D_00460198[];

/* sceIoctl: req 1 reports whether any async slot is in use, 2 and 3 read the
 * last status word (32 or 64 bits); any other req goes to the IOP with up to
 * 0x400 bytes of arg and waits for the result. */
__attribute__((section(".text.sceIoctl")))
int sceIoctl(int fd, int req, void *arg)
{
    struct SemaParam sp;
    int result;
    Iob *p;
    int sid;
    int r;
    int i;
    int busy; /* 1: retail holds it in a saved register from the entry and compares req with it */

    IoctlPkt *q = &D_0077FFC0;

    p = get_iob(fd);
    busy = 1;
    func_003B3EC8(5);
    D_0077FF88 = arg;
    if (!D_003FAEDC)
        sceFsInit();
    if (!p || !p->f4) {
        SignalSema_3B3EF8();
        return -9;
    }
    q->unk414 = 0;
    q->unk418 = 0;
    switch (req) {
    case 1:
        WaitSema(D_003FAEEC);
        for (i = 0; i < 0x20; i++) {
            if (D_003FAE58[i] !=
                -busy) /* -1, a free slot; spelled through busy to keep retail's register */
                break;
        }
        if (i == 0x20)
            *(int *)D_0077FF88 = 0;
        else
            *(int *)D_0077FF88 = 1;
        SignalSema(D_003FAEEC);
        SignalSema_3B3EF8();
        return 0;
    case 2:
        *(int *)arg = *(int *)((unsigned int)(D_00780C50 + D_003FAED8 * 0x440) | 0x20000000);
        SignalSema_3B3EF8();
        return 0;
    case 3:
        *(long long *)arg =
            *(long long *)((unsigned int)(D_00780C50 + D_003FAED8 * 0x440) | 0x20000000);
        SignalSema_3B3EF8();
        return 0;
    default:
        q->fd = p->f0;
        q->req = req;
        if (arg == 0) {
            q->dataSize = 0;
        } else {
            q->dataSize = 0x400;
            q->data = *(IoctlData *)arg;
        }
        sp.maxCount = 1;
        sp.initCount = 0;
        sp.option = (unsigned int)D_00460198;
        sid = CreateSema(&sp);
        q->sema = sid;
        q->dst = &result;
        q->size = 4;
        func_003B2850(&D_0077FFC0, 0x420);
        r = sceFsSifCallRpc(D_007816C0, 5, 0, &D_0077FFC0, 0x420, D_00780C00, 4, 0, 0, 0);
        if (r < 0) {
            DeleteSema(sid);
            SignalSema_3B3EF8();
            return -11;
        }
        r = *(int *)((unsigned int)D_00780C00 | 0x20000000);
        SignalSema_3B3EF8();
        if (r == 0) {
            DeleteSema(sid);
            return -11;
        }
        WaitSema(sid);
        DeleteSema(sid);
        return result;
    }
}
