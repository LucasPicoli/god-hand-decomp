/* include/godhand/cModel.h - the model record every drawn object starts with.
 *
 * cModel derives from cParts, the transform node (a local matrix, a world
 * matrix, a position and a rotation). cModel adds the mesh list, the colour
 * and alpha, the draw kind and the part list built from a SCR_HEADER.
 * cObj, cObjBase and cOmBase derive from cModel and keep this layout at the
 * front of their own records, so one pointer serves all four.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field nobody has named yet stays as unkNNN padding.
 *
 * C has no inheritance, so each class record is one flat run of fields.
 * CPARTS_FIELDS and CMODEL_FIELDS hold the base-class part and a derived
 * header repeats them at the front of its own record.
 */
#ifndef GODHAND_CMODEL_H
#define GODHAND_CMODEL_H

#include "godhand/RecTrack.h"
#include "godhand/cVecType.h"
#include "godhand/vu0.h"                /* cMtxMulVu0 */

/* A box as centre plus half extents: the game's cBoundingBox class. The C
 * name stays free for its constructor, which retail also calls cBoundingBox.
 * cModel keeps one around all its meshes. */
typedef struct cBox {
    float center[3];                    /* 0x00 */
    float half[3];                      /* 0x0C */
} cBox;                                 /* 0x18 */

/* Bits of cParts.partFlags (0x154). The motion apply (func_00158328) tests
 * them with cParts_has, which the compiler turns into a load of byte 0x155 for
 * 0x100 and 0x8000 (lbu at 0x158918 and 0x1589F0). It also reads 0x8000 as a word
 * (0x1586C0), and a set 0x8000 sets 0x200000 there. */
#define CPARTS_NO_MOTION        0x01     /* skip every motion channel of the part */
#define CPARTS_NO_LOCAL         0x08     /* skip the local matrix build */
#define CPARTS_NO_PARENT        0x10     /* skip the multiply by the parent */
#define CPARTS_MOTION_SET       0x80     /* cleared per part, set when a motion channel writes it */
#define CPARTS_NO_MOTION_ROT    0x100    /* skip the rotation channels (3..5) */
#define CPARTS_NO_MOTION_POS    0x200    /* skip the translation channels (0..2) */
#define CPARTS_NO_MOTION_SCALE  0x400    /* skip the scale channels (6..8) */
#define CPARTS_EXTRA_YAW        0x800    /* turn the part's matrix by extraYaw about the Y axis (func_001501D0) */
#define CPARTS_IK_ROOT          0x2000   /* first of an IK chain of three parts (0x152AC0) */
#define CPARTS_ZERO_UNKEYED_ROT 0x8000   /* zero each rotation component no channel keys this frame */
#define CPARTS_NO_BLEND         0x100000 /* leave the part out of the blend */
/* The IK names are ours, read from IK_InverseKinematics. */
#define CPARTS_IK_ANCHOR_TARGET 0x200000 /* on the third part: take the target from its anchor
                                          * (0x152B04) */
#define CPARTS_IK_PENDING       0x400000 /* on the first: to solve; IK clears it (0x152AF4) */
#define CPARTS_NO_MIRROR        0x800000 /* a mirrored motion neither swaps nor negates the part */
/* A mirrored motion does not negate the part's y and z rotations. func_00107F58 sets one on each
 * of two parts (0x1080D8, 0x108118); how the two differ is not known. */
#define CPARTS_NO_MIRROR_ROT    0x1000000
#define CPARTS_NO_MIRROR_ROT2   0x2000000

/* Bits of cModel.objFlags (0x250). */
#define CMODEL_F_SHOWN      0x02        /* skip the view test: always drawn */
#define CMODEL_F_NEAR       0x20        /* parts are rebuilt every frame */
#define CMODEL_F_NO_CALC    0x800       /* the owner builds the matrix itself */
#define CMODEL_F_HIDDEN     0x10000     /* never drawn */
#define CMODEL_F_LATE       0x2000      /* sort into the later draw layers */

