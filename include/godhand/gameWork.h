/* include/godhand/gameWork.h - the game work block at D_007474A0 and the
 * render packet chain built from it.
 *
 * Most older TUs still see D_007474A0 as a plain char array; this typed view
 * is for code that names its fields. Field names are ours; offsets are exact.
 */
#ifndef GODHAND_GAMEWORK_H
#define GODHAND_GAMEWORK_H

#include "godhand/libgraph.h"

#define GAMEWORK_HIDE_UI_BIT    3           /* flags: the displays draw nothing */
#define GAMEWORK_RESET_HOLD     0x00004000  /* flags: set at boot (0x30B6B0) and while
                                             * func_0030D5C8 runs (0x30D5DC, cleared at
                                             * 0x30D898); the main loop skips the reset
                                             * while it is set (0x30AF90) */
#define GAMEWORK_SOFT_RESET     0x00008000  /* flags: cE3_runDemo sets it when the demo ends
                                             * (0x201E64); the main loop restarts when it
                                             * is set and GAMEWORK_RESET_HOLD is clear
                                             * (0x30AF88, 0x30AF90) */
#define GAMEWORK_PLAYER_READY   0x00010000  /* flags: the player object exists */
#define GAMEWORK_SKIP_PKT_1_3   0x02000000  /* flags: packets 1-3 left out of the chain */
#define GAMEWORK_IN_INTERRUPT   0x20000000  /* flags: flush with iFlushCache */
#define GAMEWORK_ROOM_NOPLAYER  0x20        /* room: the boot room, no player object */

/* Bit 31 of unk58C (D_00747A2C). What sets it isn't known. Two of its readers:
 * the displays aren't drawn while it is set (IdDrawObj_transIfShown 0x13CF60,
 * func_00140638 0x140678), and cScenario_move runs no tasks (0x2C373C). */
#define GAMEWORK_58C_BIT31      0x80000000

/* Bits of flags5E4 (D_00747A84, the system flags). */
#define SYSFLAG_SOFT_EVENT4     0x00080000  /* a type-4 soft event is running (cScenario_startSoftEvent) */
#define SYSFLAG_DOOR_STEP       0x02000000  /* the door step is running (func_002000F8) */
#define SYSFLAG_SUBSCR_ON       0x08000000  /* the sub screen is open: set at 0x160194, 0x16028C;
                                             * cleared at 0x15FFD4, 0x160880 */
#define SYSFLAG_EVENT_RUNNING   0x20000000  /* a cutscene is running (cEvent sets it) */
#define SYSFLAG_SOFT_EVENT      0x40000000  /* set with SYSFLAG_SOFT_EVENT_BIT by a soft event or the ending */
#define SYSFLAG_SOFT_EVENT_BIT  6           /* a soft event (any type but 5) or the ending holds the game; both set it with 0x40000000 */

/* Header of the effect data file the room loads; the offsets are from the header. */
typedef struct EffDataHdr {
    char unk00[4];
    int block1;                 /* 0x04 offset of the first system block */
    int block2;                 /* 0x08 offset of the second system block */
    char unk0C[4];
    int unk10;                  /* 0x10 offset of the data func_00150C10 takes (0x2A633C) */
    int unk14;                  /* 0x14 offset of the first effect table */
    char unk18[4];
    int unk1C;                  /* 0x1C offset of the second effect table */
} EffDataHdr;

