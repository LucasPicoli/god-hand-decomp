/* sn-2.95.3-136 matched TU. */
#include "godhand/cDataManager.h"
#include "godhand/cEm00.h"


/* sn-2.95.3-136 matched TU. */





/* What the offset word at off of the pack at address v points at. The integer sum gives retail's
 * operand order (0x28CF30); (void *): cDataManager_addPinnedData takes a pointer. */
#define PACK_DATA(v, off)  ((void *)(*(int *)((v) + (off)) + (v)))

__attribute__((section(".text.func_0028CED8")))
void func_0028CED8(void *a0) {
    char *s1 = (char *)a0;
    switch (*(int *)(s1 + 0x564)) {
    case 0x279: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x27A, PACK_DATA(v, 0x6C));
    }
    /* fallthrough */
    case 0x252: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x253, PACK_DATA(v, 0x5C));
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x369, PACK_DATA(w, 0x60));
        }
        break;
    }
    case 0x256: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x257, PACK_DATA(v, 0x58));
        break;
    }
    case 0x21E: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x36C, PACK_DATA(v, 0x70));
        break;
    }
    case 0x213:
    case 0x217: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x36F, PACK_DATA(v, 0x64));
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x37A, PACK_DATA(w, 0x64));
        }
        break;
    }
    case 0x22F: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x370, PACK_DATA(v, 0x74));
        break;
    }
    case 0x21B: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x37F, PACK_DATA(v, 0x78));
        break;
    }
    case 0x22D: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x37F, PACK_DATA(v, 0x78));
        break;
    }
    case 0x208:
    case 0x20A:
    case 0x20C:
    case 0x20E:
    case 0x210:
    case 0x215:
    default:
        break;
    }
}
