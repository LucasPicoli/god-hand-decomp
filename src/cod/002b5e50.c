/* cygnus-2.96 matched TU. */
#include "godhand/CustomIDWork.h"
#include "godhand/criAix.h"
#include "godhand/criSj.h"

extern void Obj3290_Tramp_0033E6A8_9070(void *);
extern void func_00328488(void *, void *);
extern void Obj3290_Tramp_0033E6B0_9088(void);
extern void NoOp_33E6A8(void *);
extern void adxt_Pause(void *, void *);
extern void NoOp_33E6B0(void);
extern void func_003A57C4(void *, void *);
extern void func_003A53A8(void *, void *);
extern void Forward33B790_340AE8(void *);

__attribute__((section(".text.func_002B5E50")))
int func_002B5E50(void *a0) {
    return *(int *)((char *)a0 + 4);
}

__attribute__((section(".text.func_00373A50")))
int func_00373A50(void *a0) {
    return *(int *)((char *)a0 + 0x48);
}

/* Stops the colour animation and restores the resting colour. */
__attribute__((section(".text.CustomIDWork_ResetColorAnim")))
void CustomIDWork_ResetColorAnim(CustomIDWork *self) {
    CustomIDObj *obj;
    COL rest;

    obj = self->obj;
    if (obj == 0) {
        return;
    }
    rest = self->restColor;
    self->colorFlags = 0;
    obj->color = rest;
}

__attribute__((section(".text.ADXSTM_SetEos")))
void ADXSTM_SetEos(void *a0, void *a1) {
    Obj3290_Tramp_0033E6A8_9070(a0);
    func_00328488(a0, a1);
    Obj3290_Tramp_0033E6B0_9088();
}

__attribute__((section(".text.func_0032B300")))
void func_0032B300(void *a0, void *a1) {
    NoOp_33E6A8(a0);
    adxt_Pause(a0, a1);
    NoOp_33E6B0();
}

__attribute__((section(".text.func_0033A048")))
void func_0033A048(void *a0, void *a1) {
    char buf[0x40];
    func_003A57C4(buf, a0);
    func_003A53A8(buf, a1);
    Forward33B790_340AE8(buf);
}

extern char D_00455BD8[];
extern char D_00455C08[];
extern char D_00455C88[];
extern char D_00455C98[];
extern char D_00455CA8[];
extern char D_00455CB8[];
extern char D_00455CC8[];
extern char D_00455CD8[];
extern char D_00455CE8[];
extern char D_00455CF8[];

/* Totals the bytes in a lane's chunks. Returns 0 on a null or unused joint, which it reports, and
 * on a bad lane, which goes to the error callback. func_0033A048 has to be defined above: with
 * it only declared, 1 word differs (0x33A63C). */
__attribute__((section(".text.sjuni_GetNumData")))
int sjuni_GetNumData(SjUni *sj, int id) {
    SjUniChunk *n;
    int sum;

    if (sj == 0) {
        func_0033A048(D_00455C88, D_00455BD8);
        return 0;
    }
    if (sj->used == 0) {
        func_0033A048(D_00455C98, D_00455C08);
        return 0;
    }
    if (id < 0 || id >= 4) {
        if (sj->err != 0) {
            sj->err(sj->errObj, -3);
        }
        return 0;
    }
    sum = 0;
    for (n = sj->list[id]; n != 0; n = n->next) {
        sum += n->ck.len;
    }
    return sum;
}

/* Takes up to len bytes from the front of a lane into ck. A first chunk that fits is taken whole
 * and its node freed; a longer one is split when mode is 1. Otherwise, and on an empty or bad lane,
 * ck comes back empty; a bad lane also goes to the error callback. A null or unused joint is
 * reported and leaves ck alone. func_0033A048 has to be defined above: with it only declared,
 * 1 word differs (0x33A76C). */
