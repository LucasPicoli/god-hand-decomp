/* cygnus-2.96 matched TU. */
#include "godhand/criFs.h"
#include "godhand/criSjIf.h"

extern const char D_00454458[];
extern void Forward33B658_3389F8(void);
extern void Forward33B670_338A10(void);

__attribute__((section(".text.dvCiSeek")))
int dvCiSeek(DvCiHn *hn, int off, int whence)
{
    int pos, len;
    if (hn == 0) {
        func_00332808(hn, D_00454458);
        return 0;
    }
    if (whence == 0) hn->ofs = off;
    else if (whence == 2) hn->ofs = hn->fsct + off;
    else if (whence == 1) hn->ofs = hn->ofs + off;
    len = hn->fsct;
    pos = hn->ofs;
    hn->rdsct = 0;
    if (pos >= len) pos = len;
    if (pos < 0) pos = 0;
    hn->ofs = pos;
    return pos;
}

struct H2 { char pad[4]; SjObj *f4; };
struct E_332DD0 { signed char f0; signed char f1; char pad2[2]; struct H2 *f4; char f8[8]; };
struct SjxPkt { int n; char pad[0xC]; struct E_332DD0 e[1]; };

__attribute__((section(".text.sjx_rcvcbf")))
void sjx_rcvcbf(void *unused, struct SjxPkt *p)
{
    int i, n;
    if (p == 0) for (;;) ;
    n = p->n;
    Forward33B658_3389F8();
    for (i = 0; i < n; i++) {
        struct E_332DD0 *e = &p->e[i];
        if (e->f0 == 0) {
            SjObj *o = e->f4->f4;
            /* (SjChunk *): E_332DD0 keeps the chunk as bytes, at 0x8 */
            o->vt->putChunk(o, e->f1, (SjChunk *)e->f8);
        }
    }
    Forward33B670_338A10();
}
