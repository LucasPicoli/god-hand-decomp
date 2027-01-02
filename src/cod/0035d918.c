/* cygnus-2.96 matched TU. */

typedef struct Obj_35D918 { int f0; void *tbl; } Obj_35D918;
extern int isEffectiveVer(Obj_35D918 *o);
extern void *searchStmId(void *tbl, int id);
__attribute__((section(".text.SFH_IsExistStmId")))
int SFH_IsExistStmId(Obj_35D918 *o, unsigned char id, int *out)
{
    void *tbl;

    tbl = o->tbl;
    *out = 0;
    if (isEffectiveVer(o) == 0) return 0;
    if (searchStmId(tbl, id) != 0) *out = 1;
    else *out = 0;
    return 1;
}
