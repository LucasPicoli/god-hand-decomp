/* cygnus-2.96 matched TU. Kept out of 000000.c: in that unit, with the
 * pl00.h and cEmManage.h declarations, cc1 picks a different instruction
 * order for this function when the tree builds from a short path, and the
 * function grows from retail's 0x18 bytes to 0x1C. */
#include "godhand/adxf.h"

/* The address 0x10 bytes into partition table record index (D_003EB308[index]). */
__attribute__((section(".text.Obj0000_Get_D_003EB308_Plus10_By_Index_324808")))
int Obj0000_Get_D_003EB308_Plus10_By_Index_324808(int index) {
    return (int)D_003EB308[index]->fname; /* (int): the address is returned as an int */
}
