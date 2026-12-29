/* ee-2.9-991111: frame_init, libgcc frame.c frame_init: counts the object's FDEs, sorts them
 * into a single array and records the covered pc range. */

#include "godhand/ehFrameSort.h"
#include "godhand/newlibMalloc.h"

extern unsigned int count_fdes(fde *f);
extern void add_fdes(fde *f, fde_accumulator *accu, void **beg_ptr, void **end_ptr);
extern fde **end_fde_sort(fde_accumulator *accu, unsigned int count);

static inline void start_fde_sort(fde_accumulator *accu, unsigned int count)
{
    accu->linear.array = (fde **)func_003A7C70(sizeof(fde *) * count);
    accu->erratic.array = (fde **)func_003A7C70(sizeof(fde *) * count);
    accu->linear.count = 0;
    accu->erratic.count = 0;
}

__attribute__((section(".text.frame_init")))
void frame_init(struct object *ob)
{
    unsigned int count;
    fde_accumulator accu;
    void *pc_begin, *pc_end;

    if (ob->fde_array) {
        fde **p = ob->fde_array;
        for (count = 0; *p; ++p)
            count += count_fdes(*p);
    } else
        count = count_fdes(ob->fde_begin);

    ob->count = count;

    start_fde_sort(&accu, count);
    pc_begin = (void *)(unsigned int)-1;
    pc_end = 0;

    if (ob->fde_array) {
        fde **p = ob->fde_array;
        for (; *p; ++p)
            add_fdes(*p, &accu, &pc_begin, &pc_end);
    } else
        add_fdes(ob->fde_begin, &accu, &pc_begin, &pc_end);

    ob->fde_array = end_fde_sort(&accu, count);
    ob->pc_begin = pc_begin;
    ob->pc_end = pc_end;
}
