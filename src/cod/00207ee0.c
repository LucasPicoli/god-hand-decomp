/* sn-2.95.3-136 matched TU. */
#include "godhand/cDataManager.h"


/* sn-2.95.3-136 matched TU. */




/* What the offset word at off of the pack at address v points at. The integer sum gives retail's
 * operand order (0x207F3C); (void *): cDataManager_addPinnedData takes a pointer. */
#define PACK_DATA(v, off)  ((void *)(*(int *)((v) + (off)) + (v)))

__attribute__((section(".text.func_00207EE0")))
void func_00207EE0(void *a0) {
    char *s1 = (char *)a0;
    switch (*(int *)(s1 + 0x564)) {
    case 0x211: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x212, PACK_DATA(v, 0x2438));
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x3B8, PACK_DATA(w, 0x243C));
        }
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x3B9, PACK_DATA(w, 0x2440));
        }
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x3BA, PACK_DATA(w, 0x2444));
        }
        break;
    }
    case 0x279: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x27A, PACK_DATA(v, 0x1FA8));
    }
    /* fallthrough */
    case 0x252: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x253, PACK_DATA(v, 0x24DC));
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x103, PACK_DATA(w, 0x24E0));
        }
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x369, PACK_DATA(w, 0x24E4));
        }
        break;
    }
    case 0x264: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x263, PACK_DATA(v, 0x3264));
        break;
    }
    case 0x265: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x266, PACK_DATA(v, 0x3718));
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x37E, PACK_DATA(w, 0x371C));
        }
        break;
    }
    case 0x260: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x374, PACK_DATA(v, 0x3034));
        break;
    }
    case 0x256:
    case 0x27E: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x257, PACK_DATA(v, 0x2590));
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x259, PACK_DATA(w, 0x2594));
        }
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x27F, PACK_DATA(w, 0x2598));
        }
    }
    /* fallthrough */
    case 0x208: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x367, PACK_DATA(v, 0x1E64));
        break;
    }
    case 0x275:
    case 0x276: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x36A, PACK_DATA(v, 0x2260));
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x36B, PACK_DATA(w, 0x2264));
        }
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x373, PACK_DATA(w, 0x2268));
        }
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x36E, PACK_DATA(w, 0x226C));
        }
        break;
    }
    case 0x21E: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x36C, PACK_DATA(v, 0x1510));
        break;
    }
    case 0x225:
    case 0x24D: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x37D, PACK_DATA(v, 0x3C84));
        break;
    }
    case 0x213:
    case 0x217: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x36F, PACK_DATA(v, 0x2F08));
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x37A, PACK_DATA(w, 0x2F0C));
        }
        break;
    }
    case 0x22F: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x370, PACK_DATA(v, 0x1514));
        break;
    }
    case 0x21B: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x37F, PACK_DATA(v, 0x1500));
        break;
    }
    case 0x22D: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x37F, PACK_DATA(v, 0x1500));
        break;
    }
    case 0x209: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x42A, PACK_DATA(v, 0x3414));
        break;
    }
    case 0x21F: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x378, PACK_DATA(v, 0x3508));
        break;
    }
    case 0x26A: {
        int v = *(int *)(s1 + 0x304);
        cDataManager_addPinnedData(&D_005864E0, 0x26B, PACK_DATA(v, 0x3D28));
        {
            int w = *(int *)(s1 + 0x304);
            cDataManager_addPinnedData(&D_005864E0, 0x26C, PACK_DATA(w, 0x3D2C));
        }
        break;
    }
    default:
        break;
    }
}
