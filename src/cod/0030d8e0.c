/* sn-2.95.3-136 matched TU. */
#include "godhand/cDvd.h"
#include "godhand/globals.h"

extern void FileNameFromObjId(char *buf, int id);
extern int GetBuiltPackedAddr_1FFA28(void *a0, char *a1);
extern char D_00580D40[];

/* sn-2.95.3-136 candidate. */

__attribute__((section(".text.func_0030D8E0")))
void func_0030D8E0(int objid)
{
    char buf[0x10];
    int id2;
    int r;

    id2 = 0x101;
    switch (objid) {
    case 0x109:
        id2 = 0x10A;
        break;
    case 0x105:
    case 0x10F:
        id2 = 0x106;
        break;
    case 0x107:
    case 0x110:
        id2 = 0x108;
        break;
    case 0x10E:
    case 0x111:
        id2 = 0x112;
        break;
    case 0x100:
    default:
        break;
    }

    FileNameFromObjId(buf, objid);
    GetBuiltPackedAddr_1FFA28(D_00580D40, buf);
    /* (unsigned int): cDvd_ReadToBuffer takes the address as a number */
    r = cDvd_ReadToBuffer(&D_00583F20, buf, (unsigned int)D_00752C38[0], 0, 0, 0, 0);
    cDvd_CheckWaitFrame(&D_00583F20, r);
    FileNameFromObjId(buf, id2);
    GetBuiltPackedAddr_1FFA28(D_00580D40, buf);
    /* (unsigned int): as above */
    cDvd_ReadToBuffer(&D_00583F20, buf, (unsigned int)D_00752C38[1], r, 0, 0, 0);
    cDvd_CheckWaitFrame(&D_00583F20, r);
}
