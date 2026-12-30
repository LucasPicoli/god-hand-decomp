/* include/godhand/menuCtl.h - menu list control and file-select menus (sn code at 0x37FD28..0x385xxx).
 *
 * Field names are ours; offsets are exact.
 */
#ifndef GODHAND_MENUCTL_H
#define GODHAND_MENUCTL_H

#include "godhand/fileBrowser.h"
#include "godhand/SndEntry.h"
#include "godhand/SndSeParam.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MENUPAD_DPAD     0xF0       /* press: any d-pad direction */
#define MENUPAD_NEXT     0x80       /* press: next page */
#define MENUPAD_CANCEL   0x40       /* press */
#define MENUPAD_DECIDE   0x20       /* press */
#define MENUPAD_PREV     0x10       /* press: previous page */
#define MENUPAD_TRG_UP   0x1000     /* trg: cursor up */
#define MENUPAD_TRG_DOWN 0x4000     /* trg: cursor down */

typedef struct MenuPad {
    char unk00[0x2C];
    int hold;                   /* 0x2C held buttons */
    char unk30[4];
    int press;                  /* 0x34 buttons pressed this frame, MENUPAD_* */
    unsigned int trg;           /* 0x38 */
} MenuPad;

typedef struct MenuInfo {
    int f00;                    /* 0x00 */
    int f04;                    /* 0x04 */
    int f08;                    /* 0x08 */
    int f0C;                    /* 0x0C */
    int time;                   /* 0x10 play time, written by func_0032A160 */
    int unk14;                  /* 0x14 */
    float unk18;                /* 0x18 */
    int unk1C;                  /* 0x1C */
    int unk20;                  /* 0x20 */
    int unk24;                  /* 0x24 */
    int unk28;                  /* 0x28 */
    int unk2C;                  /* 0x2C */
    int handle;                 /* 0x30 */
    void *buf;                  /* 0x34 the player's work buffer, freed once the handle stops */
} MenuInfo;                     /* 0x38 */

/* A sound slot of a menu page: the stream it plays and its state. */
typedef struct MenuSlot {
    unsigned char kind;         /* 0x00 */
    unsigned char result;       /* 0x01 a prompt is up; any d-pad key clears it */
    char unk02[2];
    short unk04;                /* 0x04 output volume, D_003F2060[unk06] */
    short unk06;                /* 0x06 volume index */
    short unk08;                /* 0x08 left pan */
    short unk0A;                /* 0x0A right pan */
    int status;                 /* 0x0C the stream's state, -1 without a stream */
    MenuInfo info;              /* 0x10 */
} MenuSlot;                     /* 0x48 */

/* The stream position the sound test prints. */
typedef struct MenuSndInfo {
    int total;                  /* 0x00 TOTAL TIME, in samples */
    int rate;                   /* 0x04 sample rate ("SMPL LATE") */
    int track;                  /* 0x08 TRACK NUM */
    int phrase;                 /* 0x0C PHRASE NUM */
    int song;                   /* 0x10 SONG NUM */
    int time;                   /* 0x14 TIME, in samples */
    unsigned char mute[5];      /* 0x18 MUTE per slot */
    char unk1D[0x20 - 0x1D];
    void *ply;                  /* 0x20 player handle */
    void *buf;                  /* 0x24 freed once the player stops (0x381CE0) */
} MenuSndInfo;                  /* 0x28 */

/* The data page of a menu. */
typedef struct MenuPage {
    unsigned char unk00;
    unsigned char result;       /* 0x01 a prompt is up; any d-pad key clears it */
    unsigned char unk02;
    unsigned char flags;        /* 0x03 bit 0: show aix, not info; bit 1: the picked file
                                 * is an AIX (0x37FD28) */
    unsigned char slot;         /* 0x04 */
    char unk05[3];
    short level[5];             /* 0x08 */
    short index[5];             /* 0x12 */
    short panL[5];              /* 0x1C as in MenuSnd: both start at -128 (0x37DC20) */
    short panR[5];              /* 0x26 */
    int status;                 /* 0x30 the stream's state; cleared when the page is left */
    MenuInfo info;              /* 0x34 */
    MenuInfo info2;             /* 0x6C the picked file's, when flags bit 1 is clear (0x37FD28) */
    MenuSndInfo aix;            /* 0xA4 */
    MenuSndInfo aix2;           /* 0xCC the picked file's, when flags bit 1 is set */
    int req;                    /* 0xF4 the open file (func_00323918) */
    void *buf;                  /* 0xF8 its first sector */
    struct FileList *list;      /* 0xFC 0 when there is no data */
} MenuPage;                     /* 0x100 */

/* The loaded file table a menu list shows. */
typedef struct MenuDir {
    int unk00;
    int count;                  /* 0x04 */
} MenuDir;

