/* include/godhand/cIDBase.h - the on-screen message and icon display object.
 *
 * cIDBase owns a table of display entries (cIDBaseEnt, 0xAC bytes each,
 * `ent`/`entNum`), built from a packed resource: an array of 0x2E0-byte
 * source records (cIDBaseSrc) found through D_003C2384. Each entry is one
 * sprite, text line, panel or icon. move() advances every entry each frame
 * and trans() draws them layer by layer, from layer 4 down to -4.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we cannot name yet stays as unkNN padding. The object
 * has no size check, its total size is not known.
 */
#ifndef GODHAND_CIDBASE_H
#define GODHAND_CIDBASE_H

#define IDBASE_ENT_SIZE     0xAC    /* sizeof(cIDBaseEnt) */
#define IDBASE_SRC_SIZE     0x2E0   /* sizeof(cIDBaseSrc) */
#define IDBASE_FRAME_MAX    0x2710  /* frame counter wraps to 0 here */
#define IDBASE_RAND_MAX     0x270F  /* random jitter values are 0..this */
#define IDBASE_LAYER_MAX    4       /* trans() draws layers 4 down to -4 */

/* Byte offset of a cIDBase field, for the few bodies that only match when
 * the access is a raw cast and not a struct member access. */
#define IDBASE_OFFSET(field) ((int)&((cIDBaseObj *)0)->field)

/* cIDBaseEnt.flags */
#define IDENT_FLAG_MSG_SENT  0x00000002  /* completion message already posted */
#define IDENT_FLAG_TEXT_OPT  0x00000004  /* text entries: passed to func_002ACC28 as its option */
#define IDENT_FLAG_CHILD     0x00000008  /* trans() tests the parents' NO_DRAW only when this is set on them */
#define IDENT_FLAG_KIND_PAR  0x00000010  /* on a parent: its kind is copied to the children */
#define IDENT_FLAG_OWN_ROT   0x00000080  /* ignore the parents' rotation speed */
#define IDENT_FLAG_RAND      0x00000040  /* randomise jitter in resetAnim */
#define IDENT_FLAG_RAND_BIT  6           /* bit number of IDENT_FLAG_RAND */
#define IDENT_FLAG_ZERO_FILL 0x00000100  /* number entries: draw the leading zeros (0x2AB054) */
#define IDENT_FLAG_ZERO_FILL_BIT 8       /* bit number of IDENT_FLAG_ZERO_FILL */
#define IDENT_FLAG_ANIM_ON   0x00004000  /* cleared when the animation restarts */
#define IDENT_FLAG_SRC_SKIP  0x00000200  /* source record is not used (src flags) */
#define IDENT_FLAG_ANIM_DONE 0x00000400  /* the frame counter passed the last key: set by func_002AC378 (ori at 0x2AC3F0), and which returns early once it is set (andi at 0x2AC3A8) */
#define IDENT_FLAG_OFF_PAR   0x04000000  /* offset is scaled by the accumulated parent scale */
#define IDENT_FLAG_NO_TINT   0x10000000  /* skip the parent colour tint */
#define IDENT_FLAG_NO_DRAW   0x08000000
#define IDENT_FLAG_HIDDEN    0x20000000  /* set by setDispFamily */
#define IDENT_FLAG_ACTIVE    0x80000000  /* entry is in use */
#define IDENT_FLAG_SCL_PAR   0x40000000  /* draw scale is multiplied by the parent's */

/* cIDBaseSrc.flags */
#define IDSRC_FLAG_UV_ANIM   0x02000000  /* the texture shows a sheet of cells in turn (0x2ABDC4) */
#define IDSRC_FLAG_UV_LOOP   0x00100000  /* and starts over after the last cell (0x2ABEB8) */

/* cIDBaseEnt.kind: which draw routine trans() calls */
#define IDENT_KIND_SPRITE    1
#define IDENT_KIND_TEXT      2
#define IDENT_KIND_PANEL     3
#define IDENT_KIND_ICON      4