/* The game work block. */
typedef struct GameWork {
    int padHeld;                /* 0x00 port 0's held buttons (0x13B0AC) */
    char pad004[4];
    int padBtn;                 /* 0x08 face-button bits, 0x10-0x80 */
    char pad00C[0x14 - 0x0C];
    unsigned char unk14;        /* 0x14 func_002A6DA8 does nothing while it is set (0x2A6E58) */
    char pad015[0x90 - 0x15];
    unsigned char unk090;       /* 0x90 the E3 menu runs only while it is nonzero (cE3_menu) */
    char pad091[0x98 - 0x91];
    unsigned int edge;          /* 0x98 buttons that went down this frame */
    char pad09C[0xDF - 0x9C];
    unsigned char unk0DF;       /* 0xDF func_00153158 reads it (0x153210) */
    char pad0E0[0x178 - 0xE0];
    long unk178;                /* 0x178 pad bits StepObj_stepTimer tests with D_003C3D48 */
    char pad180[0x1A0 - 0x180];
    long trg;                   /* 0x1A0 pad trigger bits */
    long unk1A8;                /* 0x1A8 */
    long rep;                   /* 0x1B0 pad repeat bits */
    char pad1B8[0x1F0 - 0x1B8];
    signed char axis[4];        /* 0x1F0 two sticks' x and y, squared at 0x108B10 */
    char pad1F4[0x210 - 0x1F4];
    int frame;                  /* 0x210 bit 0 picks the packet buffer */
    int field;                  /* 0x214 GS CSR FIELD bit, latched at each vblank */
    char pad218[0x220 - 0x218];
    sceGsDBuffDc db;            /* 0x220 the display's double buffer (sceGsSwapDBuff, 0x30CB10);
                                 * the NLOOP of its GIF tags at 0x270 and 0x3E0 is the background
                                 * mode, 0x10 or 0x16 (Set_bg_mode) */
    EffDataHdr *effData;        /* 0x550 effect data file */
    void *sysData;              /* 0x554 system data file */
    void *langData;             /* 0x558 language data file */
    float frameStep;            /* 0x55C 1.0 at 30 FPS, 0.5 at 60 (0x30AEEC, 0x30AF14) */
    int unk560;                 /* 0x560 4 at 30 FPS, 2 at 60 (0x30AEF0, 0x30AF18) */
    int frameShift;             /* 0x564 0 at 30 FPS, 1 at 60: frame counts shift left by it */
    unsigned char frameRate;    /* 0x568 30 or 60 (0x30AEF4, 0x30AF10) */
    unsigned char unk569;       /* 0x569 */
    char pad56A[2];
    int language;               /* 0x56C */
    int frameWait;              /* 0x570 ticks the main loop waits for before a frame (0x30AD80) */
    float timeScale;            /* 0x574 speed multiplier, 1.0 at boot */
    int mode;                   /* 0x578 1 = PAL */
    int unk57C;                 /* 0x57C */
    int unk580;                 /* 0x580 */
    int flags;                  /* 0x584 GAMEWORK_* */
    int unk588;                 /* 0x588 bit 0x800000 makes a room start reload the player
                                 * model (0x2A60A8); items 0x3CA to 0x3CD set 0x08000000 to
                                 * 0x01000000 (0x1C1820, 0x1C1870, 0x1C18C0, 0x1C1910) */
    int unk58C;                 /* 0x58C D_00747A2C, GameSys.unk00 */
    /* 0x590, also read as D_00747A30: 0x2 mutes cSnd_SeCallGlobal, 0x800 turns off
     * the big hit effects (cEmManage_setBigHitEff, func_00271810), and 0x400 is
     * tested in 00296458.c, 00297450.c, 002ae4a8.c and 002be708.c. */
    int unk590;
    int debugFlags;             /* 0x594 */
    int flags598;               /* 0x598 */
    int flags59C;               /* 0x59C */
    int unk5A0;                 /* 0x5A0 cleared by a soft reset (0x30B660) */
    int jumpTbl;                /* 0x5A4 the room's jump table */
    char pad5A8[0x5AC - 0x5A8];
    void *pack;                 /* 0x5AC room data pack */
    unsigned short room;        /* 0x5B0 current room id */
    char pad5B2[0x5B4 - 0x5B2];
    unsigned short nextRoom;    /* 0x5B4 room the next jump goes to (cCoreSave saveStageA) */
    unsigned short unk5B6;      /* 0x5B6 (cCoreSave saveStageB) */
    unsigned char nextArg;      /* 0x5B8 */
    unsigned char kindA;        /* 0x5B9 jump point kind, current (lbu at 0x2A6AF4) */
    unsigned char kindB;        /* 0x5BA */
    unsigned char kindC;        /* 0x5BB previous kind */
    char pad5BC[0x5C0 - 0x5BC];
    float startPos[3];          /* 0x5C0 player start point */
    char pad5CC[4];
    float startAngle;           /* 0x5D0 */
    short unk5D4;               /* 0x5D4 set to 0x14 when a room starts (0x2A6314) */
    char pad5D6[2];
    int flags5D8;               /* 0x5D8 signed: FlashDriver_resetFlash tests it with bltz (0x1FD4C4) */
    int unk5DC;                 /* 0x5DC bit 0x100000 holds the sub screen's step 5 (0x160450) */
    unsigned int flags5E0;      /* 0x5E0 */
    int flags5E4;               /* 0x5E4 */
    int flags5E8;               /* 0x5E8 */
    int unk5EC[2];              /* 0x5EC cleared when a room starts */
    void *playerObj;            /* 0x5F4 */
    int unk5F8;                 /* 0x5F8 */
    void *unk5FC;               /* 0x5FC the stage's "T3L" or "TM3" data, set by func_0031D1B0 */
    unsigned char pairNum;      /* 0x600 entries used in D_007558A8 */
    char pad601[0x604 - 0x601];
    float frameRand;            /* 0x604 a random float in [-1, 1), new each frame (0x30B020) */
    char pad608[0x60C - 0x608];
    int bgColor;                /* 0x60C background fill colour, r | g << 8 | b << 16 */
    int unk610;                 /* 0x610 the actor id of the item being taken, or 0xFFFF, when
                                 * another can be (0x1C0BEC, 0x1C1A68) */
    char pad614[0x620 - 0x614];
} GameWork;                     /* 0x620 */
typedef char GameWork_effData_check[(int)&((GameWork *)0)->effData == 0x550 ? 1 : -1];
typedef char GameWork_frameStep_check[(int)&((GameWork *)0)->frameStep == 0x55C ? 1 : -1];
typedef char GameWork_unk560_check[(int)&((GameWork *)0)->unk560 == 0x560 ? 1 : -1];
typedef char GameWork_frameRate_check[(int)&((GameWork *)0)->frameRate == 0x568 ? 1 : -1];
typedef char GameWork_frameWait_check[(int)&((GameWork *)0)->frameWait == 0x570 ? 1 : -1];
typedef char GameWork_unk58C_check[(int)&((GameWork *)0)->unk58C == 0x58C ? 1 : -1];
typedef char GameWork_frameRand_check[(int)&((GameWork *)0)->frameRand == 0x604 ? 1 : -1];
typedef char GameWork_db_check[(int)&((GameWork *)0)->db == 0x220 ? 1 : -1];