/* Bits of cModel.texFlags (0x254). */
#define CMODEL_TEX_EXCHANGE 0x10000000  /* nodes take the model's texture exchange table */

/* Bits of cModelNode.dispFlags (0x380). */
#define CMODEL_NODE_HIDE    0x00000001  /* node is not drawn */
#define CMODEL_NODE_NO_FOG  0x00000010  /* the vertex GIF tags leave PRIM's FGE clear (0x155904) */
#define CMODEL_NODE_BACK    0x01000000  /* node draws in the back layer */
#define CMODEL_NODE_VTX16   0x01000000  /* the same bit in func_00155800: positions are V4-16, not
                                         * V4-32 (0x155964, 0x155A30) */
#define CMODEL_NODE_TEX_BY_NAME 0x02000000 /* func_00148D30 finds textures by entry name
                                         * (0x148D74) */
#define CMODEL_NODE_ALPHA   0x20000000  /* node blends with the model alpha */
#define CMODEL_NODE_SPECIAL 0x40000000  /* node uses the special draw path */
#define CMODEL_NODE_SORTED  0x00004080  /* node picks draw kind 2 on a per-node model */
/* What the node's draw packet sets the GS to (00155358.cc; 00154a90.cc has only BLEND). */
#define CMODEL_NODE_BLEND   0x00000080  /* blends; alpha above 1 is drawn (0x155498), in 00154a90.cc
                                         * above 0 (0x154BBC) */
#define CMODEL_NODE_NO_ATEST 0x00000200 /* without BLEND: no alpha test (0x1554C4), where else only
                                         * alpha above 0x7F is drawn (0x1554B4) */
#define CMODEL_NODE_NO_ZTEST 0x00080000 /* the depth test always passes (0x155484) */

/* Bits of cMeshInfo.flags (0x34). */
#define CMODEL_MESH_TAG     0x00000008  /* sets bit 29 of the node's tag word (0x410) */
#define CMODEL_MESH_HIDDEN  0x00000010  /* the node starts hidden */
#define CMODEL_MESH_TO_SPECIAL 0x00002000 /* gives the node CMODEL_NODE_SPECIAL */
#define CMODEL_MESH_TO_BIT23 0x00100000 /* sets bit 23 of the node's flags */
#define CMODEL_MESH_FAR    0x01000000  /* the mesh draws in the back layer */
#define CMODEL_MESH_SPECIAL 0x00200000  /* mesh draws in the special pass */

/* Bits of cModelNode.tag (0x410). */
#define CMODEL_NODE_TAG_NO_UV 0x80000000 /* func_00149220 leaves the node's uv as it is */

/* cModel.drawKind: the draw-queue kind a model is sorted into. 0xA picks the
 * kind per node from the node's flags. */
#define CMODEL_KIND_PER_NODE 0xA

/* Draw layer a node of an unforced model sorts into (see cModel_nodeLayer). */
#define CMODEL_LAYER_AUTO   0xFE        /* cModel.layerForce: pick per node */

/* A mesh descriptor from the model script: what a node's info pointer reaches. A stage object
 * (objScroll) is set up from one too: func_0031D3D0 stores the same pointer in the node's info
 * (0x31D4B4) and the object's set (0x31D4BC). */
typedef struct cMeshInfo {
    int dataOfs;                        /* 0x00 offset of the mesh data from this record */
    char unk04[4];
    long name;                          /* 0x08 up to 8 chars packed low byte first */
    float scale[3];                     /* 0x10 */
    float rot[3];                       /* 0x1C radians */
    float pos[3];                       /* 0x28 */
    union {
        unsigned int flags;             /* 0x34 CMODEL_MESH_* */
        unsigned char flagByte[4];
    };
    char unk38[0x6];
    unsigned short uvSpeedU;            /* 0x3E F16 */
    unsigned short uvSpeedV;            /* 0x40 F16 */
    char unk42;
    unsigned char layer;                /* 0x43 */
    float life;                         /* 0x44 seconds */
    unsigned short fadeIn;              /* 0x48 F16 */
    char unk4A[2];
    float startRot[3];                  /* 0x4C degrees */
    unsigned char alpha;                /* 0x58 nonzero: the node blends */
} cMeshInfo;