typedef union cIDColor {
    unsigned int word;
    unsigned char c[4];         /* r, g, b, a */
} cIDColor;

/* cScrSpriteDraw.h: the draw state trans() builds once per frame. */
struct cScrSpriteDraw;

typedef struct cIDBaseEnt cIDBaseEnt;
typedef struct cIDBaseSrc cIDBaseSrc;

/* A point of an entry's movement path (0x2AC8D0, 0x2AC8D8). */
typedef struct cIDPathPt {
    float x;                    /* 0x0 */
    float y;                    /* 0x4 */
} cIDPathPt;                    /* 0x8 */

/* One source record, 0x2E0 bytes. Offsets that the methods read are named. */
struct cIDBaseSrc {
    char unk00;
    unsigned char b01;          /* 0x01 */
    signed char parentRef;      /* 0x02 */
    signed char id;             /* 0x03 */
    unsigned int flags;         /* 0x04 */
    float posX;                 /* 0x08 */
    float posY;                 /* 0x0C */
    char unk10[4];
    float f14;                  /* 0x14 */
    float f18;                  /* 0x18 */
    char unk1C[8];
    float rotSpeed;             /* 0x24 */
    float sclX;                 /* 0x28 */
    float sclY;                 /* 0x2C */
    char unk30[0x10];
    float f40[4];               /* 0x40 */
    unsigned int colorBase;     /* 0x50 */
    unsigned char b54;          /* 0x54 */
    unsigned char b55;          /* 0x55 */
    unsigned char b56;          /* 0x56 */
    char unk57;
    unsigned char b58;          /* 0x58 */
    signed char layer;          /* 0x59 */
    unsigned short h5A;         /* 0x5A */
    signed char uvStop;         /* 0x5C */
    signed char unk5D;
    signed char stopA;          /* 0x5E */
    signed char stopC;          /* 0x5F */
    float f60;                  /* 0x60 */
    signed char stopD;          /* 0x64 */
    signed char b65;            /* 0x65 */
    unsigned char kind;         /* 0x66 */
    char unk67;
    unsigned char uvMode;       /* 0x68 0 fwd, 1 ping-pong, 2 rev, 3 rev ping-pong */
    unsigned char uvRate;       /* 0x69 frames per cell */
    unsigned char uvCols;       /* 0x6A */
    unsigned char uvRows;       /* 0x6B */
    short unk6C;                /* 0x6C a count, as pathNum (func_002ABC30) */
    short pathNum;              /* 0x6E points in partA in use (lh at 0x2AC8A4) */
    char partB[0xC0];           /* 0x70 */
    cIDPathPt partA[16];        /* 0x130 the path, read through part[0] (0x2AC8C0) */
    short framesA;              /* 0x1B0 */
    char unk1B2[2];
    char partC[0x60];           /* 0x1B4 */
    short framesC;              /* 0x214 */
    char unk216[2];
    char partD[0x60];           /* 0x218 */
    short framesD;              /* 0x278 */
    char unk27A[2];
    char partE[0x64];           /* 0x27C */
};                              /* 0x2E0 */

