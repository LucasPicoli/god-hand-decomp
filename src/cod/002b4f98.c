/* sn-2.95.3-136 matched TU. */
#include "godhand/sideCounter.h"
#include "godhand/cSceAtManager.h"
#include "godhand/criStm.h"
#include "godhand/cRecordIndex.h"
#include "godhand/globals.h"
#include "godhand/cMovie.h"

/* The track playing handle: 0 when handle is 0, or when no player slot holds it. */
__attribute__((section(".text.func_002B4F98")))
cMovieTrack *func_002B4F98(cMovie *self, unsigned int handle) {
    int i;
    if (handle == 0) return 0;
    for (i = 0; i < MOVIE_TRACK_NUM; i++) {
        if (self->player[i] == handle) return &self->track[i];
    }
    return 0;
}

/* The unit after e in the tagged list, or 0 at the end. self is unused. */
__attribute__((section(".text.cSceAtManager_getNextUnit")))
cSceAtUnit *cSceAtManager_getNextUnit(cSceAtManager *self, cSceAtUnit *e) {
    unsigned int x = e->link;
    while (x != SCEAT_LIST_END) {
        cSceAtUnit *u = (cSceAtUnit *)(x & SCEAT_LINK_ADDR);
        if ((x & SCEAT_LINK_UNIT) != 0) return u;
        x = u->link;
    }
    return 0;
}

__attribute__((section(".text.func_002C97C8")))
int func_002C97C8(cRecordIndex *self, int id) {
    switch (id) {
    case 0x1A:
    case 0x20:
    case 0x5C:
    case 0x5D:
        return 1;
    }
    return 0;
}

__attribute__((section(".text.func_002D05D8")))
int func_002D05D8(void *a0, int idx, void *out) {
    char *p = (char *)a0;
    char *e;
    if (*(char **)(p + 0x30) == 0) return 0;
    e = *(char **)(*(char **)(p + 0x30));
    e += idx * 8;
    if (*(int *)(e + 4) == 0) return 0;
    *(int *)out = *(int *)(e + 4);
    return *(int *)(*(char **)(p + 0x30) + 8) + *(int *)e * 0xC;
}

__attribute__((section(".text.PS2RNA_SetStmType")))
void PS2RNA_SetStmType(void *a0, int v) {
    char *p = (char *)a0;
    if (D_003E0710 == 1 && D_003E0708 <= 0) return;
    if (*(signed char *)(p + 0x54) == v) return;
    if (D_003E0738 != 0 || v != 1) *(signed char *)(p + 0x54) = v;
}

__attribute__((section(".text.cScrArray_move")))
void cScrArray_move(SideCounter *self) {
    int n = self->cnt;
    int i;
    if (n <= 0) return;
    if (self->on != 0) {
        i = self->unkC + 1;
        self->unkC = i;
        if (i < n) return;
        self->unkC = 0;
    } else {
        i = self->unkC - 1;
        self->unkC = i;
        if (i >= 0) return;
        self->unkC = 0;
    }
    self->cnt = 0;
}
