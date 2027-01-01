/* include/godhand/cMovie.h - the movie player front end.
 *
 * cMovie drives the full motion video. The movie object holds a pointer to
 * a table of MOVIE_TRACK_NUM tracks (0xAC bytes each) and, per track, the
 * handle cMovie_Start gave the clip playing on it. Starting a movie
 * takes a free track, picks the clip description (D_005E7BF0, or D_005E7D10
 * when D_00747A0C is set), queues it, and sets the "movie playing" bit
 * (0x2000) in the system state word D_00747A84. Stopping clears that bit.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CMOVIE_H
#define GODHAND_CMOVIE_H

#define MOVIE_TRACK_NUM    3
#define MOVIE_SYS_PLAYING  0x2000       /* bit of D_00747A84 */

/* cMovieTrack.flags bits read by the player setup (func_002D3D88). The sign
 * bit asks for the effect buffer at 0xA8; it is tested as flags < 0. */
#define MOVIE_TRACK_STREAM  0x01        /* allocate the two stream buffers */
#define MOVIE_TRACK_IMAGE   0x08        /* allocate a plain output image */
#define MOVIE_TRACK_LUMI    0x10        /* luminance effect argument */
#define MOVIE_TRACK_TEXIMG  0x40        /* output image with a texture header */
/* cMovieTrack.flags bit func_002D3750 reads: pad bit MOVIE_SKIP_PAD releases the track once the
 * frame's scaledB is above 30. The names are ours. */
#define MOVIE_TRACK_SKIP    0x40000000
#define MOVIE_SKIP_PAD      0x800000
/* cMovieTrack.flags bit func_002D3C78 reads once the player is set up: when it is clear, the
 * player is paused at once (func_00345F48 with 1, at 0x2D3D64). The name is ours. */
#define MOVIE_TRACK_NOPAUSE 0x02

#define MOVIE_IMG_HDR       0x40        /* bytes of the texture header before a TEXIMG image */

struct MwsfdHn;                         /* mwsfd.h */
struct MwsfPlayRec;                     /* mwsfPlay.h */

/* One movie track: the stream player handle, the heap buffers it owns, the
 * player setup and the effect buffer. ResHolder_release frees and resets it. */
typedef struct cMovieTrack {
    struct MwsfdHn *handle;             /* 0x00 stream player, 0 while the track is free */
    void *buf04;                        /* 0x04 heap buffer */
    struct MwsfPlayRec *work;           /* 0x08 the frame func_003447A8 fills in */
    void *stm[2];                       /* 0x0C stream buffers */
    void *img;                          /* 0x14 output image */
    char *cell18;                       /* 0x18 the pixels of the current frame */
    short w;                            /* 0x1C picture size */
    short h;                            /* 0x1E */
    short unk20;                        /* 0x20 the clip's unk08 (0x2D3CA4) */
    short unk22;                        /* 0x22 the clip's unk0A (0x2D3CAC) */
    short scrW;                         /* 0x24 screen size (0x2D3CB4) */
    short scrH;                         /* 0x26 (0x2D3CBC) */
    int f28;                            /* 0x28 0x31 enables the luminance effect */
    int f2C;                            /* 0x2C */
    int f30;                            /* 0x30 1 also needs an output image */
    int f34;                            /* 0x34 */
    int f38;                            /* 0x38 */
    int flags;                          /* 0x3C MOVIE_TRACK_* bits */
    short lumi0;                        /* 0x40 luminance parameters, 31 and 100 after a release */
    short lumi1;                        /* 0x42 */
    float vol;                          /* 0x44 player volume, an index into D_003F2060 */
    float volBase;                      /* 0x48 what vol returns to, before volScale */
    float volScale;                     /* 0x4C */
    float volFrames;                    /* 0x50 frames left of the move to volBase * volScale */
    char unk54[4];
    int id58;                           /* 0x58 */
    int id5C;                           /* 0x5C */
    int unk60;                          /* 0x60 0 playing, 1 to be released, 2 released */
    char unk64[0x40];
    int status;                         /* 0xA4 the last mwPlyGetStat result */
    void *fxbuf;                        /* 0xA8 effect buffer, only when flags < 0 */
} cMovieTrack;                          /* 0xAC */

extern cMovieTrack D_005E7E30[MOVIE_TRACK_NUM]; /* the track table MoviePool_init installs */