__attribute__((section(".text.sjuni_GetChunk")))
void sjuni_GetChunk(SjUni *sj, int id, int len, SjChunk *ck) {
    SjUniChunk *n;
    SjChunk head;
    SjChunk tail;

    if (sj == 0) {
        func_0033A048(D_00455CA8, D_00455BD8);
        return;
    }
    if (sj->used == 0) {
        func_0033A048(D_00455CB8, D_00455C08);
        return;
    }
    if (id < 0 || id >= 4) {
        if (sj->err != 0) {
            sj->err(sj->errObj, -3);
        }
    } else {
        n = sj->list[id];
        if (n != 0) {
            head = n->ck;
            if (len >= head.len) {
                *ck = head;
                sj->list[id] = n->next;
                n->next = sj->free;
                sj->free = n;
                return;
            }
            if (sj->mode == 1) {
                SJ_SplitChunk(&head, len, &head, &tail);
                *ck = head;
                n->ck = tail;
                return;
            }
        }
    }
    ck->data = 0;
    ck->len = 0;
}

/* Adds ck at the end of a lane. When mode is 1 and ck starts where the last chunk ends, that chunk
 * grows instead. An empty ck is ignored; a null or unused joint is reported; a bad lane, or no free
 * node, goes to the error callback. The callback is called in two places: with one shared exit, 18
 * words differ. func_0033A048 has to be defined above: with it only declared, 1 word differs
 * (0x33A8FC). */
__attribute__((section(".text.sjuni_PutChunk")))
void sjuni_PutChunk(SjUni *sj, int id, SjChunk *ck) {
    SjUniChunk **pp;
    SjUniChunk *n;

    if (sj == 0) {
        func_0033A048(D_00455CC8, D_00455BD8);
        return;
    }
    if (sj->used == 0) {
        func_0033A048(D_00455CD8, D_00455C08);
        return;
    }
    if (id < 0 || id >= 4) {
        if (sj->err != 0) {
            sj->err(sj->errObj, -3);
        }
        return;
    }
    if (ck->len <= 0 || ck->data == 0) {
        return;
    }
    pp = &sj->list[id];
    n = 0;
    while (*pp != 0) {
        n = *pp;
        pp = &n->next;
    }
    if (sj->mode == 1 && n != 0 && n->ck.data + n->ck.len == ck->data) {
        n->ck.len += ck->len;
        return;
    }
    n = sj->free;
    if (n == 0) {
        if (sj->err != 0) {
            sj->err(sj->errObj, -3);
        }
        return;
    }
    n->ck = *ck;
    sj->free = n->next;
    n->next = 0;
    *pp = n;
}

/* Puts ck back at the front of a lane. When mode is 1 and ck ends where the first chunk starts,
 * that chunk grows instead. An empty ck is ignored; a null or unused joint is reported; a bad lane,
 * or no free node, goes to the error callback. The callback is called in two places: with one
 * shared exit, 71 for 72 instructions. func_0033A048 has to be defined above: with it only
 * declared, 1 word differs (0x33AA7C). */
__attribute__((section(".text.sjuni_UngetChunk")))
void sjuni_UngetChunk(SjUni *sj, int id, SjChunk *ck) {
    SjUniChunk *n;

    if (sj == 0) {
        func_0033A048(D_00455CE8, D_00455BD8);
        return;
    }
    if (sj->used == 0) {
        func_0033A048(D_00455CF8, D_00455C08);
        return;
    }
    if (id < 0 || id >= 4) {
        if (sj->err != 0) {
            sj->err(sj->errObj, -3);
        }
        return;
    }
    if (ck->len <= 0 || ck->data == 0) {
        return;
    }
    n = sj->list[id];
    if (sj->mode == 1 && n != 0 && ck->data + ck->len == n->ck.data) {
        n->ck.data = ck->data;
        n->ck.len += ck->len;
        return;
    }
    n = sj->free;
    if (n == 0) {
        if (sj->err != 0) {
            sj->err(sj->errObj, -3);
        }
        return;
    }
    n->ck = *ck;
    sj->free = n->next;
    n->next = 0;    /* retail stores this too (0x33AB4C); without it, 71 for 72 */
    n->next = sj->list[id];
    sj->list[id] = n;
}
