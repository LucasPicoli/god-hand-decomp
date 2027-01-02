/* include/godhand/cObjSimple.h - a simple scenery/prop object.
 *
 * cObjSimple is a game object that owns a model (cModel parts) and, for
 * some props, a cloth pendulum and breast/ring physics. Each frame its
 * Update (cObjSimple_Update) steps the model, the pendulum and the physics.
 * Its type info (cObjSimple_GetTypeInfo) builds on cObjBase__tf, so the
 * record starts with cObjBase's fields (COBJBASE_FIELDS, 0x000..0x4D0) and
 * its own fields follow. The class is a very large record: only the fields
 * the methods touch are named, the rest is unkNNN padding. Names are ours
 * (the symbol table only gives method names). Offsets are exact.
 */
#ifndef GODHAND_COBJSIMPLE_H
#define GODHAND_COBJSIMPLE_H

#include "godhand/cObjBase.h"
#include "godhand/cVecType.h"

#define COBJSIMPLE_STATE_ACTIVE  4   /* mode at which the object's virtual hook runs */

typedef struct cObjSimple cObjSimple;

typedef struct cObjSimpleVec3 {
    float x, y, z;
} cObjSimpleVec3;

struct cObjSimple {
    COBJBASE_FIELDS                 /* 0x000..0x4D0 */
    unsigned char texChangeOn;      /* 0x4D0 */
    char unk4D1[3];
    int texChangeIdx;               /* 0x4D4 */
    unsigned char oneBodyFlag;      /* 0x4D8 */
    char unk4D9[3];
    int kageObj;                    /* 0x4DC nonzero: draw the shadow */
    unsigned char parentOn;         /* 0x4E0 nonzero: follow parent (cObjSimple_FollowParent) */
    char unk4E1[0x1390 - 0x4E1];
    unsigned char pendulumOn;       /* 0x1390 */
    char unk1391[3];
    int pendulumId;                 /* 0x1394 */
    char unk1398[0x13A0 - 0x1398];
    char pendulumData[0x2F20 - 0x13A0]; /* 0x13A0 cloth state */
    char clothAnchor[0x2FA0 - 0x2F20];  /* 0x2F20 */
    unsigned char bustFlag;         /* 0x2FA0 */
    char unk2FA1[0x2FB0 - 0x2FA1];
    cVec bustVel;                   /* 0x2FB0 bust velocity, kept in the child's local frame */
    float bustSwing;                /* 0x2FC0 bust swing angle rate */
    char unk2FC4[0x2FD0 - 0x2FC4];
    cVec bustPos;                   /* 0x2FD0 this frame's anchor position */
    cVec bustPrevPos;               /* 0x2FE0 last frame's */
    unsigned char ringFlag;         /* 0x2FF0 */
    char unk2FF1[0x3000 - 0x2FF1];
    cVec ringPos[4];                /* 0x3000 four ring anchors (stores 0x2B7CC0, 0x2B7CF8,
                                     * 0x2B7FF8, 0x2B8030) */
    char unk3040[0x3080 - 0x3040];
    float swing[8];                 /* 0x3080 per-limb swing offset, indexed like the child table */
    float swingAccum;               /* 0x30A0 time-scaled input shared by all limbs */
    int followSel;                  /* 0x30A4 child set cObjSimple_FollowParent resets (0 to 5) */
    char unk30A8[0x30B0 - 0x30A8];
    struct cObjSimple *parentObj;   /* 0x30B0 object (and child of it) this prop is attached to (cParts.parent is the part parent) */
    int parentIdx;                  /* 0x30B4 index into parentObj->children[], or -1 for the parent itself */
    char unk30B8[0x30C0 - 0x30B8];
    cVec parentOfsA;                /* 0x30C0 x, y, z */
    cVec parentOfsB;                /* 0x30D0 x, y, z */
};

