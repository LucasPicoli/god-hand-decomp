/* sn-2.95.3-136 matched TU. */
#include "godhand/cCoreSave.h"
#include "godhand/cArea.h"
#include "godhand/cEmManage.h"
#include "godhand/libio.h"
#include "godhand/cMessDrawFontCode.h"
#include "godhand/menuCtl.h"

extern void func_00381D60(void);

__attribute__((section(".text.func_00380E88")))
void func_00380E88(MenuCtl *ctl, MenuInfo *info, MenuList *list) {
    if (info->handle != 0) {
        func_00380EB0(ctl, info, list);
    }
}

__attribute__((section(".text.func_00381D38")))
void func_00381D38(int a0, int *a1) {
    if (*(int*)((char*)a1 + 0x20) != 0) {
        func_00381D60();
    }
}

extern int cArea_HitCheckQuad(cArea *self, float *pt);
extern int func_001F8550(cArea *self, float *pt);
/* Does the area contain the point? Picks the quad or circle test by area type. */
__attribute__((section(".text.cArea_HitCheck_1F83E8")))
int cArea_HitCheck_1F83E8(cArea *self, float *pt) {
    switch (self->type) {
    case CAREA_TYPE_QUAD:
        return cArea_HitCheckQuad(self, pt);
    case CAREA_TYPE_CIRCLE:
        return func_001F8550(self, pt);
    }
    return 0;
}

/* Put c in the put area, or hand it to __overflow when the area is full. */
__attribute__((section(".text._IO_putc")))
int _IO_putc(int c, struct _IO_FILE *fp) {
    char *p = fp->_IO_write_ptr;
    if (p < fp->_IO_write_end) {
        *p = c;
        fp->_IO_write_ptr = p + 1;
        return (unsigned char)c;
    }
    return func_0038C3F0(fp, (unsigned char)c);
}

__attribute__((section(".text.cCoreSave_getComboMax")))
int cCoreSave_getComboMax(cCoreSave *self, unsigned int set) {
    cCoreSaveData *data = self->data;
    if (data == 0) {
        return 0;
    }
    if (set >= CORESAVE_COMBO_SETS) {
        return 0;
    }
    return data->combo[set].max;
}

/* Bomb no of unk5AC, or 0 when no is out of range. */
__attribute__((section(".text.func_002948C8")))
cOmbb *func_002948C8(cEmManage *self, unsigned int no) {
    if (no >= COMBB_ROOM_NUM) {
        return 0;
    }
    return self->unk5AC[no];
}

__attribute__((section(".text.cMessage_getMessageAddr")))
unsigned short *cMessage_getMessageAddr(cMessage *self, unsigned short id) {
    int a0 = (int)self; /* the tables' addresses are ints here; cMessage has no member for them */
    unsigned int a1 = id;
    int v0;
    int v1;
    v0 = a1 >> 12;
    a1 = a1 & 0xFFF;
    a0 = a0 + v0 * 4;
    v1 = *(int *)a0;
    /* the cast: an entry's word 4 is its text's offset in the table */
    return (unsigned short *)(v1 + *(int *)(v1 + (a1 << 3) + 4));
}
