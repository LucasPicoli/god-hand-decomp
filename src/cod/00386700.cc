/* sn-2.95.3-136 matched TU. */
/* 0x386700, 1604 bytes, file browser: reads one host directory and appends its folders other than
 * "." and ".." (no extension given) or its files with that extension. Returns 0, or 1 with status
 * set when the directory can't be opened or read; a failed read leaves it open (the only sceDclose
 * is at 0x386C4C). */
#include "godhand/fileBrowser.h"
#include "godhand/sceDir.h"

extern "C" {
#include "godhand/newlibStdio.h"
#include "godhand/newlibStdlib.h"

__attribute__((section(".text.func_00386700")))
int func_00386700(FileBrowser *self, const char *path, const char *ext)
{
    FileEntry entry;
    BasicString dir(D_0045D020);
    int fd;
    int r;
    sce_dirent ent;

    self->status = 0;
    dir += path;
    fd = sceDopen(dir.c_str());
    if (fd < 0) {
        func_003A6A20(D_0045D028, dir.c_str());
        self->status = 1;
        return 1;
    }
    while ((r = func_003B5520(fd, &ent)) != 0) {
        unsigned char isDir;

        if (r < 0) {
            func_003A6A20(D_0045D048, dir.c_str());
            self->status = 2;
            return 1;
        }
        if (ext == 0) {
            if (!(ent.d_stat.st_mode & FIO_S_IFDIR))
                continue;
            if (func_003A5678(ent.d_name, D_0045D068) == 0
                || func_003A5678(ent.d_name, D_0045D000) == 0)
                continue;
            isDir = 1;
        } else {
            if (ent.d_stat.st_mode & FIO_S_IFDIR)
                continue;
            if (!func_003866B8(self, ent.d_name, ext))
                continue;
            isDir = 0;
        }
        entry.name = ent.d_name;
        entry.isDir = isDir;
        self->entries.push_back(entry);
    }
    func_003B53B8(fd);
    return 0;
}
}
