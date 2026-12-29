/* include/godhand/fileBrowser.h - the file browser's state and its libstdc++ instances. */
#ifndef GODHAND_FILEBROWSER_H
#define GODHAND_FILEBROWSER_H

#ifdef __cplusplus
#include "godhand/stlString.h"
#else
#include "godhand/StdString.h"
/* C view of stlString.h's BasicString: the character pointer. */
typedef StdString BasicString;
#endif

/* One row of the browser (0x8 bytes). */
typedef struct FileEntry {
    BasicString name;              /* 0x0 */
    unsigned char isDir;        /* 0x4 */
} FileEntry;

#ifdef __cplusplus
/* The vectors of stlString.h. */
typedef Vector<BasicString> StringVector;
typedef Vector<FileEntry> FileEntryVector;
#else
/* C views of stlString.h's Vector. */
typedef struct StringVector {
    BasicString *start;
    BasicString *finish;
    BasicString *end_of_storage;
} StringVector;
typedef struct FileEntryVector {
    FileEntry *start;
    FileEntry *finish;
    FileEntry *end_of_storage;
} FileEntryVector;
#endif

/* The browser's state (0x24 bytes, allocated at 0x37DB44). */
typedef struct FileBrowser {
    BasicString path;           /* 0x00 */
    BasicString prevPath;       /* 0x04  path as it was before 0x3863B8 or 0x386520 changed it */
    StringVector exts;          /* 0x08 */
    FileEntryVector entries;    /* 0x14 */
    unsigned char status;       /* 0x20  1 open failed, 2 read failed (func_00386700) */
} FileBrowser;

typedef char FileBrowser_size_check[sizeof(FileBrowser) == 0x24 ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif

/* Construct the browser on path; it lists the files with the count extensions in exts. */
FileBrowser *func_00385A68(FileBrowser *self, const char *path, unsigned char count,
                           char **exts);
/* Rebuild the entry list for the current path. Returns 1 when a directory read fails, else 0. */
int func_00385E98(FileBrowser *self);
/* Append the path's folders (ext 0) or its files with that extension. Returns 0, or 1 with
 * status set when the directory can't be opened or read. */
int func_00386700(FileBrowser *self, const char *path, const char *ext);
/* Go to the parent folder, or into the folder name; prevPath keeps the path before it. */
void func_003863B8(FileBrowser *self);
void func_00386520(FileBrowser *self, const char *name);
/* 1 when what follows name's last '.' is ext. */
int func_003866B8(FileBrowser *unused, const char *name, const char *ext);
/* __uninitialized_copy_aux for vector<string> and vector<FileEntry>: copy-construct first..last
 * at result and return the end. The last argument is the __false_type tag, not read. */
BasicString *func_003BB468(BasicString *first, BasicString *last, BasicString *result,
                          int falseType);
FileEntry *func_003BB980(FileEntry *first, FileEntry *last, FileEntry *result,
                        int falseType);

#ifdef __cplusplus
}

/* vector<string>::_M_insert_aux and vector<FileEntry>::_M_insert_aux */
extern "C" void func_003BB4F0(Vector<BasicString> *self, BasicString *position,
                              const BasicString &x);
extern "C" void func_003BBA10(Vector<FileEntry> *self, FileEntry *position, const FileEntry &x);

static inline void vector_insert_aux(Vector<BasicString> *v, BasicString *pos,
                                     const BasicString &x)
{
    func_003BB4F0(v, pos, x);
}
static inline void vector_insert_aux(Vector<FileEntry> *v, FileEntry *pos, const FileEntry &x)
{
    func_003BBA10(v, pos, x);
}
static inline BasicString *uninitialized_copy_aux(BasicString *first, BasicString *last,
                                                  BasicString *result, FalseType)
{
    return func_003BB468(first, last, result, 0);
}
static inline FileEntry *uninitialized_copy_aux(FileEntry *first, FileEntry *last,
                                                FileEntry *result, FalseType)
{
    return func_003BB980(first, last, result, 0);
}
#endif

#endif