extern GameWork D_007474A0;
extern unsigned short D_00747A50;       /* its room, under its own symbol */

/* A room id's high byte, its area: retail reads it as a byte (lbu 0x2D0F60, 0x2A6B6C). */
#define ROOM_AREA(room) (((unsigned char *)&(room))[1])

/* The room's area byte. A helper taking the block's address, our guess: retail forms
 * &D_007474A0 and reads 0x5B1 from it (0x1089A4, 0x2023EC). With ROOM_AREA(D_007474A0.room) in
 * place: func_00107F58 722 for 726 instructions, func_002022D0 5878 for 5891. */
static __inline__ int gameWork_roomArea(GameWork *w)
{
    return ROOM_AREA(w->room);
}

/* A GameWork field read through its constant address, the way retail reaches
 * the words it also names with their own symbols (D_00747A24 is flags,
 * D_00747A78 flags5D8, D_00747A84 flags5E4): code addresses them from the
 * field's address. A plain D_007474A0.field access addresses them from
 * D_007474A0 and changes the code. */
#define GAMEWORK_AT(field) \
    (*(__typeof__(D_007474A0.field) *)((char *)&D_007474A0 + (int)&((GameWork *)0)->field))

/* GameWork 0x5D8..0x5E3 seen from D_00747A78, its flags5D8 under its own
 * symbol. Some code takes D_00747A78's address once (0x16892C) and reads
 * flags5E0 at +8 from it (0x16893C); it reads the words through this view. */