/* Offset checks: a wrong pad makes one of these array sizes negative. */
#define COBJSIMPLE_OFS(f) ((int)&((cObjSimple *)0)->f)
typedef char cObjSimple_chk_pos[COBJSIMPLE_OFS(pos) == 0xF0 ? 1 : -1];
typedef char cObjSimple_chk_vtable[COBJSIMPLE_OFS(vtable) == 0x214 ? 1 : -1];
typedef char cObjSimple_chk_children[COBJSIMPLE_OFS(children) == 0x278 ? 1 : -1];
typedef char cObjSimple_chk_partNum[COBJSIMPLE_OFS(partNum) == 0x2B4 ? 1 : -1];
typedef char cObjSimple_chk_mode[COBJSIMPLE_OFS(mode) == 0x2F4 ? 1 : -1];
typedef char cObjSimple_chk_pack[COBJSIMPLE_OFS(pack) == 0x304 ? 1 : -1];
typedef char cObjSimple_chk_posA[COBJSIMPLE_OFS(posA) == 0x490 ? 1 : -1];
typedef char cObjSimple_chk_texOn[COBJSIMPLE_OFS(texChangeOn) == 0x4D0 ? 1 : -1];
typedef char cObjSimple_chk_pendulum[COBJSIMPLE_OFS(pendulumData) == 0x13A0 ? 1 : -1];
typedef char cObjSimple_chk_bust[COBJSIMPLE_OFS(bustVel) == 0x2FB0 ? 1 : -1];
typedef char cObjSimple_chk_swing[COBJSIMPLE_OFS(swing) == 0x3080 ? 1 : -1];
typedef char cObjSimple_chk_followSel[COBJSIMPLE_OFS(followSel) == 0x30A4 ? 1 : -1];
typedef char cObjSimple_chk_parent[COBJSIMPLE_OFS(parentOfsB) == 0x30D0 ? 1 : -1];
typedef char cObjSimple_chk_rot[COBJSIMPLE_OFS(rot) == 0x100 ? 1 : -1];
typedef char cObjSimple_chk_tint[COBJSIMPLE_OFS(tint) == 0x240 ? 1 : -1];
typedef char cObjSimple_chk_tex[COBJSIMPLE_OFS(texFlags) == 0x254 ? 1 : -1];
typedef char cObjSimple_chk_ring[COBJSIMPLE_OFS(ringFlag) == 0x2FF0 ? 1 : -1];
typedef char cObjSimple_chk_ringPos[COBJSIMPLE_OFS(ringPos) == 0x3000 ? 1 : -1];
typedef char cObjSimple_chk_texIdx[COBJSIMPLE_OFS(texChangeIdx) == 0x4D4 ? 1 : -1];
typedef char cObjSimple_chk_one[COBJSIMPLE_OFS(oneBodyFlag) == 0x4D8 ? 1 : -1];
typedef char cObjSimple_chk_kage[COBJSIMPLE_OFS(kageObj) == 0x4DC ? 1 : -1];
typedef char cObjSimple_chk_pendOn[COBJSIMPLE_OFS(pendulumOn) == 0x1390 ? 1 : -1];

/* The child each limb swings: 30 to 35, 40 and 41. Signed (lw at 0x2B811C). */
extern int D_003C2560[8];
/* Scale when lean or swing is above 0 (lwc1 at 0x2B81E8, 0x2B8224). */
extern float D_003C2580[8];
/* Scale when lean or swing is not above 0 (lwc1 at 0x2B81E8, 0x2B8224). */
extern float D_003C25A0[8];
/* Low clamp of the swung x (lwc1 at 0x2B8298). */
extern float D_003C25C0[8];
/* High clamp of the swung x (lwc1 at 0x2B82C4). */
extern float D_003C25E0[8];

/* Show the hand meshes for the bend of the hand part (002b6da0.c). */
void cObjSimple_UpdateHandMesh(cObjSimple *self);
/* Swing one limb by lean and swing (0x2B7D24). limb is unsigned (sltiu at 0x2B80FC). */
void cObjSimple_SwingLimb(cObjSimple *self, unsigned int limb, float lean, float swing);
/* The prop's ring sway (0x2B79E0). cObjSimple_Update calls it when ringFlag is set (0x2B69EC). */
void cObjSimple_MoveRing(cObjSimple *self);

#endif
