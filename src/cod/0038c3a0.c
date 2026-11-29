/* ee-2.9-991111 matched TU. */
#include "godhand/newlibMalloc.h"

extern void _IO_switch_to_main_get_area(int *fp);

__attribute__((section(".text._IO_free_backup_area")))
void _IO_free_backup_area(int *fp) {
    if (fp[0] & 0x100) {
        _IO_switch_to_main_get_area(fp);
    }
    UpdateGlobalPtrWithParam_3A7CC0((void *)fp[9]);
    fp[9] = 0;
    fp[11] = 0;
    fp[10] = 0;
}
