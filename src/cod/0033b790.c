/* cygnus-2.96 matched TU. */
#include "godhand/criSj.h"
#include "godhand/criCbTbl.h"
#include "godhand/globals.h"
#include "godhand/ac3Hdr.h"

extern char D_003EADC0[];
extern void SVM_CallErr(char *fmt, ...);
extern void (*D_003EADB8)(void *arg, char *p);
extern int strncat(char *dst, const char *src, int n);

__attribute__((section(".text.SVM_CallErr1")))
void SVM_CallErr1(const char *msg) {
    if (msg == 0) {
        D_007588B0.fn(D_007588B0.arg, 0);
        return;
    }
    func_003A5DA0(D_003E9990, msg, 0x7F);
    if (D_007588B0.fn != 0)
        D_007588B0.fn(D_007588B0.arg, D_003E9990);
}

extern char D_00455F28[];
extern char D_00455F48[];

/* Register func in the first free slot of group grp and return the slot; a null name takes the
 * default label. Reports an error and returns -1 for a group out of range or a full group.
 * Retail has a store for each arm of the name test (0x33B89C, 0x33B908) and leaves the loop for the
 * test after it (0x33B90C). Holding the slot's address in ent is our guess: indexing the table each
 * time gives 46 for 48 instructions. SVM_CallErr1 has to be defined above: with only a prototype,
 * 1 word differs. */
__attribute__((section(".text.svm_SetCbSvr")))
int svm_SetCbSvr(unsigned int grp, void *func, void *obj, void *name)
{
    CriCbEnt *ent;
    int i;

    if (grp >= CRICB_GROUPS) {
        SVM_CallErr1(D_00455EC8);
        return -1;
    }
    for (i = 0; i < CRICB_SLOTS; i++) {
        ent = &D_00758620[grp][i];
        if (ent->func == 0) {
            ent->func = func;
            ent->obj = obj;
            if (name != 0)
                ent->name = name;
            else
                ent->name = D_00455EF0;
            break;
        }
    }
    if (i == CRICB_SLOTS) {
        SVM_CallErr1(D_00455EF8);
        return -1;
    }
    return i;
}

/* Clear slot no of callback group grp; a slot or group out of range only reports an error.
 * SVM_CallErr1 has to be defined above: with only a prototype, 1 word differs (of 37). */
__attribute__((section(".text.func_0033B978")))
void func_0033B978(unsigned int grp, unsigned int no)
{
    if (no >= CRICB_SLOTS) {
        SVM_CallErr1(D_00455F28);
        return;
    }
    if (grp >= CRICB_GROUPS) {
        SVM_CallErr1(D_00455F48);
        return;
    }
    D_00758620[grp][no].func = 0;
    D_00758620[grp][no].obj = 0;
    D_00758620[grp][no].name = 0;
}

__attribute__((section(".text.func_0033F1A8")))
void func_0033F1A8(const char *msg, const char *arg) {
    if (msg == 0 || arg == 0) {
        SVM_CallErr(D_00456930);
        return;
    }
    func_003A5DA0(D_003EADC0, msg, 0xFF);
    strncat(D_003EADC0, arg, 0xFF);
    if (D_003EADB8 != 0)
        D_003EADB8(D_003EADBC, D_003EADC0);
    SVM_CallErr(D_003EADC0);
}

__attribute__((section(".text.AC3CNV_Stop")))
void AC3CNV_Stop(int a0) {
    if (a0 == 0) {
        func_003B9DE0(D_00460900);
        return;
    }
    *(int*)((char*)a0 + 4) = 0;
}
