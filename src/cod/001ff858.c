/* sn-2.95.3-136 matched TU. */
#include "godhand/criStm.h"
#include "godhand/newlibString.h"
#include "godhand/newlibStdlib.h"
#include "godhand/pathTable.h"

/* Lower-case a copy of "Release" into alias, mount _DATA.AFS, read GodHand.fst, turn its two
 * header offsets, each node's name offset and each directory's child offset into pointers, and
 * return 1. root is not read. */
__attribute__((section(".text.func_001FF858")))
int func_001FF858(PathTable *self, char *root)
{
    PathHead head;
    PathNode *n;
    char *src;
    int i;

    func_003A52F0(self->alias, 0, sizeof(self->alias));
    memcpy(self->alias, D_0042C6B0, 8);
    for (i = 0;; i++) {
        src = self->alias; /* set again on every pass (0x1FF8E8); without it 43 words
                            * differ (of 87) */
        /* written with +: as self->alias[i], 89 for 87 instructions */
        if (*(self->alias + i) == 0)
            break;
        self->alias[i] = ctype_tolower(src[i]);
    }
    i = 0; /* ahead of the calls (0x1FF8FC); in the last loop's head 86 for 87 instructions */
    LoadAndWaitReady_1FFBF0(self, D_0042C6B8);
    self->names = AllocSlotEntry_1FFC60(self, D_0042C6C8);
    func_003A5148(&head, self->names, sizeof(head));
    self->root = (PathNode *)(self->names + head.nodesOfs);
    self->names = self->names + head.namesOfs;
    n = self->root;
    for (; i < self->count; i++) {
        if (n->type == PATHNODE_DIR && n->child != 0)
            n->child = (PathNode *)((int)n->child + (int)self->root); /* offset from the nodes */
        n->name += (int)self->names;                                  /* offset from the names */
        n++;
    }
    return 1;
}