/* The head of a model script, what a node's data pointer reaches: where the part table is and
 * how many parts. */
typedef struct cScrHeader {
    char unk00[4];
    int partOfs;                        /* 0x04 offset of the part table from the header */
    unsigned short partNum;             /* 0x08 the draw path switches on partNum >= 2 */
    unsigned short recNum;              /* 0x0A records, one draw packet each; the setup keeps
                                         * the low byte (0x15555C) */
    char unk0C[0x14];
    int recOfs[1];                      /* 0x20 offset of each record from the header */
} cScrHeader;

/* The four words at the head of a tail or part buffer. */
typedef struct cModelPktTail {
    int unk00;
    int unk04;
    int vif;                            /* 0x08 */
    int unk0C;                          /* 0x0C unpack command word */
} cModelPktTail;

/* A node's constants for the vector unit in one frame parity, sent by the first DMA tag of its
 * draw packet (13 quadwords, 0x155410). */
typedef struct cModelNodeConst {
    cModelPktTail head;                 /* 0x00 */
    float mtx10[4][4];                  /* 0x10 a unit matrix at setup (0x1553E8) */
    char unk50[0x40];
    float mtx90[4][4];                  /* 0x90 a unit matrix at setup (0x1553F0) */
} cModelNodeConst;                      /* 0xD0 */

union PktQw;

#define CMODEL_NODE_REC_MAX 16          /* records a node has room for (0x154C8C, 0x155564) */

/* One mesh of the model's mesh list. A node holds two draw packets, one per
 * frame parity, then its state. */
typedef struct cModelNode {
    char packet[2][0xB0];               /* 0x000 draw packet, index = frame parity */
    cModelNodeConst vuConst[2];         /* 0x160 index = frame parity */
    union PktQw *recPkt[2][CMODEL_NODE_REC_MAX]; /* 0x300 packet of each record, by frame parity */
    unsigned int dispFlags;             /* 0x380 CMODEL_NODE_* */
    unsigned char texBank;              /* 0x384 first texture of the node's records */
    unsigned char recNum;               /* 0x385 data->recNum at setup */
    unsigned char meshNum;              /* 0x386 data->partNum at setup */
    char unk387;
    struct cScrHeader *data;            /* 0x388 */
    float uvScroll[2];                  /* 0x38C */
    char unk394[0xC];
    float color[3];                     /* 0x3A0 r, g, b */
    float alpha;                        /* 0x3AC */
    char unk3B0[0x50];
    int unk400;                         /* 0x400 */
    struct cModelNode *next;            /* 0x404 */
    int pktBuf;                         /* 0x408 packet data, filled at setup */
    unsigned char layer;                /* 0x40C */
    char unk40D[0x3];
    unsigned int tag;                   /* 0x410 */
    cMeshInfo *info;                    /* 0x414 */
} cModelNode;

typedef char cModelNode_chk_recPkt[((int)&((cModelNode *)0)->recPkt == 0x300) ? 1 : -1];
typedef char cModelNode_chk_dispFlags[((int)&((cModelNode *)0)->dispFlags == 0x380) ? 1 : -1];

/* Set up node's constants, draw packets and, from q on, its records' packets, for data of two or
 * more parts (00154a90.cc) and of one (00155358.cc). Both return the quadword after the last
 * packet, or 0 when data has more than 16 records. unused is the caller's arena or 0. */
union PktQw *func_00154A90(cModelNode *node, union PktQw *q, int unused);
union PktQw *func_00155358(cModelNode *node, union PktQw *q, int unused);

/* Hide a mesh node; node is 0 when the model has no mesh of that name. */
static __inline__ void cModelNode_hide(cModelNode *node)
{
    if (node != 0)
        node->dispFlags |= CMODEL_NODE_HIDE;
}

/* Show a mesh node again; node is 0 when the model has no mesh of that name. */
static __inline__ void cModelNode_show(cModelNode *node)
{
    if (node != 0)
        node->dispFlags &= ~CMODEL_NODE_HIDE;
}

