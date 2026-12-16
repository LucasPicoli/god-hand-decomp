/* sn-2.95.3-136 matched TU. */
#include "godhand/cSnd.h"
#include "godhand/cTaskManager.h"
#include "godhand/cTaskWork.h"

/* Finds the voice that holds this sound-driver handle. */
__attribute__((section(".text.cSnd_FindVoiceByHandle")))
cSndSeVoice *cSnd_FindVoiceByHandle(cSnd *self, int handle) {
    cSndSeVoice *v = self->voiceHead;
    if (v != 0) {
        do {
            if (v->handle == handle) return v;
            v = v->next;
        } while (v != 0);
    }
    return 0;
}

/* Copy the running task's attr into record index's attr; nothing when no
 * task runs or index is TASKMGR_NONE. */
__attribute__((section(".text.func_002D5440")))
void func_002D5440(cTaskManager *self, int index) {
    cTaskWork *cur = self->cur;
    if (cur == 0) return;
    if (index == TASKMGR_NONE) return;
    /* (cTaskWork *): works is the record array as bytes */
    ((cTaskWork *)(self->works + index * TASKMGR_WORK_SIZE))->attr = cur->attr;
}

__attribute__((section(".text.func_003057A0")))
void func_003057A0(void *a0) {
    unsigned int i;
    for (i = 0; i < 0x40; i++) {
        *(int*)a0 = 5;
        *(int*)((char*)a0 + 4) = 0;
        *(int*)((char*)a0 + 8) = 0;
        *(int*)((char*)a0 + 0xC) = 0;
        a0 = (char*)a0 + 0x10;
    }
}