/* One display entry. */
struct cIDBaseEnt {
    void *part[5];              /* 0x00 pointers into the source record: partA, B, C, D, E */
    char unk14[8];
    cIDBaseSrc *src;            /* 0x1C record this entry came from */
    cIDBaseEnt *parent;         /* 0x20 entry this one hangs off, or 0 */
    void *tex;                  /* 0x24 texture address, 0 = not loaded yet */
    unsigned char b28;          /* 0x28 */
    signed char parentRef;      /* 0x29 >= 0: follows its parent */
    signed char id;             /* 0x2A id looked up by getIDWork */
    signed char layer;          /* 0x2B draw layer, -4..4 */
    int flags;                  /* 0x2C IDENT_FLAG_* */
    float offX;                 /* 0x30 */
    float offY;                 /* 0x34 */
    float posX;                 /* 0x38 */
    float posY;                 /* 0x3C */
    float sclX;                 /* 0x40 base scale */
    float sclY;                 /* 0x44 */
    float rotSpeed;             /* 0x48 */
    cIDColor colorBase;         /* 0x4C */
    float drawX;                /* 0x50 final position */
    float drawY;                /* 0x54 */
    float drawSclX;             /* 0x58 final scale */
    float drawSclY;             /* 0x5C */
    float drawRot;              /* 0x60 */
    cIDColor color;             /* 0x64 rgba after the parent tint */
    float f68;                  /* 0x68 */
    float f6C;                  /* 0x6C */
    float f70[4];               /* 0x70 */
    float f80;                  /* 0x80 */
    unsigned int number;        /* 0x84 shown number, set by CustomIDWork::SetNumber */
    unsigned char kind;         /* 0x88 IDENT_KIND_* */
    unsigned char b89;          /* 0x89 */
    unsigned char b8A;          /* 0x8A */
    unsigned char b8B;          /* 0x8B */
    signed char b8C;            /* 0x8C */
    unsigned char b8D;          /* 0x8D */
    short h8E;                  /* 0x8E */
    unsigned short msg;         /* 0x90 message id, 0xFFFF = none */
    char unk92[2];
    float rotX;                 /* 0x94 */
    float rotY;                 /* 0x98 */
    float pathLen;              /* 0x9C length of the path from its second point to the last
                                 * but one (swc1 at 0x2ABCDC, lwc1 at 0x2AC8B8) */
    unsigned short jit[5];      /* 0xA0 random jitter (resetAnim); read unsigned, lhu at 0x13DA3C */
    char unkAA[2];
};                              /* 0xAC */

/* The display object. */
typedef struct cIDBase {
    cIDBaseSrc *src;            /* 0x00 packed source records */
    cIDBaseEnt *ent;            /* 0x04 entry table, 0 before setWorkFromData */
    void *packed;               /* 0x08 packed message data */
    int entNum;                 /* 0x0C */
    int id;                     /* 0x10 */
    int resNo;                  /* 0x14 */
    unsigned char stop;         /* 0x18 nonzero: move() does nothing */
    unsigned char hide;         /* 0x19 nonzero: trans() draws nothing */
    unsigned short frame;       /* 0x1A counts up to IDBASE_FRAME_MAX */
    unsigned char playing;      /* 0x1C */
    unsigned char b1D;
    unsigned char b1E;
    char unk1F;
    float vecA[4];              /* 0x20 cleared by the constructor, set from D_003BD880 */
    float vecB[4];              /* 0x30 same */
    float f40;                  /* 0x40 starts at 0.01 */
    short h44;                  /* 0x44 starts at 0x80 */
    unsigned char mode;         /* 0x46 starts at 6: draw with the entry's own colour number */
} cIDBaseObj;

/* Constructor: clears the display and returns it. */
cIDBaseObj *cIDBase(cIDBaseObj *self);

/* Load id resource `resNo`, item `id`, and build the entry table from it.
 * 0 when the resource is missing, 1 otherwise. Retail types resNo and id
 * as the enums eIdData and eIdNo (initialize__7cIDBase7eIdData5eIdNo). */
int cIDBase_initialize(cIDBaseObj *self, int resNo, int id);

/* Bind packed message resource `resNo`, item `id`. Font textures come from
 * the packed resource when GameWork.language is 0, and the first of them
 * from langData for languages 1 to 6 (none is set for any other value).
 * Then look up the cursor sprite and reset the message-draw environment
 * D_005E7510. 0 when the resource is missing, 1 otherwise. Retail types
 * resNo and id as eIdData and eIdNo (setPackedMessData__7cIDBase7eIdData5eIdNo). */
int cIDBase_setPackedMessData(cIDBaseObj *self, int resNo, int id);

