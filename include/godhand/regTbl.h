/* include/godhand/regTbl.h - the name/id registry tables and the paired-key table
 * (sn code at 0x393FD8..0x394D00).
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_REGTBL_H
#define GODHAND_REGTBL_H

/* One registry entry, looked up by name (compared with func_003A5678) and id. */
typedef struct RegEnt {
    const char *name;           /* 0x00 */
    int value;                  /* 0x04 */
    unsigned short id;          /* 0x08 */
    unsigned char kind;         /* 0x0A 0..4 */
    unsigned char active;       /* 0x0B */
} RegEnt;

/* One symbol relocation record; handleA points at handleB of them. */
typedef struct RegReloc {
    int where;                  /* 0x00 an address; int keeps base + where in retail's operand order */
    unsigned int info;          /* 0x04 */
    int addend;                 /* 0x08 */
} RegReloc;

/* One registered table; the tables form a list from D_003F852C. */
typedef struct RegTbl {
    char unk00[4];
    RegReloc *handleA;          /* 0x04 symbol relocation records */
    int handleB;                /* 0x08 their count */
    RegEnt *ents;               /* 0x0C */
    int count;                  /* 0x10 */
    int unk14;                  /* 0x14 */
    void (*start)(void);        /* 0x18 called once the module is loaded (0x394EF8) */
    void (*fini)(void);         /* 0x1C called when the table is unregistered, if set */
    int *ptrs;                  /* 0x20 pointer table patched by base */
    int ptrCount;               /* 0x24 */
    char unk28[0x30 - 0x28];
    struct RegTbl *next;        /* 0x30 */
    unsigned char *relStream;   /* 0x34 packed local relocation stream */
    int unk38;                  /* 0x38 */
} RegTbl;

extern RegTbl *D_003F852C;

/* The paired-key table at D_003F5520: each entry keeps a ^ key ^ 0x31415926 as a check. */
typedef struct PairTblEnt {
    int a;                      /* 0x00 */
    int key;                    /* 0x04 */
    int check;                  /* 0x08 */
} PairTblEnt;

typedef struct PairTbl {
    unsigned int count;         /* 0x00 */
    int check;                  /* 0x04 count ^ 0x31415926 */
    PairTblEnt ent[0x400];      /* 0x08 */
} PairTbl;

extern PairTbl D_003F5520;

/* Apply relocation type to where with value. 0 for an unknown type, or for
 * types 4, 5 and 6 when where holds a break instruction; 1 otherwise. */
int patch(unsigned char *where, unsigned int type, unsigned int value);
/* The value of the active entry with name and id in the registered tables; 0 if absent. */
int lookup_symbol(const char *name, unsigned short id);
/* 1 when the active entry with ent's name and id has kind 2 or 4; a match of
 * another kind is marked inactive. Otherwise the result of define_symbol(ent). */
int define_symbol_global(RegEnt *ent);
/* 1 when an active entry with ent's name and id is registered; otherwise the
 * result of define_symbol(ent). */
int define_symbol_weak(RegEnt *ent);
/* Relocate tbl by base, resolve its entries and link it at the end of the
 * table list. 0, or the step that failed (7 to 10). */
int relocate_dll(RegTbl *tbl, int base);

#endif /* GODHAND_REGTBL_H */
