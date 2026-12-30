/* include/godhand/CustomIDWork.h - one animated on-screen ID element.
 *
 * A CustomIDWork wraps a screen object (obj, 0x04) and animates four of its
 * properties. Each animation has a flag word and its own frame counter:
 *
 *   local position  flags 0x08, frames 0x24/0x26   obj->localPos[2]
 *   offset position flags 0x28, frames 0x44/0x46   obj->offsetPos[2]
 *   colour          flags 0x48, frames 0x58/0x5A   obj->color
 *   scale           flags 0x5C, frames 0x74/0x76   obj->scale[2]
 *
 * Flag bit 0 = running, bit 1 = linear blend, bit 2 = sine blend; the local
 * position has no sine blend and its bit 2 is the linear blend of Y; the offset
 * animation has two more bits (3 and 4) for the Y axis. A blend runs for
 * `total` frames and clears its flag word when the counter reaches it.
 *
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. Fields nobody has named stay as unkNN padding.
 */
#ifndef GODHAND_CUSTOMIDWORK_H
#define GODHAND_CUSTOMIDWORK_H

#define CIDW_ANIM_ON        0x01
#define CIDW_ANIM_LINEAR    0x02
#define CIDW_ANIM_SINE      0x04
#define CIDW_OFFS_LINEAR_Y  0x08    /* offset animation only: linear on Y */
#define CIDW_OFFS_SINE_Y    0x10    /* offset animation only: sine on Y */
/* the same bits by number, as TestBit takes them */
#define CIDW_ANIM_ON_BIT        0
#define CIDW_ANIM_LINEAR_BIT    1
#define CIDW_ANIM_SINE_BIT      2
#define CIDW_LOCAL_LINEAR_Y_BIT 2   /* local position only: linear on Y (0x2D5E68) */
#define CIDW_OFFS_LINEAR_Y_BIT  3
#define CIDW_OFFS_SINE_Y_BIT    4
#define CIDW_SINE_PERIOD    0xB4    /* sine phase wraps at 180 */
#define CIDW_DEG_TO_RAD     0.017453292f

#define CIDW_OBJ_HIDE_ALL    0x08000000  /* flags: element and children hidden */
#define CIDW_OBJ_HIDE_CHILD  0x00000008  /* flags: children hidden */
#define CIDW_OBJ_HIDE        0x20000000  /* flags: element hidden */

/* Retail's COL (SetColorAnimNormal__12CustomIDWorkG3COLT1Us): an RGBA colour passed by
 * value. aligned(4) because retail moves it as one word (lw/sw) and passes it in one register. */
typedef struct COL {
    unsigned char r, g, b, a;
} __attribute__((aligned(4))) COL;

/* A colour built as one RGBA word, r in the low byte. Callers build each colour as one
 * word, as retail does; passing a COL local instead costs 20 words on func_001EDC28. */
typedef union COLWord {
    unsigned int word;
    COL col;
} COLWord;
#define COL_FROM_WORD(w) (((COLWord){ (w) }).col)

typedef struct CustomIDObj {
    char unk00[0x2B];
    unsigned char unk2B;
    unsigned int flags;         /* 0x2C CIDW_OBJ_* */
    float offsetPos[2];         /* 0x30 */
    float localPos[2];          /* 0x38 */
    float scale[2];             /* 0x40 */
    char unk48[4];
    COL color;                  /* 0x4C */
    char unk50[0x20];
    float uv[4];                /* 0x70 texture rectangle: u0, v0, u1, v1 */
    char unk80[4];
    int number;                 /* 0x84 */
    char unk88[8];
    short messNo;               /* 0x90 */
} CustomIDObj;

typedef char CustomIDObj_chk_number[(int)&((CustomIDObj *)0)->number == 0x84 ? 1 : -1];

typedef struct CustomIDWork {
    int unk00;
    CustomIDObj *obj;           /* 0x04 */
    int localFlags;             /* 0x08 */
    float restPos[2];           /* 0x0C copied from the object on Initialize */
    float localFrom[2];         /* 0x14 */
    float localTo[2];           /* 0x1C */
    unsigned short localTotal;  /* 0x24 */
    unsigned short localCount;  /* 0x26 */
    int offsFlags;              /* 0x28 */
    float offsFrom[2];          /* 0x2C */
    float offsTo[2];            /* 0x34 */
    float offsAmp[2];           /* 0x3C sine amplitude */
    unsigned short offsTotal;   /* 0x44 */
    unsigned short offsCount;   /* 0x46 */
    int colorFlags;             /* 0x48 */
    COL restColor;              /* 0x4C */
    COL colorFrom;              /* 0x50 */
    COL colorTo;                /* 0x54 */
    unsigned short colorTotal;  /* 0x58 */
    unsigned short colorCount;  /* 0x5A */
    int scaleFlags;             /* 0x5C */
    float restScale;            /* 0x60 */
    float scaleX[2];            /* 0x64 from, to */
    float scaleY[2];            /* 0x6C from, to */
    unsigned short scaleTotal;  /* 0x74 */
    unsigned short scaleCount;  /* 0x76 */
    unsigned char unk78;        /* 0x78 */
} CustomIDWork;

typedef char CustomIDWork_size_check[(sizeof(CustomIDWork) == 0x7C) ? 1 : -1];

/* Constructor: clears unk00 and the animation flags, and detaches the object. */
CustomIDWork *CustomIDWork__ctor(CustomIDWork *self);
/* Advance the position, offset, colour and scale animations by one frame. */
void CustomIDWork_Main(CustomIDWork *self);
/* Set the element's local X and stop its position animation. */
void CustomIDWork_SetLocalPosX(CustomIDWork *self, int v);
/* Blend the colour from its current value to `color`. */
void CustomIDWork_SetColorAnimNormal_2D6898(CustomIDWork *self, COL color, unsigned short frames);
/* Blend the colour from `from` to `to`. */
void CustomIDWork_SetColorAnimNormal_2D68D8(CustomIDWork *self, COL from, COL to,
                                            unsigned short frames);
/* Blend the colour back and forth between `from` and `to`. */
void CustomIDWork_SetColorAnimSin(CustomIDWork *self, COL from, COL to, unsigned short frames);
/* Blend the scale's X from `from` to `to`; Y holds the object's current scale. */
void func_002D69A8(CustomIDWork *self, float from, float to, unsigned short frames);
/* Blend the scale from `from` to `to`. */
void CustomIDWork_SetScaleAnimNormal(CustomIDWork *self, float from, float to,
                                     unsigned short frames);
/* Set the object's texture rectangle; nothing when no object is attached. */
void func_002D65F8(CustomIDWork *self, float u0, float v0, float u1, float v1);

#endif