/* The display-list header that opens each of the model's draw packets. The
 * DMA tags chain into the tail buffer and, on a model with a part packet,
 * into the part matrices. */
typedef struct cModelPktHead {
    long tag;                           /* 0x00 call tag to the tail buffer */
    int unk08;
    int unk0C;
    long call;                          /* 0x10 */
    int vif;                            /* 0x18 */
    int direct;                         /* 0x1C */
    long gifTag;                        /* 0x20 */
    int gifReg;                         /* 0x28 */
    int unk2C;
    long color;                         /* 0x30 */
    long arg;                           /* 0x38 */
    long chain;                         /* 0x40 tag of the part packet, or an empty tag */
    int unk48;
    int unk4C;
    long clear1;                        /* 0x50 */
    int unk58;
    int unk5C;
    long clear2;                        /* 0x60 */
    int unk68;
    int unk6C;
    long end;                           /* 0x70 */
    int unk78;
    int unk7C;
} cModelPktHead;                        /* 0x80 */

/* One quadword of a display list or DMA chain: the low half as a tag or a
 * GIF register word, the high half as two words. */
typedef struct cQuad {
    unsigned long lo;                   /* 0x00 */
    int w2;                             /* 0x08 */
    int w3;                             /* 0x0C */
} cQuad;

/* One entry of a g++ 2.x vtable: the function, and the offset to add to the
 * object pointer before the call. Entry n sits at vtable + 8 * n. */
typedef struct cVtEnt {
    short delta;                        /* 0x0 */
    short index;                        /* 0x2 */
    void *pfn;                          /* 0x4 */
} cVtEnt;

/* The same entry as code that copies whole entries sees it (8-byte aligned). */
typedef struct cVtEnt8 {
    short delta;                        /* 0x0 */
    short index;                        /* 0x2 */
    void (*pfn)(void *self);            /* 0x4 */
} __attribute__((aligned(8))) cVtEnt8;

/* A g++ 2.x pointer to member function. delta adjusts this. A negative index
 * means u.pfn is the function; otherwise index is a vtable slot (1 based) and
 * u.delta2 the offset of the vtable pointer in the object. */
typedef struct cPmf {
    short delta;                        /* 0x0 */
    short index;                        /* 0x2 */
    union {
        void (*pfn)(void *self);        /* 0x4 */
        short delta2;                   /* 0x4 */
    } u;
} cPmf;

/* Call virtual method number n of obj, whose record has a vtable pointer. */
#define CVCALL_THIS(obj, n)  ((char *)(obj) + (obj)->vtable[n].delta)
#define CVCALL_FN(obj, n, type) ((type)(obj)->vtable[n].pfn)

/* One part of a model as the script header lists it. */
typedef struct cPartEntry {
    float pos[3];                       /* 0x00 local position */
    short link;                         /* 0x0C part index the part follows, or -1 */
    short parent;                       /* 0x0E parent part index, or -1 for the model */
} cPartEntry;                           /* 0x10 */

#ifdef __cplusplus
/* A mesh's script header, held by a local. A class with an empty destructor, so SN keeps the
 * object in memory: retail stores its one pointer on the stack, at sp+0 in func_00158198 (0x1581CC)
 * and func_00149C20 (0x149C4C), and reloads it every pass (0x1581E0, 0x149C90); func_00154A90 and
 * func_00155358 store it and read only the register (0x154C80, 0x155558). The class is our guess.
 * part() adds the offset as an integer (addu at 0x1581F0). Without the destructor func_00158198 is
 * 57 for 60 instructions. */
struct ScrHeaderRef {
    cScrHeader *hdr;
    ScrHeaderRef(cScrHeader *h) : hdr(h) {}
    ~ScrHeaderRef() {}
    /* (int), (cPartEntry *): the offset is added as an integer, see above */
    cPartEntry *part(int i) const { return (cPartEntry *)(hdr->partOfs + (int)hdr) + i; }
};
#endif

/* The head of a whole model script: the mesh descriptors are found through
 * a table of offsets. */
