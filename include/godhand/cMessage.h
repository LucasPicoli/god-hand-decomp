/* include/godhand/cMessage.h - cMessage, the message window manager.
 *
 * The manager keeps a singly linked list of open windows at 0x10. A window
 * starts with its work id (the handle callers hold) and links to the next
 * at 0x08. cMessage_create returns the new window's work id, or
 * CMESSAGE_NONE when no window could be made.
 * Offsets are exact; unknown spans stay unkNNN.
 */
#ifndef GODHAND_CMESSAGE_H
#define GODHAND_CMESSAGE_H

#include "godhand/cMessCommon.h"

#define CMESSAGE_NONE  0xFFFF

/* The object a window's voice data is looked up in (cSndSeTrack_switchSoundData). */
typedef struct SeOwner {
    char unk000[0x304];
    void *packed;               /* 0x304 */
} SeOwner;

/* One message window. It also runs the message's script: func_002B2438 calls the step function that
 * mode picks, which works through the commands at cmd, then counts hold down. The windows lie 0xBC
 * apart in cMessage (0x2AEA60). Apart from the links, the names are ours. */
typedef struct cMessageWin {
    unsigned short workId;      /* 0x00 handle returned by create */
    short prio;                 /* 0x02 open list is kept by descending prio */
    struct cMessageWin *prev;   /* 0x04 */
    struct cMessageWin *next;   /* 0x08 */
    unsigned char mode;         /* 0x0C which step function runs */
    unsigned char state;        /* 0x0D */
    unsigned char sub;          /* 0x0E */
    unsigned char unk0F;        /* 0x0F */
    int frame;                  /* 0x10 frames elapsed in the ease (EaseStep_advance) */
    int flags;                  /* 0x14 ACTORMOVE_FLAG_* (ActorMove.h), PANEL_F_* (messPanel.h),
                                 *      MWIN_FLAG_* */
    SeOwner *owner;             /* 0x18 */
    int voice;                  /* 0x1C sound data of the voice, 0 when none */
    int voiceId;                /* 0x20 handle of that voice, -1 when none */
    char unk24[8];
    unsigned char channel;      /* 0x2C */
    unsigned char unk2D;        /* 0x2D */
    unsigned short hold;        /* 0x2E frames left, counted down by func_002B2438 */
    signed char codeNum;        /* 0x30 codes taken so far, from -1 (0x2B21B8) */
    char unk31[3];
    int wait;                   /* 0x34 */
    char unk38[0x44 - 0x38];
    unsigned char cutFirst;     /* 0x44 resolved first cut */
    char unk45[3];
    int firstFrame;             /* 0x48 frame of that cut (CutFrameCmd_resolveBefore) */
    unsigned char cutLast;      /* 0x4C resolved last cut */
    char unk4D[3];
    int lastFrame;              /* 0x50 frame at which the last cut ends */
    float scaleA;               /* 0x54 text scale x */
    float scaleB;               /* 0x58 text scale y */
    short ofsX;                 /* 0x5C text offset, 1 in the start pose */
    short ofsY;                 /* 0x5E -20 in the start pose */
    signed char align;          /* 0x60 */
    char unk61;
    unsigned short tail;        /* 0x62 corner the pointer tail is drawn at, 0..3 */
    char unk64[0x68 - 0x64];
    int timer;                  /* 0x68 script time; a command runs once cmdTime is reached */
    float rate;                 /* 0x6C */
    char unk70[0x74 - 0x70];
    unsigned short *body;       /* 0x74 text */
    unsigned short *rubyTop;    /* 0x78 ruby records */
    unsigned short *nextCode;   /* 0x7C code after the one taken: the end of the text shown */
    unsigned short *ruby;       /* 0x80 first ruby record past the shown text */
    int penB;                   /* 0x84 the timer value cMessageWin_takeCode stores */
    unsigned short unk88;       /* 0x88 */
    char unk8A[0x8C - 0x8A];
    ScriptCmd *cmd;             /* 0x8C the script command being run */
    int cmdTime;                /* 0x90 */
    unsigned short cursor;      /* 0x94 the picked entry of a choice */
    unsigned short entryNum;    /* 0x96 entries of the choice */
    float frameW;               /* 0x98 frame size in 24-pixel cells */
    float frameH;               /* 0x9C */
    float easeIn;               /* 0xA0 t*t of the ease (EaseStep_advance) */
    unsigned char kind;         /* 0xA4 */
    char unkA5;
    short savedX;               /* 0xA6 start pose position */
    short savedY;               /* 0xA8 */
    short x1;                   /* 0xAA second of the three corner panel points */
    short y1;                   /* 0xAC */
    short curX;                 /* 0xAE position */
    short curY;                 /* 0xB0 */
    unsigned char count;        /* 0xB2 */
    char unkB3[0xBC - 0xB3];
} cMessageWin;

typedef char cMessageWin_size_check[(sizeof(cMessageWin) == 0xBC) ? 1 : -1];

#define CMESSAGE_WIN_NUM 16

typedef struct cMessage {
    void *data;                 /* 0x000 looked up in the language data (cMenu_loadDataTables) */
    char unk004[0xC - 0x4];
    void *tex;                  /* 0x00C looked up in the language data */
    cMessageWin *head;          /* 0x010 open windows */
    cMessageWin *free;          /* 0x014 free windows */
    cMessageWin win[CMESSAGE_WIN_NUM];  /* 0x018 */
    unsigned short serial;      /* 0xBD8 */
    short unkBDA;               /* 0xBDA set to 900; StepObj_stepTimer multiplies it by rate */
    int word[4];                /* 0xBDC read by cScriptCmd_getTicks */
    char unkBEC[2];
    unsigned short half;        /* 0xBEE read by cScriptCmd_getTicks */
    unsigned char state;        /* 0xBF0 */
} cMessage;

extern cMessageWin *func_002B2318(cMessageWin *win);
extern void func_002B2080(cMessageWin *win);
/* Take a window off the open list, close it and free it; returns the next one (001c2c40.c). */
extern cMessageWin *cMessage_releaseWin(cMessage *self, cMessageWin *win);
extern void func_002B22E8(cMessageWin *win, cMessageWin *prev, cMessageWin *next, short prio,
                          unsigned short serial);

/* The six-frame ease a window opens and closes with: it drives easeIn, frameW and frameH. */
#define EASE_STEP_FRAMES 6
/* One frame of the closing ease; 1 on the last one (002b4228.c). */
int func_002B4228(cMessageWin *self);

/* Delete the window showing message messNo; 1 if there was one (cMessage.c). */
int cMessage_deleteMessNo(cMessage *self, unsigned short messNo);

/* The number of open windows on a channel (0015fee0.c). */
int func_002AEDC0(cMessage *self, unsigned char key);
/* Look up the manager's two data words and reset 0xBDA and state (001efff8.c). */
void cMenu_loadDataTables(cMessage *self);

/* Set up the message windows for the room (001b81a8.c). */
void cMessage_initWinList(cMessage *self);

#endif