/* Reset every entry's animation and set `playing`. */
void cIDBase_restartAnim(cIDBaseObj *self);

/* Advance every entry of the display one frame. */
void cIDBase_move(cIDBaseObj *self);

/* Draw every visible entry, layer 4 first and layer -4 last. */
void cIDBase_trans(cIDBaseObj *self);

/* cIDBase_trans's draw routines for a number, a text and a texture entry. */
void cIDBase_transSprite(cIDBaseObj *self, struct cScrSpriteDraw *draw, cIDBaseEnt *ent);
void cIDBase_transText(cIDBaseObj *self, cIDBaseEnt *ent);
void cIDBase_transTex(cIDBaseObj *self, struct cScrSpriteDraw *draw, cIDBaseEnt *ent);

/* The active entry whose id is `id`. With no entry table, or no such entry,
 * the spare entry at D_005CB300. */
cIDBaseEnt *cIDBase_getIDWork(cIDBaseObj *self, int id);

/* Fill display entry `ent` from source record `src`. */
void cIDBase_initEntry(cIDBaseObj *self, cIDBaseSrc *src, cIDBaseEnt *ent);

/* Reset every entry's animation: clear the frame counter, give flagged entries new jitter and run
 * each entry's reset steps (002ab2a0.c). */
void cIDBase_resetAnim(cIDBaseObj *self);

/* The per-entry animation steps: cIDBase_resetAnim, cIDBase_move and func_002AC9B8 run them. */
void func_002ABC18(cIDBaseObj *self, cIDBaseEnt *ent);
void func_002ABC30(cIDBaseObj *self, cIDBaseEnt *ent);
void func_002ABCE8(cIDBaseObj *self, cIDBaseEnt *ent);
void func_002ABD30(cIDBaseObj *self, cIDBaseEnt *ent);
void func_002ABD78(cIDBaseObj *self, cIDBaseEnt *ent);
void func_002ABDC0(cIDBaseObj *self, cIDBaseEnt *ent);
void cIDBase_stepMoveAnim(cIDBaseObj *self, cIDBaseEnt *ent);
void func_002AC1C0(cIDBaseObj *self, cIDBaseEnt *ent);
void IdEnt_stepCurveRotation(cIDBaseObj *self, cIDBaseEnt *ent);
void func_002AC378(cIDBaseObj *self, cIDBaseEnt *ent);

/* The point of ent's path at t, 0.0 to 1.0 of pathLen, in *x and *y: func_002AC6E0 along a
 * Catmull-Rom curve through the points, func_002AC878 along straight lines. 0 when t is over 1.0 or
 * the path has fewer than four points, 1 otherwise (002ac6e0.c). */
int func_002AC6E0(cIDBaseObj *self, float t, float *x, float *y, cIDBaseEnt *ent);
int func_002AC878(cIDBaseObj *self, float t, float *x, float *y, cIDBaseEnt *ent);

/* Restart entry `ent`: clear the display's frame counter, b1D and b1E, then
 * return if `ent` is 0. Otherwise clear the entry's jitter, step each of its
 * animators once, and set (setBits nonzero) or clear its flag bits
 * 0x0400-0x4000. Every entry whose parent is `ent` is restarted the same way,
 * with those bits cleared. */
void func_002AC9B8(cIDBaseObj *self, cIDBaseEnt *ent, unsigned short setBits);

typedef char cIDBaseEnt_size_check[sizeof(cIDBaseEnt) == IDBASE_ENT_SIZE ? 1 : -1];
typedef char cIDBaseSrc_size_check[sizeof(cIDBaseSrc) == IDBASE_SRC_SIZE ? 1 : -1];

/* Re-initialise entry idx of an ID work (the record type is not known yet). */
void cIDBase_initIDWork(void *a0, int idx);
/* Step the jitter counters of every entry while the display plays. */
void cIDBase_stepJitter(char *a0);

#endif
