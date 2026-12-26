/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"

extern int sceOpen(const char *path, int flag);
extern int func_003B4868(int fd, void *buf, int nbyte); /* sceRead  */
extern int func_003B44B0(int fd);                       /* sceClose */
extern int atoi(const char *s);

__attribute__((section(".text.checkModelVersion")))
int checkModelVersion(void)
{
    char buf[256];
    char *p;
    int fd;
    int i;

    fd = sceOpen(D_0045DF50, 1);
    if (fd < 0) {
        return -1;
    }
    for (i = 0, p = buf; (unsigned int)i < 256; p++, i++) {
        func_003B4868(fd, p, 1);
        if (*p == 0) {
            break;
        }
    }
    func_003B44B0(fd);
    return atoi(&buf[i - 9]) > 0x1315670;
}
