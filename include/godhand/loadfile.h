/* include/godhand/loadfile.h - the request to the IOP's module loader and its reply. */
#ifndef GODHAND_LOADFILE_H
#define GODHAND_LOADFILE_H

typedef struct LoadReq {
    union {
        void *ptr;                      /* sent by _sceSifLoadModuleBuffer: the module */
        int size;                       /* sent by _sceSifLoadModule: bytes in args */
        int id;                         /* the reply */
    } u;                                /* 0x000 */
    int result;                         /* 0x004 the module's result; bytes in args when a buffer
                                         * is loaded */
    char name[0xFC];                    /* 0x008 */
    char args[0x1FC];                   /* 0x104 */
} LoadReq;

extern LoadReq D_00781980;

#endif
