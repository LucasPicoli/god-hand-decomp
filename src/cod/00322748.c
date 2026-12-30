/* ee-2.9-991111 matched TU. */

#include "godhand/ehFrameSort.h"

#define MPSLIST_NONE  0xFFFFFFFFu   /* "no index" in the stack links */

/* The record array of a list. */
static __inline__ fde **fde_vector_items(fde_vector *l)
{
    return l->array;
}

/* The sort key, pc_begin, compared as signed. */
#define KEY(p) ((saddr)(p)->pc_begin)

/* Walk the list once with a stack of indices. Each record that sorts below the one on top of the stack
 * is popped to the end of out and cleared in the list; then the cleared slots are squeezed out. */
__attribute__((section(".text.fde_split")))
void fde_split(fde_vector *list, fde_vector *out)
{
    unsigned int n = list->count;
    unsigned int links[n];
    unsigned int top = MPSLIST_NONE;
    unsigned int i;
    unsigned int cur;   /* the stack walk index, then the squeeze write index */

    for (i = 0; i < n; i++) {
        cur = top;
        while (cur != MPSLIST_NONE
               && KEY(fde_vector_items(list)[i]) - KEY(list->array[cur]) < 0) {
            out->array[out->count++] = list->array[cur];
            list->array[cur] = 0;
            cur = links[cur];
        }
        top = i;
        links[i] = cur;
    }
    cur = 0;
    for (i = 0; i < n; i++) {
        if (list->array[i] != 0) {
            list->array[cur++] = list->array[i];
        }
    }
    list->count = cur;
}
