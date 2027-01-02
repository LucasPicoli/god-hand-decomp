/* cygnus-2.96 matched TU. */

typedef struct Obj_35D800 { int stat; } Obj_35D800;

__attribute__((section(".text.isEffectiveObj")))
int isEffectiveObj(Obj_35D800 *o)
{
    int lo;
    int r;

    lo = (o->stat < -1);
    do { } while (0);
    r = (o->stat < 2);
    if (r) {
        r = 0;
        if (lo == 0) goto out;
    }
    r = 1;
out:
    return r;
}