typedef struct GameFlagWords {
    int flags5D8;               /* 0x5D8 */
    char pad5DC[4];
    unsigned int flags5E0;      /* 0x5E0 */
} GameFlagWords;
typedef char GameFlagWords_size_check[sizeof(GameFlagWords) == 0xC ? 1 : -1];

#define GAME_FLAG_WORDS (*(GameFlagWords *)&D_00747A78)

/* The 8 bytes at D_00747A78 (flags5D8 and pad5DC), copied whole: one ldl/ldr and sdl/sdr pair
 * (SysFlags_saveAndFreeze, func_002BF800). */
typedef struct {
    char b[8];
} SysFlags8;

/* GameWork.flags5E4 and flags5E8 seen from D_00747A84, flags5E4 under its own symbol. Code that
 * reaches them this way forms other words from that address too (0x2BF420). */
typedef struct GameSysWords {
    int flags5E4;               /* 0x5E4 */
    int flags5E8;               /* 0x5E8 */
} GameSysWords;
typedef char GameSysWords_size_check[sizeof(GameSysWords) == 8 ? 1 : -1];

#define GAME_SYS_WORDS (*(GameSysWords *)&D_007474A0.flags5E4)

/* GameWork.flags5E0 (D_00747A80): while set, the 17 enemy clip tests from
 * 0x2684A0 to 0x28E9D0 (the first is slot 0x34 of D_004479C8) return 1
 * before testing anything else. */
#define FLAGS5E0_ENEMY_CLIP 0x40000000
/* GameWork.flags5E0: while set, cEm00_drawHudBar draws no bar (0x28EE0C). func_0015FF10 keeps it
 * when it puts the word the sub screen saved back (0x15FF8C, 0x15FF9C). */
#define FLAGS5E0_NO_ENEMY_BAR 0x00040000
/* Bit number of GameWork.flags5E0, from the top: while set, the screen fade stands still
 * (0x3073A8). */
#define FLAGS5E0_BIT_NO_FADE  14

/* 1 when bit n of the bit array at bits is set; bit 0 is the top bit of the first word. */
unsigned char func_00307878(unsigned int *bits, unsigned int n);
/* func_00307878 on GameWork.flags5E0 (003077e8.c). */
int func_003077E8(unsigned int n);

#define GAMEWORK_MODE_PAL 1             /* GameWork.mode */

/* 1 when the game runs in PAL mode. */
static __inline__ int GameWork_isPal(void)
{
    return D_007474A0.mode == GAMEWORK_MODE_PAL;
}

/* The block from GameWork 0x58C on, which code also reaches as its own symbol D_00747A2C. */
typedef struct GameSys {
    int unk00;                  /* 0x00 bit 3 skips hit checks; bit 0x08000000 stops pad vibration;
                                 * bit 31 is GAMEWORK_58C_BIT31 */
    int unk04;                  /* 0x04 GameWork.unk590 */
    unsigned int flags;         /* 0x08 */
    int flags598;               /* 0x0C GameWork.flags598; bit 31 is set while no stage is loaded */
    int flags59C;               /* 0x10 GameWork.flags59C (0x206EC8) */
    char unk14[0x20 - 0x14];
    void *pack;                 /* 0x20 GameWork.pack (0x2A648C) */
    unsigned short room;        /* 0x24 GameWork.room */
    char unk26[0x4C - 0x26];
    int unk4C;                  /* 0x4C bit 0x04000000 pauses pad vibration */
    char unk50[8];
    int unk58;                  /* 0x58 D_00747A84; bit 0x20000000 keeps models from fading out
                                 * (0x14A750) */
} GameSys;

