#include "godhand/ac3Hdr.h"
#include "godhand/cObj.h"
#define COBJBASE_NO_TYPEDEF
#include "godhand/cObjBase.h"
#include "godhand/objFactory.h"
#include "godhand/globals.h"
#include "godhand/newlibStdio.h"
#include "godhand/newlibStdlib.h"
#include "godhand/timerCounter.h"
#include "godhand/seqNode.h"

/* sn-2.95.3-136 matched TU. */

extern void flush__7ostream(void *a0);
extern void __as__22_IO_ostream_withassignR7ostream(void *a0, void *a1);
extern void __as__22_IO_istream_withassignR7istream(void *a0, void *a1);
extern cVtEnt D_003BAFE0[];
extern void __builtin_delete(void);
extern void func_001495A0(cObj *self);
extern cVtEnt D_0041EAF0[];
extern void func_001BD580(void *);
extern cVtEnt D_00420D68[];
extern cVtEnt D_00421C80[];
extern cVtEnt D_00422178[];
extern void func_001BFAC8(void *);
extern cVtEnt D_00422B48[];
extern cVtEnt D_00423C70[];
extern cVtEnt D_00425AC0[];

__attribute__((section(".text.Tramp_flush__7ostream_3892C0")))
void Tramp_flush__7ostream_3892C0(void *a0) {
    flush__7ostream(a0);
}

__attribute__((section(".text.Tramp___as__22_IO_ostream_withassignR7ostream_389808")))
void Tramp___as__22_IO_ostream_withassignR7ostream_389808(void *a0, void *a1) {
    __as__22_IO_ostream_withassignR7ostream(a0, a1);
}

__attribute__((section(".text.Tramp___as__22_IO_istream_withassignR7istream_389960")))
void Tramp___as__22_IO_istream_withassignR7istream_389960(void *a0, void *a1) {
    __as__22_IO_istream_withassignR7istream(a0, a1);
}

__attribute__((section(".text.func_00372C80")))
void func_00372C80(SndVoiceNode *self, int a1) {
    self->vt = D_003BAFE0;
    if (a1 & 1) {
        __builtin_delete();
    }
}

__attribute__((section(".text.vfiprintf")))
int vfiprintf(FILE *fp, const char *fmt, char *ap) {
    return _vfiprintf_r(fp->_data, fp, fmt, ap);
}

__attribute__((section(".text.func_003BA800")))
int func_003BA800(int *a0) {
    if (a0) {
        return *(int *)((char *)a0 + 4);
    }
    func_003B9DE0(D_00460AA8);
    return -1;
}

/* Construct the actor: run the cModel constructor and set this class's vtable. */
__attribute__((section(".text.cObj__ctor")))
cObj *cObj__ctor(cObj *self) {
    func_001495A0(self);
    self->vtable = D_0041EAF0;
    return self;
}

__attribute__((section(".text.func_00171B10")))
void *func_00171B10(void *a0) {
    cObj *self = a0;

    func_001BD580(self);
    self->vtable = D_00420D68;
    return self;
}

__attribute__((section(".text.func_0017C4A8")))
void *func_0017C4A8(void *a0) {
    cObj *self = a0;

    func_001BD580(self);
    self->vtable = D_00421C80;
    return self;
}

__attribute__((section(".text.func_0017EA98")))
void *func_0017EA98(void *a0) {
    cObj *self = a0;

    func_001BD580(self);
    self->vtable = D_00422178;
    return self;
}

__attribute__((section(".text.func_00183348")))
void *func_00183348(void *a0) {
    cObj *self = a0;

    func_001BFAC8(self);
    self->vtable = D_00422B48;
    return self;
}

__attribute__((section(".text.func_0018EC98")))
void *func_0018EC98(void *a0) {
    cObj *self = a0;

    func_001BFAC8(self);
    self->vtable = D_00423C70;
    return self;
}

__attribute__((section(".text.func_0019C118")))
void *func_0019C118(void *a0) {
    cObj *self = a0;

    func_001BFAC8(self);
    self->vtable = D_00425AC0;
    return self;
}

__attribute__((section(".text.func_003184E0")))
void *func_003184E0(void *a0){
  struct cObjBase *self = a0;
  cObjBase(self);
  self->vtable = D_00450C38;
  return self;
}

__attribute__((section(".text.func_003A9228")))
unsigned long func_003A9228(const char *nptr, char **endptr, int base) {
    return _strtoul_r(_REENT, nptr, endptr, base);
}

__attribute__((section(".text.func_003AD0C0")))
long func_003AD0C0(const char *nptr, char **endptr, int base) {
    return _strtol_r(_REENT, nptr, endptr, base);
}

/* Take t out of the timer alarm list and return the alarm after it. */
__attribute__((section(".text.UnlinkAlarm")))
TimerCounter *UnlinkAlarm(TimerCounter *t)
{
    TimerCounter *next;

    next = t->next;
    if (t->prev != 0) {
        t->prev->next = next;
    } else {
        D_003FBE90.head = next;
    }
    if (next != 0) {
        next->prev = t->prev;
    }
    t->prev = 0;
    return next;
}
