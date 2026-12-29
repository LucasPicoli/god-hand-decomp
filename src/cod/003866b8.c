#include "godhand/fileBrowser.h"
#include "godhand/newlibStdlib.h"

extern char *func_003A93A8(char *, int);         /* strrchr */

__attribute__((section(".text.func_003866B8")))
int func_003866B8(FileBrowser *unused, const char *name, const char *ext)
{
    char *text;
    (void)unused;
    /* strrchr takes a char * */
    text = func_003A93A8((char *)name, '.');
    if (text == 0)
        return 0;
    return func_003A5678(text + 1, ext) == 0;
}
