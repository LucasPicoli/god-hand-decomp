/* sn-2.95.3-136 matched TU. */
#include "godhand/globals.h"

extern void GetOrInit_460D58_2B6528(void);
extern void SetField_0_4_8_31EEA8(void *a, void *b, void *c);

__attribute__((section(".text.func_00304ED0")))
int *func_00304ED0(void) {
    if (D_007865B8 == 0) {
        if (D_007865A8 == 0) {
            GetOrInit_460D58_2B6528();
            SetField_0_4_8_31EEA8(&D_007865A8, &D_0044FDB8, &D_00460D58);
        }
        SetField_0_4_8_31EEA8(&D_007865B8, &D_0044FDC8, &D_007865A8);
    }
    return &D_007865B8;
}