extern void ResHolder_release(cMovieTrack *track);
/* Stop the player (func_00345EE0). */
extern int Forward345EE0_345EC8(struct MwsfdHn *mw);
/* If the track holds a player, release it (Forward345EE0_345EC8), then ResHolder_release. */
void FreeResourceNode_2D3710(cMovieTrack *track);
/* If the track holds a player, set unk60 to 1. */
void func_002D42E0(cMovieTrack *track);
/* The player's mwPlyGetStat status, also kept in status; 0 when the track holds no player. */
int func_002D4210(cMovieTrack *track);
/* 0 when the track holds no player, else the frame's scaledB. */
int func_002D42B0(cMovieTrack *track);
/* Get the next frame into work and release the one before; 1 when there is a frame, else 0. */
int func_002D4248(cMovieTrack *track);
/* Draw the current frame from the stream buffers (retail asm, not yet C). */
void func_002D4340(cMovieTrack *track);
/* Copy the w by h image at src to dst in 16x16 blocks (func_002D4C20); pitch is the bytes of
 * one row. The last argument is not read. */
void func_002D4B08(cMovieTrack *track, int src, int w, int h, int dst, int pitch, int unused);
/* One frame of a track: status, picture, volume and release. */
void func_002D3750(cMovieTrack *track);
void cMovieTrack_stop(cMovieTrack *track);

/* 1 while the track holds a player. The unsigned char result is what makes
 * the compiler build the 0/1 with a branch, as retail does. */
static __inline__ unsigned char cMovieTrack_inUse(cMovieTrack *t) {
    if (t->handle != 0) return 1;
    return 0;
}

#define MOVIE_ALLOC_NUM  64

/* One block the movie library allocated through func_002B48A0, freed through func_002B48C8. */
typedef struct cMovieAlloc {
    void *mem;                          /* 0x00 0 while the slot is free */
    int heap;                           /* 0x04 the heap it came from */
} cMovieAlloc;                          /* 0x08 */

/* The movie manager, D_005E79D0. func_002B48F0 builds it; MoviePool_init sets it up. */
typedef struct cMovie {
    cMovieTrack *track;                 /* 0x00 MOVIE_TRACK_NUM entries */
    int player[MOVIE_TRACK_NUM];        /* 0x04 handle of the clip on each track, 0 when none */
    int count;                          /* 0x10 the last handle func_002B4F78 gave out */
    unsigned char unk14;                /* 0x14 */
    char pad15[3];
    unsigned int busyMask;              /* 0x18 bit n set while track n plays a flagged clip */
    cMovieAlloc alloc[MOVIE_ALLOC_NUM]; /* 0x1C */
} cMovie;                               /* 0x21C */

extern cMovie D_005E79D0;

/* The constructors of the manager and of a track; each returns its argument. */
cMovie *func_002B48F0(cMovie *a0);
cMovieTrack *func_002D36E8(cMovieTrack *a0);
/* Static initialiser of the movie objects: when priority is 0xFFFF and
 * initialize is nonzero (0x2B5054, 0x2B505C), builds D_005E79D0 (0x2B506C),
 * fills D_005E7BF0 and D_005E7D10, and builds the three tracks of D_005E7E30
 * (loop at 0x2B5A90). Called from func_002B5C00 (0x2B5C0C). */
void cMovie_initialize(int initialize, int priority);

extern long D_00747640;                 /* pad bits; MOVIE_SKIP_PAD is read here */
extern short D_003F2060[];              /* output volume by index */
extern char D_0044D160[];               /* func_002D3750's debug lines: no frame, */
extern char D_0044D170[];               /* a frame with a buffer, */
extern char D_0044D178[];               /* a frame without one */
extern char D_0044B290[];               /* the clips' files: "movie/clover.sfd", */
extern char D_0044B2A8[];               /* "movie/staff.sfd", */
extern char D_0044B2B8[];               /* "movie/public.sfd", */
extern char D_0044B2D0[];               /* "movie/order.sfd", */
extern char D_0044B2E0[];               /* "movie/e3.sfd", */
extern char D_0044B2F0[];               /* "movie/staff_us.sfd" */

/* The movie calls: cMovie_Start returns a clip handle, and the next three find the track
 * playing that handle (func_002B4F98) and act on it. With no such track, cMovie_haltActive
 * does nothing, cMovie_GetStatus returns 0 and cMovie_Stop still clears the playing bit. */
