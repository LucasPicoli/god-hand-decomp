/* include/godhand/devPath.h - splitting "device:path" file names (CRI libadxe, src/cod/00330*.c).
 *
 * Both parts are copied into caller buffers, DEVPATH_MAX characters at most and a NUL after them.
 */
#ifndef GODHAND_DEVPATH_H
#define GODHAND_DEVPATH_H

#define DEVPATH_MAX   0x129     /* copy limit, without the NUL (0x330968, 0x330A0C) */
#define DEVPATH_SEP   ':'

extern unsigned int strlen(const char *s);
extern void toUpperStr(unsigned char *str);
/* Split path at its first ':' into dev, in capitals, and fname. */
extern void getDevName(char *dev, char *fname, const char *path);

#endif
