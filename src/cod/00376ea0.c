/* sn-2.95.3-136 matched TU. */

#include "godhand/SndReq.h"
#include "godhand/menuCtl.h"

/* sn-2.95.3-136 */





/* Runs every queued sound-channel request (a command or a start) and frees its slot. */
__attribute__((section(".text.SndReq_runQueued")))
void SndReq_runQueued(void)
{
    SndReq *r;
    int i;

    for (i = 0; i < SNDREQ_NUM; i++) {
        r = &D_0076E590[i];
        if (r->used != 0) {
            if (r->flags & SNDREQ_F_COMMAND) {
                rexeCmdExec(r);
            } else {
                rexeCtlOpen(r);
            }
            r->used = 0;
        }
    }
}

__attribute__((section(".text.MixChannel_isUniformC")))
int MixChannel_isUniformC(void *owner, MenuPage *mix) {
    unsigned char *level;
    int i;
    int next;

    for (i = 0; i < mix->aix.track; i = next) {
        level = mix->aix.mute;
        next = i + 1;
        if (i != mix->slot - 1) {
            if (level[next] != level[mix->slot]) {
                return 0;
            }
        }
    }
    return 1;
}

extern void func_0037A9C8(MenuActObj *ctx, MenuRowEnt *node);
extern void func_0037AAB0(MenuActObj *ctx, MenuRowEnt *node);
extern void func_0037AB00(MenuActObj *ctx, MenuRowEnt *node);

/* Rewrites the node's value cell through func_0037A8F8 (byte or halfword by type), then runs
 * the update chosen by ctx->kind. */
__attribute__((section(".text.StepNode_updateValue")))
void StepNode_updateValue(MenuActObj *ctx, MenuRowEnt *node)
{
    if (node->type == 0) {
        *(signed char *)node->val = func_0037A8F8(ctx, node, *(signed char *)node->val);
    }
    if (node->type == 1) {
        *(short *)node->val = func_0037A8F8(ctx, node, *(short *)node->val);
    }
    switch (ctx->kind) {
    case 0:
        func_0037A9C8(ctx, node);
        break;
    case 1:
        func_0037AAB0(ctx, node);
        break;
    case 2:
        func_0037AB00(ctx, node);
        break;
    }
}
