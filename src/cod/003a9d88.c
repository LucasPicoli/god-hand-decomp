/* sn-2.95.3-136 matched TU. */

#include "godhand/newlibStdio.h"

__attribute__((section(".text.vfprintf")))
int vfprintf(FILE *fp, const char *fmt, va_list ap) {
    const char *p = fmt;
    if (*fmt != 0) {
        do {
            if (*p == 0x25) {
                if (p[1] != 0) {
                    p++;
                    while (*p < 0x41 && p[1] != 0) {
                        p++;
                    }
                    switch ((char)((unsigned char)*p - 0x45)) {
                    case 0:
                    case 2:
                    case 7:
                    case 32:
                    case 33:
                    case 34:
                        return _vfprintf_r(fp->_data, fp, fmt, ap);
                    default:
                        break;
                    }
                }
            }
            p++;
        } while (*p != 0);
    }
    return _vfiprintf_r(fp->_data, fp, fmt, ap);
}