typedef struct MenuList {
    unsigned char unk00;
    unsigned char result;       /* 0x01 */
    char unk02[2];
    short unk04;                /* 0x04 output volume, D_003F2060[unk06] */
    short unk06;                /* 0x06 volume index */
    short unk08;                /* 0x08 left pan */
    short unk0A;                /* 0x0A right pan */
    int status;                 /* 0x0C the stream's state, -1 without a stream */
    unsigned int count;         /* 0x10 */
    MenuInfo work;              /* 0x14 */
    MenuInfo info;              /* 0x4C */
    struct MenuDir *dir;        /* 0x84 */
} MenuList;

/* The sound settings of a menu: the picked slot and its five channel settings. */
typedef struct MenuSnd {
    unsigned char kind;         /* 0x00 */
    unsigned char result;       /* 0x01 a prompt is up; any d-pad key clears it */
    unsigned char slot;         /* 0x02 */
    char unk03;
    short level[5];             /* 0x04 */
    short index[5];             /* 0x0E */
    short panL[5];              /* 0x18 PAN_L */
    short panR[5];              /* 0x22 PAN_R */
    int status;                 /* 0x2C the stream's state */
} MenuSnd;                      /* 0x30 */

typedef struct MenuCtl {
    unsigned char next;         /* 0x00 page to go to; 0 closes the page */
    unsigned char sel;          /* 0x01 picked entry */
    unsigned char state;        /* 0x02 */
    unsigned char detail;       /* 0x03 toggled by button 4: also read the stream's sizes */
    unsigned char row;          /* 0x04 */
    unsigned char slotNo;       /* 0x05 index into slot[] */
    unsigned char unk06;
    unsigned char cursor;       /* 0x07 */
    unsigned int top;           /* 0x008 first entry of the browser page shown */
    unsigned int pick;          /* 0x00C the browser entry the cursor is on */
    FileBrowser *browser;       /* 0x010 */
    BasicString name[10];       /* 0x014 "ADX[%d]", the file each slot plays */
    BasicString aixName;        /* 0x03C "AIX" */
    BasicString afsName;        /* 0x040 "AFS" */
    BasicString acxName;        /* 0x044 "ACX" */
    MenuSlot slot[10];          /* 0x048 */
    MenuSnd snd;                /* 0x318 */
    MenuSndInfo sndInfo;        /* 0x348 */
    MenuPage page;              /* 0x370 */
    MenuList list;              /* 0x470 */
} MenuCtl;

typedef char MenuCtl_size_check[sizeof(MenuCtl) == 0x4F8 ? 1 : -1]; /* 0x37869C allocates it */
typedef char MenuSlot_size_check[sizeof(MenuSlot) == 0x48 ? 1 : -1];
typedef char MenuSnd_size_check[sizeof(MenuSnd) == 0x30 ? 1 : -1];
typedef char MenuSndInfo_size_check[sizeof(MenuSndInfo) == 0x28 ? 1 : -1];
typedef char MenuPage_size_check[sizeof(MenuPage) == 0x100 ? 1 : -1];

typedef struct FileList {
    char unk00[8];
    int count;                  /* 0x08 */
} FileList;

/* Make info's player. page is the slot, list or page that info is part of;
 * func_00380EB0 clears its pause flag. */
extern int func_00380AE8(MenuCtl *ctl, MenuInfo *info, void *page);
/* Destroy info's player and free its buffer once it reports state 5. */
extern void func_00380D68(void *unused, MenuInfo *info);
extern void func_00380EB0(MenuCtl *ctl, MenuInfo *info, MenuList *list);
extern int func_0037FD28(MenuCtl *self, MenuPage *page);
extern void func_0037FC28(MenuCtl *self);
extern int func_0037FE78(MenuCtl *self, MenuPage *page);
/* Destroy info's player and free its buffer once it reports state 5 (00381ce0.c). */
extern void func_00381CE0(MenuCtl *unused, MenuSndInfo *info);
/* Step the current slot's left or right pan by the pad (003812b0.c). */
extern void func_003812B0(MenuCtl *self, MenuPad *pad, unsigned char right);
/* Open and start the picked AIX. Returns 1 with result set when that fails (00381bc8.c). */
extern int func_00381BC8(MenuCtl *self, MenuSnd *snd);
extern void func_0037FF98(MenuCtl *ctl);
extern int func_00323918(int a0, int idx);

/* One row of the option menu pages (D_003F21E8, D_003F2368, D_003F24D0). */
typedef struct MenuRowEnt {
    void *val;                          /* 0x00 the value the row edits */
    short unk4;
    short y;                            /* 0x06 */
    signed char type;                   /* 0x08 what val points at */
    signed char handler;                /* 0x09 index into D_003F2628 */
    short min;                          /* 0x0A */
    short max;                          /* 0x0C */
    short step;                         /* 0x0E */
    short stepR1;                       /* 0x10 step with R1 */
    short unk12;
} MenuRowEnt;
typedef char MenuRowEnt_size_check[sizeof(MenuRowEnt) == 0x14 ? 1 : -1];

