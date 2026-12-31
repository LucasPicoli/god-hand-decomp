/* include/godhand/cEma6.h - cEma6, an enemy class built on cEmBase.
 *
 * Retail's type info names the class "5cEma6" (0x44A4F8). Its type-info
 * function func_0028DFC8 registers cEmBase's (func_0028FDD0, "7cEmBase")
 * as the base, and its constructor cEma6_construct (0x28B0F0) runs
 * cEmBase's (func_0028EB00), then stores the method table D_0044A408 at
 * 0x214 (0x28B110) and the kind name D_00448F30 "cEma6" at 0x4AC
 * (0x28B138). Its functions start at 0x28B0F0; func_0028B190 is the init
 * slot of the table (0x44A4A4). The allocator at 0x313924 asks for 0x1660
 * bytes.
 *
 * Its fields after cGameObj's are its own: the shadow record is at 0x670
 * (cEma2 and cEma5 have theirs at 0x690), the room record copy at 0x1510,
 * fourteen mesh pointers from 0x1550, five weapons from 0x1638 and four
 * child objects from 0x164C.
 *
 * Field names are ours, taken from the functions that read and write them.
 * Offsets are exact. A field we can't name yet keeps its offset as its name
 * (unkNNN).
 */
#ifndef GODHAND_CEMA6_H
#define GODHAND_CEMA6_H

#include "godhand/cGameObj.h"
#include "godhand/cEmManage.h"

struct cOmWeapon;

#define EMA6_MESH_NUM    14             /* mesh slots; func_0028B190 fills all but 11 */
#define EMA6_WEAPON_NUM  5
#define EMA6_CHILD_NUM   4

typedef struct cEma6 {
    cGameObj base;                      /* 0x0000 */
    char unk5B0[0x670 - 0x5B0];
    char shadow[0x10];                  /* 0x670 shadow record handed to KageInit, size not known */
    char unk680[0x1510 - 0x680];
    SET_EM_DATA setData;                /* 0x1510 the room record it was entered with; the constructor sets entryNo to 0xFF */
    char unk1544[0x1550 - 0x1544];
    cModelNode *mesh[EMA6_MESH_NUM];    /* 0x1550 mesh nodes func_0028B190 looks up and hides */
    char unk1588[0x1590 - 0x1588];
    cVec unk1590;                       /* 0x1590 set to (0, 0, 0, 1) by the constructor */
    char unk15A0[0x1610 - 0x15A0];
    cVec unk1610;                       /* 0x1610 set to (0, 0, 0, 1) by the constructor */
    char unk1620[0x1634 - 0x1620];
    struct cOmWeapon *unk1634;          /* 0x1634 weapon of any kind but 0x369 (func_0028D138) */
    struct cOmWeapon *weapon[EMA6_WEAPON_NUM]; /* 0x1638 weapons func_0028B190 creates by enemy number: 0 and 1 go in the hands; func_0028D138 keeps kind 0x369 in 4 */
    cGameObj *child[EMA6_CHILD_NUM];    /* 0x164C child 0 to 3: the objects enemies 0x279, 0x252, 0x256 and 0x2FF carry */
    char unk165C[0x1660 - 0x165C];
} cEma6;

#define EMA6_OFFSET(field) ((int)&((cEma6 *)0)->field)
typedef char cEma6_chk_shadow[EMA6_OFFSET(shadow) == 0x670 ? 1 : -1];
typedef char cEma6_chk_set[EMA6_OFFSET(setData) == 0x1510 ? 1 : -1];
typedef char cEma6_chk_mesh[EMA6_OFFSET(mesh) == 0x1550 ? 1 : -1];
typedef char cEma6_chk_1590[EMA6_OFFSET(unk1590) == 0x1590 ? 1 : -1];
typedef char cEma6_chk_1610[EMA6_OFFSET(unk1610) == 0x1610 ? 1 : -1];
typedef char cEma6_chk_1634[EMA6_OFFSET(unk1634) == 0x1634 ? 1 : -1];
typedef char cEma6_chk_weapon[EMA6_OFFSET(weapon) == 0x1638 ? 1 : -1];
typedef char cEma6_chk_child[EMA6_OFFSET(child) == 0x164C ? 1 : -1];
typedef char cEma6_chk_size[sizeof(cEma6) == 0x1660 ? 1 : -1];

/* Put weapon in the enemy's hand and keep it as weapon[4] (kind 0x369) or unk1634 (0028d138.c). */
void func_0028D138(cEma6 *self, struct cOmWeapon *weapon, int kind);
/* Shows the hand meshes the current motion asks for and hides the others (0028d7e8.c). */
void func_0028D7E8(cEma6 *self);

#endif /* GODHAND_CEMA6_H */
