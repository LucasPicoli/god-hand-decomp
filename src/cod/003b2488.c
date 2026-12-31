/* ee-2.9-991111 matched TU. */

/* ee-2.9-991111 */
#include "godhand/gp.h"
#include "godhand/sif.h"

__attribute__((section(".text.sceSifAddCmdHandler")))
void sceSifAddCmdHandler(unsigned int fid, void *func, void *data)
{
    if (fid & 0x80000000) {
        D_0077E518.sys_cmd_handlers[fid & 0x7FFFFFFF].func = func;
        D_0077E518.sys_cmd_handlers[fid & 0x7FFFFFFF].data = data;
        D_0077E518.sys_cmd_handlers[fid & 0x7FFFFFFF].gp = GetGp();
    } else {
        D_0077E518.usr_cmd_handlers[fid].func = func;
        D_0077E518.usr_cmd_handlers[fid].data = data;
        D_0077E518.usr_cmd_handlers[fid].gp = GetGp();
    }
}
