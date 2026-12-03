/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cRecordIndex.h"
#include "godhand/criStm.h"

/* Records owned from the start get level 0 the first time they are seen. */
static __inline__ void cRecordIndex_grantInitial(cRecordIndex *self, int id)
{
    if (self->table[id].u.flags & 1) {
        if (cCoreSave_getSkill(&D_00569B70, id) == -1)
            cCoreSave_setSkill(&D_00569B70, id, 0);
    }
}

/* 1 when record id isn't owned from the start (flags bit 0 clear). List mode 1,
 * which the buy step rebuilds after func_002C9BB0 (0x16B72C), keeps only these.
 * A helper, not the flag test at its two calls: that is 18 words off. */
static __inline__ int cRecordIndex_isForSale(cRecordIndex *self, int id)
{
    return (self->table[id].u.flagByte & 1) == 0;
}

/* Rebuild the index of the skills list mode `mode` (0 to 16) shows and set limit to their count; modes 3 and 4
 * also copy the combos from and back to the save record. With no table loaded it only clears the index.
 * Mode 3 also gives level 2 to each record with no level whose stage is cleared (or that has no stage,
 * or any clear); mode 4 builds no index and resets every level-2 record to -1. */
__attribute__((section(".text.func_002C90A0")))
void func_002C90A0(cRecordIndex *self, unsigned char mode)
{
    unsigned int i;
    int num;

    num = 0;
    func_003A52F0(self->index, 0, RECORDINDEX_INDEX_NUM);
    if (self->table == 0)
        return;
    for (i = 0; i < self->count; i++) {
        switch (mode) {
        case 0:
            cRecordIndex_grantInitial(self, i);
            if (cCoreSave_getSkill(&D_00569B70, i) >= 0)
                self->index[num++] = i;
            break;
        case 1:
            cRecordIndex_grantInitial(self, i);
            if (func_002C97C8(self, i))
                break;
            if (!cRecordIndex_isForSale(self, i))
                break;
            if (cCoreSave_ckClearStage(&D_00569B70, self->table[i].stage) || cCoreSave_getClearNum(&D_00569B70)
                || self->table[i].stage == 0) {
                if (self->table[i].needSkill == -1)
                    self->index[num++] = i;
                else if (cCoreSave_getSkill(&D_00569B70, self->table[i].needSkill) != -1)
                    self->index[num++] = i;
            }
            break;
        case 2:
            cRecordIndex_grantInitial(self, i);
            if (func_002C97C8(self, i))
                break;
            if (!cRecordIndex_isForSale(self, i) && cCoreSave_getSkill(&D_00569B70, i) != -1)
                break;
            if (cCoreSave_getSkill(&D_00569B70, i) == 1 || cCoreSave_getSkill(&D_00569B70, i) == 0)
                self->index[num++] = i;
            break;
        case 3:
            cRecordIndex_grantInitial(self, i);
            if (func_002C97C8(self, i))
                break;
            if (cCoreSave_ckClearStage(&D_00569B70, self->table[i].stage)
                || self->table[i].stage == 0 || cCoreSave_getClearNum(&D_00569B70)) {
                if (cCoreSave_getSkill(&D_00569B70, i) == -1)
                    cCoreSave_setSkill(&D_00569B70, i, 2);
            }
            if (cCoreSave_getSkill(&D_00569B70, i) >= 0)
                self->index[num++] = i;
            break;
        case 4:
            cRecordIndex_grantInitial(self, i);
            if (cCoreSave_getSkill(&D_00569B70, i) == 2)
                cCoreSave_setSkill(&D_00569B70, i, -1);
            break;
        case 5:
            func_002C9818(self, i, &num, 2, 1);
            break;
        case 6:
            func_002C9818(self, i, &num, 2, 0);
            break;
        case 7:
            func_002C9818(self, i, &num, 0x8, 1);
            break;
        case 8:
            func_002C9818(self, i, &num, 0x10, 1);
            break;
        case 9:
            func_002C9818(self, i, &num, 0x20, 1);
            break;
        case 10:
            func_002C9818(self, i, &num, 0x40, 1);
            break;
        case 11:
            func_002C9818(self, i, &num, 0x80, 1);
            break;
        case 12:
            func_002C9818(self, i, &num, 0x100, 1);
            break;
        case 13:
            func_002C9818(self, i, &num, 0x200, 1);
            break;
        case 14:
            func_002C9818(self, i, &num, 0x400, 1);
            break;
        case 15:
            func_002C9818(self, i, &num, 0x800, 1);
            break;
        case 16:
            func_002C9818(self, i, &num, 0x1000, 1);
            break;
        }
    }
    /* Retail copies the combos inline, with no call, as __builtin_memcpy does;
     * criStm.h's memcpy (func_003A5148) would be a call. */
    switch (mode) {
    case 3:
        __builtin_memcpy(self->combo, D_00569B70.data->combo, sizeof(self->combo));
        break;
    case 4:
        __builtin_memcpy(D_00569B70.data->combo, self->combo, sizeof(self->combo));
        break;
    }
    self->limit = num;
}