typedef struct cModelScript {
    char unk00[8];
    unsigned short meshNum;             /* 0x08 */
    char unk0A[6];
    int meshOfs[1];                     /* 0x10 offset of each mesh descriptor from the script */
} cModelScript;

struct cParts;

#define CPARTS_FIELDS \
    float mtxLocal[16];                 /* 0x000 */ \
    float mtxBind[16];                  /* 0x040 */ \
    float mtx[16];                      /* 0x080 world matrix */ \
    cVec invPos;                        /* 0x0C0 */ \
    cVec *anchor;                       /* 0x0D0 normally &mtxLocal[12] */ \
    char unk0D4[0xC]; \
    cVec trans;                         /* 0x0E0 local position, from the part table */ \
    cVec *pos;                          /* 0x0F0 normally &mtx[12] */ \
    char unk0F4[0xC]; \
    cVec rot;                           /* 0x100 euler angles */ \
    cVec scale;                         /* 0x110 */ \
    cVec scaleCalc;                     /* 0x120 */ \
    cVec rotAdd;                        /* 0x130 */ \
    unsigned char rotOrder;             /* 0x140 */ \
    char unk141[3]; \
    struct cParts *next;                /* 0x144 on a model the first part, on a part the next */ \
    struct cParts *parent;              /* 0x148 */ \
    struct cParts *link;                /* 0x14C */ \
    float extraYaw;                     /* 0x150 angle of the extra Y turn, when CPARTS_EXTRA_YAW is set */ \
    int partFlags;                      /* 0x154 CPARTS_* */ \
    float boneLen;                      /* 0x158 a bone's length (func_00153158, 0x153244) */ \
    char unk15C[0x4]; \
    cVec boneQuat;                      /* 0x160 a bone's quaternion (func_00153158, 0x153320) */ \
    char unk170[0x44]; \
    RecTrack track[3];                  /* 0x1B4 motion curve cursors (func_00158328) */ \
    cVtEnt *vtable;                     /* 0x214 */ \
    char unk218[0x8];

typedef struct cParts {
    CPARTS_FIELDS
} cParts;

/* Nonzero when the part has a bit of mask set in partFlags. The name is ours. */
static __inline__ int cParts_has(cParts *p, int mask)
{
    return (p->partFlags & mask) != 0;
}

#define CMODEL_FIELDS \
    CPARTS_FIELDS \
    char *packet[2];                    /* 0x220 the model's own draw packet, index = frame parity */ \
    char *tailPacket[2];                /* 0x228 second buffer of each packet pair */ \
    char *partPacket[2];                /* 0x230 matrix buffer per frame parity, 16 * (4 * parts + 1) bytes */ \
    char *alloc;                        /* 0x238 the block packet, tailPacket and children live in */ \
    char unk23C[0x4]; \
    cVec tint;                          /* 0x240 rgb, and alpha in w */ \
    int objFlags;                       /* 0x250 CMODEL_F_* */ \
    int texFlags;                       /* 0x254 */ \
    int unk258; \
    cModelNode *meshHead;               /* 0x25C */ \
    cBox box;                           /* 0x260 around every mesh */ \
    struct cParts **children;           /* 0x278 */ \
    float blend;                        /* 0x27C */ \
    char *script;                       /* 0x280 the model script header */ \
    void *texSet;                       /* 0x284 */ \
    int unk288; \
    char *extraPacket[2][2];            /* 0x28C [kind][frame parity] */ \
    char *extraPacketB[2][2];           /* 0x29C [kind][frame parity] */ \
    short id;                           /* 0x2AC */ \
    short life;                         /* 0x2AE */ \
    unsigned char fadeLen;              /* 0x2B0 */ \
    unsigned char meshNum;              /* 0x2B1 */ \
    unsigned short lodDist;             /* 0x2B2 LOD distance, against the view depth */ \
    unsigned char partNum;              /* 0x2B4 */ \
    signed char depthBias;              /* 0x2B5 */ \
    unsigned char alphaA;               /* 0x2B6 */ \
    unsigned char alphaB;               /* 0x2B7 */ \
    float fadeIn;                       /* 0x2B8 */ \
    unsigned char alphaC;               /* 0x2BC */ \
    char unk2BD; \
    unsigned char layerForce;           /* 0x2BE */ \
    char unk2BF[0x1]; \
    int drawKind;                       /* 0x2C0 */ \
    int drawPrio;                       /* 0x2C4 */ \
    void *arena;                        /* 0x2C8 where the packet block is allocated from, or 0 */ \
    unsigned char lightOwner;           /* 0x2CC owner index lights are matched against */ \
    unsigned char lightSlot[3];         /* 0x2CD the three light records chosen for this model, 0xFF = none */ \
    unsigned int actorGroup;            /* 0x2D0 bit for the id range, set by cObj_setId */ \
    unsigned char texSlot[0x10];        /* 0x2D4 */