extern MenuRowEnt D_003F21E8[];
extern MenuRowEnt D_003F2368[];
extern MenuRowEnt D_003F24D0[];

/* The two sound records of a MenuCtl, snd and sndInfo, passed as one. */
typedef struct SndMixer {
    MenuSnd snd;                        /* 0x00 */
    MenuSndInfo info;                   /* 0x30 */
} SndMixer;

int func_00382520(void *ctx, SndMixer *mix, unsigned char right);

/* The file browser's pages (0x37DA28..0x380B70). */
#define MENUBROWSE_PAGE      10         /* entries per page */
#define MENUBROWSE_SLOT_MAX  9          /* the last ADX slot */

#define MENUBROWSE_TRG_SLOT_UP   0x4    /* trg: previous ADX slot */
#define MENUBROWSE_TRG_SLOT_DOWN 0x8    /* trg: next ADX slot */
#define MENUBROWSE_TRG_PAGE_DOWN 0x2000
#define MENUBROWSE_TRG_PAGE_UP   0x8000

/* Construct the menu: empty names, a browser on the sound folder, default volumes and pans. */
MenuCtl *func_0037DA28(MenuCtl *self);
/* Step the browser by one pad frame. */
void MenuBrowse_update(MenuCtl *self, MenuPad *pad);
/* Open the picked entry: a folder, or a file by its extension. */
void func_0037E670(MenuCtl *self);
/* 0x37E488: reread the folder and go to state 1, or 12 when that fails. */
void func_0037E488(MenuCtl *self);
/* Go to the first entry and reread the folder. Returns 1 when that fails, else 0. */
int func_0037E8D8(MenuCtl *self);
void func_0037E908(MenuCtl *self);      /* open the picked .adx in the current slot */
void func_0037F0E0(MenuCtl *self);      /* open the picked .afs */
void func_0037F4F8(MenuCtl *self);      /* open the picked .acx */
/* The page shown when a folder can't be read: cancel goes back to the folder before it. */
void func_00380138(MenuCtl *self, MenuPad *pad);
void func_00380280(MenuCtl *self);      /* draw the browser */
/* Start the slot's stream on its file. Returns 1 with result set when there is no player. */
int func_00380B70(MenuCtl *self, MenuSlot *slot);

#ifdef __cplusplus
}
#endif

/* One editable value of the sound test's effect page. */
typedef struct MenuValEnt {
    short *val;                         /* 0x00 */
    char unk04[5];
    signed char enabled;                /* 0x09 */
    short min;                          /* 0x0A */
    short max;                          /* 0x0C lh at 0x37BD9C */
    short step;                         /* 0x0E */
    short step2;                        /* 0x10 step with hold bit 8 */
    char unk12[2];
} MenuValEnt;                           /* 0x14 */

typedef struct MenuValSlot {
    short id;                           /* 0x00 */
    char unk02[0x0E];
    int handle;                         /* 0x10 */
    char unk14[0x0C];
} MenuValSlot;                          /* 0x20 */

/* The sound debug menu's page object. */
typedef struct MenuActObj {
    int unk00;                          /* 0x00 bit 0x10 tested at 0x37BE28 */
    char unk04;
    signed char tblRow;                 /* 0x05 */
    char unk06;
    signed char kind;                   /* 0x07 which bank table and row table: SE, stream or SSQ */
    char unk08[4];
    int snd;                            /* 0x0C handle of the sound it started */
    short count[3];                     /* 0x10 banks per kind */
    short pick[3];                      /* 0x16 the bank picked, per kind */
    short pos[3];                       /* 0x1C the entry in that bank, per kind */
    signed char rowIdx[3];              /* 0x22 idx, kept per kind */
    signed char idx;                    /* 0x25 the row */
    char unk26;
    signed char row;                    /* 0x27 */
    signed char col;                    /* 0x28 */
    char sel;                           /* 0x29 */
    char unk2A[2];
    int hold;                           /* 0x2C pad words, as in MenuPad */
    char unk30[4];
    int press;                          /* 0x34 */
    unsigned int trg;                   /* 0x38 */
    char unk3C[0x9C - 0x3C];
    SndSeParam se;                      /* 0x9C the entry being edited, one record per kind */
    SndStrRow str;                      /* 0xCC */
    SndSsqParam ssq;                    /* 0x12C */
    char unk15C[0x16C - 0x12C - sizeof(SndSsqParam)];
    MenuValSlot slot[2];                /* 0x16C */
} MenuActObj;

/* Debug print of the current row's parameters (00379910.c). */
void func_00379910(MenuActObj *obj);

extern MenuValEnt D_003F26E8[][6];

/* Draw the TABLE PARAMETER part of the effect page (0037bc90.c). */
void func_0037BC90(MenuActObj *a);

#endif /* GODHAND_MENUCTL_H */
