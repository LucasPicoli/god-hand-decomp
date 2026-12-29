/* ee-2.9-991111 matched TU. */

#include "godhand/eh.h"
#include "godhand/newlibMalloc.h"
#include "godhand/criStm.h"

__attribute__((section(".text.new_eh_context")))
void *new_eh_context(void) {
    /* malloc */
    struct eh_full_context *ehfc =
        func_003A7C70(sizeof(struct eh_full_context));
    if (!ehfc)
        __terminate();
    func_003A52F0(ehfc, 0, sizeof *ehfc);
    ehfc->c.dynamic_handler_chain = ehfc->top_elt;
    return ehfc;
}