struct cModel {
    CMODEL_FIELDS
};                                      /* 0x2E4 */

/* The constructor of a class is a function with the class's name, and C
 * keeps functions and typedefs in one namespace. A TU that defines or
 * declares that constructor defines CMODEL_NO_TYPEDEF before this include
 * and writes struct cModel. */
#ifndef CMODEL_NO_TYPEDEF
typedef struct cModel cModel;
#endif

typedef char cModel_size_check[(sizeof(struct cModel) == 0x2E4) ? 1 : -1];
typedef char cModel_track_check[(int)&((struct cModel *)0)->track == 0x1B4 ? 1 : -1];

/* The model's overall alpha: the tint alpha scaled by the three alpha bytes.
 * 1.0 means fully opaque, which lets a node sort with the opaque ones. */
static __inline__ float cModel_alpha(struct cModel *self) {
    return self->tint.w * (self->alphaA / 255.0f) * (self->alphaB / 255.0f) * (self->alphaC / 255.0f);
}

/* dst = a * b for 4x4 matrices on VU0: both go into $vf4..$vf11, the product
 * rows come out of $vf12..$vf15. dst may be a or b. */
static __inline__ void cMtxMulVu0(void *dst, void *a, void *b) {
    VU0_LQC2(4, a, 0);
    VU0_LQC2(5, a, 0x10);
    VU0_LQC2(6, a, 0x20);
    VU0_LQC2(7, a, 0x30);
    VU0_LQC2(8, b, 0);
    VU0_LQC2(9, b, 0x10);
    VU0_LQC2(10, b, 0x20);
    VU0_LQC2(11, b, 0x30);
    VU0_VMULAX_XYZW(4, 8);
    VU0_VMADDAY_XYZW(5, 8);
    VU0_VMADDAZ_XYZW(6, 8);
    VU0_VMADDW_XYZW(12, 7, 8);
    VU0_VMULAX_XYZW(4, 9);
    VU0_VMADDAY_XYZW(5, 9);
    VU0_VMADDAZ_XYZW(6, 9);
    VU0_VMADDW_XYZW(13, 7, 9);
    VU0_VMULAX_XYZW(4, 10);
    VU0_VMADDAY_XYZW(5, 10);
    VU0_VMADDAZ_XYZW(6, 10);
    VU0_VMADDW_XYZW(14, 7, 10);
    VU0_VMULAX_XYZW(4, 11);
    VU0_VMADDAY_XYZW(5, 11);
    VU0_VMADDAZ_XYZW(6, 11);
    VU0_VMADDW_XYZW(15, 7, 11);
    VU0_SQC2(12, dst, 0);
    VU0_SQC2(13, dst, 0x10);
    VU0_SQC2(14, dst, 0x20);
    VU0_SQC2(15, dst, 0x30);
}

extern cPmf D_003BF738[];
extern cPmf D_003BF878[];
extern cPmf D_003BFAC0[];

/* Queue node's draw packet of this frame, by the kind its flags pick (0014b810.c). */
void func_0014B810(cModel *self, cModelNode *node, short id);

/* Scroll node's uv by its mesh's speed times rate, keeping only the fraction of each
 * (00149220.c). */
void func_00149220(cModelNode *node, float rate);

#endif