extern GameSys D_00747A2C;

/* The GameWork that sys, a GameSys pointer, lies in: some code forms D_007474A0 and D_00747A24
 * from D_00747A2C's address. */
#define GAMESYS_WORK(sys) ((GameWork *)((char *)(sys) - (int)&((GameWork *)0)->unk58C))

/* The game work, for code that keeps its address in a register where naming D_007474A0.room or
 * &D_007474A0.sysData builds it again at each use: func_0030D358 is then 147 to 156 for 155
 * instructions. The helper is our guess. */
static __inline__ GameWork *GameWork_get(void)
{
    return &D_007474A0;
}

/* Nonzero when flags has any bit of mask. The byte result is retail's: it turns the masked word
 * into 0 or 1 (sltu 0x140E94, 0x141534). The name is ours. */
static __inline__ unsigned char GameFlag_test(unsigned int flags, unsigned int mask)
{
    return (flags & mask) != 0;
}


extern int D_00747A24;          /* D_007474A0.flags under its own symbol */
extern int D_00747A78;          /* GameWork.flags5D8 under its own symbol */

/* Bit of D_00747A2C.unk00: Draw_Line_sc and Draw_Line2 draw nothing while it is set. */
#define SYS_NO_LINES    0x40000000
/* Bit of D_00747A2C.unk00: while set, ImageUpList_addBlock, func_00150F68 and func_00151168 queue
 * no upload for a mode of 0 or more and return -1 (0x150DEC, 0x150F90, 0x151198). */
#define SYS_NO_IMAGEUP  0x800

/* Bits of flags5D8 (D_00747A78). */
/* While set, func_0030B870 draws the opaque pass only, in a fixed colour (0x30BA6C,
 * 0x30C07C), and the PAL main loop skips func_0030DAD8 (0x30AFE4, 0x30AFE8). */
#define GAMEFLAG_OPAQUE_ONLY    0x00008000
#define GAMEFLAG_KEY_STOP       0x02000000  /* key input is stopped: KeyStop sets it (0x31AFB8) */
#define GAMEFLAG_HOLD           0x08000000  /* set with the lock bits by SysFlags_saveAndFreeze, the sub screen, cutscenes and events */
/* While set, SetEffect starts nothing (0x30656C), MoveEffect skips MoveEmitter and MoveEsp
 * (0x30F25C) and PartObj_refresh does nothing (0x2B886C). */
#define GAMEFLAG_EFFECT_OFF     0x10000000
#define GAMEFLAG_FREEZE         0x40000000  /* the game is frozen: enemies skip their update */

/* One 0x80-byte DMA packet; the chain has 11, each double-buffered. */
typedef struct DmaPkt {
    char data[0x80];
} DmaPkt;

typedef struct DmaPktSet {
    DmaPkt pkt[11][2];
} DmaPktSet;

/* Link this frame's packets into set (0031a300.c). */
void func_0031A338(DmaPktSet *set);
/* Flush the cache, wait for the GS path, and kick VIF1 from tbl (0031a300.c). */
void func_0031A538(int *tbl);

#include "godhand/cTaskWork.h"

/* The constructor D_00752C00 and D_005FEB00's part share: clears the head and sets the vtable D_0044D1C8. */
extern void *func_002D50C0(void *self);

extern void func_0014FE78(char *pkt);
extern void SetPackedFields10And18_14FF60(int pkt, int *next);
extern int sceGsSyncPath(int mode, int timeout);   /* GS path sync */
extern void FlushCache(int op);
extern void iFlushCache(int op);

/* Pick the background mode; mode 1 also takes a fill colour (0030e0.c). */
void Set_bg_mode(int mode, unsigned char r, unsigned char g, unsigned char b);

#endif
