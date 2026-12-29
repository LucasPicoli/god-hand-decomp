#include "godhand/cRecordIndex.h"

__attribute__((section(".text.func_002C9BB0")))
void func_002C9BB0(cRecordIndex *self, int index, unsigned char value)
{
    if (self->table)
        /* (signed char): setSkill takes it signed, the table's callers pass it unsigned */
        cCoreSave_setSkill(&D_00569B70, self->index[index], (signed char)value);
}

__attribute__((section(".text.func_002C9B78")))
void func_002C9B78(cRecordIndex *self, int skill, unsigned char value)
{
    if (self->table)
        /* (signed char): as above */
        cCoreSave_setSkill(&D_00569B70, skill, (signed char)value);
}

__attribute__((section(".text.func_002C9BF8")))
void func_002C9BF8(cRecordIndex *self, int index)
{
    if (self->table)
        cCoreSave_setSkill(&D_00569B70, self->index[index], -1);
}