/* Retail: Start__6cMovieib. arg, a bool, is not read. */
extern int cMovie_Start(cMovie *self, int id, int arg);
extern void cMovie_haltActive(cMovie *self, unsigned int handle);
/* Retail: GetStatus__6cMovieUi. */
extern int cMovie_GetStatus(cMovie *self, unsigned int handle);
/* Retail: Stop__6cMovieUi. */
extern void cMovie_Stop(cMovie *self, unsigned int handle);
/* The track playing handle, or 0 when handle is 0 or no track plays it. */
cMovieTrack *func_002B4F98(cMovie *self, unsigned int handle);
void cMovie_stopAllTracks(cMovie *self);
int cMovie_isIdle(cMovie *self);
void MoviePool_init(cMovie *self);
/* Finish the movie library's effect pass (mwPlyFinishSfdFx). self is not read. */
void func_002B4A30(cMovie *self);
/* Run one movie-library pass while a track is busy (002b4bc0.c). */
void func_002B4BC0(cMovie *self);
/* Step every movie track (0x2B4A50). */
void func_002B4A50(cMovie *self);

/* Set to 1 when a movie starts (sw at 0x2B4CFC); the vblank handler, func_0030B148, reads and
 * clears it, so it is volatile. */
extern volatile int D_003C3CD4;

/* One clip description in the tables D_005E7BF0 (normal) and D_005E7D10
 * (when D_00747A0C is set), 0x30 bytes each. func_002D3C78 copies the fields from 0x04 on
 * into the track that plays the clip: one with a cMovieTrack field's name goes to that field. */
#define MOVIE_CLIP_LOCK_PAD  0x20       /* flags: hold the pad while the clip plays */

typedef struct cMovieClip {
    const char *name;                   /* 0x00 cMovieTrack_start copies it into the track */
    short w;                            /* 0x04 (0x2D3C90) */
    short h;                            /* 0x06 (0x2D3C98) */
    short unk08;                        /* 0x08 to the track's 0x20 (0x2D3CA0) */
    short unk0A;                        /* 0x0A to the track's 0x22 (0x2D3CA8) */
    short scrW;                         /* 0x0C the screen size in both tables (0x2B50A8), */
    short scrH;                         /* 0x0E to the track's 0x24 and 0x26 (0x2D3CB0) */
    int f34;                            /* 0x10 (0x2D3CD8) */
    int f28;                            /* 0x14 (0x2D3CC0) */
    int f2C;                            /* 0x18 (0x2D3CC8) */
    int f30;                            /* 0x1C (0x2D3CD0) */
    int f38;                            /* 0x20 (0x2D3CE0) */
    int vol;                            /* 0x24 the track's vol and volBase (0x2D3D08), or */
    int volMode2;                       /* 0x28 this when SdeSystemOutModeGet() is 2 (0x2D3CF8) */
    unsigned int flags;                 /* 0x2C MOVIE_CLIP_LOCK_PAD, and the track's (0x2D3D18) */
} cMovieClip;                           /* 0x30 */

extern cMovieClip D_005E7BF0[];
extern cMovieClip D_005E7D10[];

/* Copy the clip's settings into the track and set its player up; 1, or 0 when that fails. */
int func_002D3C78(cMovieTrack *track, cMovieClip *clip);
/* Allocate the track's buffers and create its player; 0 when the player can't be made. */
int func_002D3D88(cMovieTrack *track);

/* Copy one 16x16 block of 32-bit pixels from src to dst, in an image width pixels wide. */
void func_002D4C20(cMovieTrack *track, int dst, int src, int width);
/* Wait for the DMA channel chosen in D_PCR; track is not read. */
void func_002D4DA0(cMovieTrack *track);

/* The first free track (handle 0), or -1 when all MOVIE_TRACK_NUM play. */
int func_002B4F38(cMovie *self);
/* The next movie handle from count (0x10), skipping 0. */
int func_002B4F78(cMovie *self);
/* Start the clip on track; 1 on success. */
int cMovieTrack_start(cMovieTrack *track, cMovieClip *clip);

typedef char cMovieTrack_size_check[(sizeof(cMovieTrack) == 0xAC) ? 1 : -1];
typedef char cMovie_size_check[(sizeof(cMovie) == 0x21C) ? 1 : -1];
typedef char cMovieClip_size_check[(sizeof(cMovieClip) == 0x30) ? 1 : -1];
typedef char cMovieClip_scrW_check[(int)&((cMovieClip *)0)->scrW == 0xC ? 1 : -1];
typedef char cMovieClip_f34_check[(int)&((cMovieClip *)0)->f34 == 0x10 ? 1 : -1];
typedef char cMovieClip_vol_check[(int)&((cMovieClip *)0)->vol == 0x24 ? 1 : -1];
typedef char cMovieClip_flags_check[(int)&((cMovieClip *)0)->flags == 0x2C ? 1 : -1];

#endif
