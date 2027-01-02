/* include/godhand/cGame.h - cGame, the main game object.
 *
 * cGame owns the frame: gameLoop runs once per frame, steps the scene
 * (func_002A6FF8), handles the sub screen request, runs the object move
 * and draw passes and measures the frame time with the EE timer register.
 * Two short counters near the end of the record count frames down: one
 * (0x1B0) holds the sub screen back, the other (0x1B2) holds the active
 * heap release.
 *
 * Method names are the game's own, from the symbol table in the retail ELF.
 * Field names are ours, taken from the methods that read and write them.
 * Offsets are exact: every body that uses this header builds byte-identical
 * to retail. A field we can't name yet stays as unkNNN padding.
 */
#ifndef GODHAND_CGAME_H
#define GODHAND_CGAME_H

#include "godhand/cVecType.h"

/* One point of the stage path. PathLine_findNearest reads pos and steps 0x20 (0x2A8148). */
typedef struct PathLinePt {
    cVec pos;                           /* 0x00 */
    char unk10[0x10];
} PathLinePt;                           /* 0x20 */

#define PATHLINE_NO_POINT    0xFFFF     /* PathLine.a, b: no point (0x2A7094, 0x2A70A0) */
#define PATHLINE_BLOCKED_BIT 31         /* PathLine.flags: the line is blocked (0x2A7158) */

/* One line between two path points. Bit 30 keeps the line on; bit 31 alone turns it off
 * (0x2A8104, 0x2A8110). */
typedef struct PathLine {
    unsigned short a;                   /* 0x00 first point (lhu at 0x2A8118) */
    unsigned short b;                   /* 0x02 second point (lhu at 0x2A8150) */
    char unk4[4];
    int flags;                          /* 0x08 */
} PathLine;                             /* 0x0C */

/* The stage path block at cGame.path. PathFinding writes 0x0, 0x4 and 0xC (0x31BE58).
 * func_0031BE78 zeros 0x8, 0x10 and 0x18 (0x31BE78). The loader writes 0x14 and 0x18
 * (func_0031C238). cGame.rate sits at 0x1AC, so the block is 0x20. */
typedef struct PathLineSet {
    char unk00[4];
    PathLine *lines;                    /* 0x04 (lw at 0x2A80F4) */
    int lineNum;                        /* 0x08 (lw at 0x2A80BC) */
    PathLinePt *pts;                    /* 0x0C (lw at 0x2A813C) */
    int ptNum;                          /* 0x10 (lw at 0x2A8128) */
    char unk14[4];                      /* 0x14 loader p14 (func_0031C238) */
    int n18;                            /* 0x18 loader n18; zeroed at 0x31BE78 */
    unsigned int nextLine;              /* 0x1C line func_002A6FF8 tests next (lw at 0x2A7050);
                                         * unsigned: divu at 0x2A7174 */
} PathLineSet;                          /* 0x20 */

typedef char PathLine_flags_check[(int)&((PathLine *)0)->flags == 0x8 ? 1 : -1];
typedef char PathLine_size_check[sizeof(PathLine) == 0x0C ? 1 : -1];
typedef char PathLinePt_size_check[sizeof(PathLinePt) == 0x20 ? 1 : -1];
typedef char PathLineSet_pts_check[(int)&((PathLineSet *)0)->pts == 0xC ? 1 : -1];
typedef char PathLineSet_lines_check[(int)&((PathLineSet *)0)->lines == 0x4 ? 1 : -1];
typedef char PathLineSet_lineNum_check[(int)&((PathLineSet *)0)->lineNum == 0x8 ? 1 : -1];
typedef char PathLineSet_ptNum_check[(int)&((PathLineSet *)0)->ptNum == 0x10 ? 1 : -1];
typedef char PathLineSet_n18_check[(int)&((PathLineSet *)0)->n18 == 0x18 ? 1 : -1];
typedef char PathLineSet_size_check[sizeof(PathLineSet) == 0x20 ? 1 : -1];

/* Point i of the set, or 0 when i is outside 0..ptNum. The helper is our guess. i > -1: retail
 * tests an unsigned short index with slti (0x2A7A14, 0x2A811C), which i >= 0 loses. in is long and
 * masked where it is used (andi 0xFF at 0x2A78B8, 0x2A7D80, 0x2A8134), and below is copied to it
 * (0x2A7A28). In func_002A74E0: 493 for 496 instructions with i >= 0, 494 with int in. */
static __inline__ PathLinePt *PathLineSet_point(PathLineSet *set, int i)
{
    long in = 0;

    if (i > -1) {
        int below = i < set->ptNum;

        in = below;
    }
    if ((in & 0xFF) == 0) {
        return 0;
    }
    return &set->pts[i];
}

/* The number of points. Retail reads it again for the range check (0x2A7D58, 0x2A7D78); with
 * set->ptNum in the loop's test 57 words differ in func_002A7CD0 (of 217). */
static __inline__ int PathLineSet_ptNum(PathLineSet *set)
{
    return set->ptNum;
}

/* Point and line i of the set, without a range check. These helpers are our guess too. */
static __inline__ PathLinePt *PathLineSet_ptAt(PathLineSet *set, int i)
{
    return &set->pts[i];
}

static __inline__ PathLine *PathLineSet_lineAt(PathLineSet *set, int i)
{
    return &set->lines[i];
}

/* The first point, or 0 when there is none. Without PathLineSet_ptAt, func_002A74E0 is 495
 * for 496 instructions. */
static __inline__ PathLinePt *PathLineSet_pts(PathLineSet *set)
{
    if (set->ptNum <= 0) {
        return 0;
    }
    return PathLineSet_ptAt(set, 0);
}

/* The first line, or 0 when there is none. Without PathLineSet_lineAt, 4 words differ in
 * func_002A74E0 (of 496). */
static __inline__ PathLine *PathLineSet_lines(PathLineSet *set)
{
    if (set->lineNum <= 0) {
        return 0;
    }
    return PathLineSet_lineAt(set, 0);
}

typedef struct cGame {
    unsigned char state;                /* 0x000 the game state func_002A5998 switches on
                                         * (lbu at 0x2A5A08): 0 GameInitObj_start, 1
                                         * func_002A5BB8, 2 GameLoop_stageClearToState3,
                                         * 3 starts a room, 4 runs gameLoop, 5 leaves the
                                         * scene; states 0 to 3 each store the next,
                                         * state 5 goes back to 3 or 2 */
    unsigned char unk001[0x4 - 0x1];    /* 0x001 cleared with state by func_002A5B00; byte 1 is
                                         * the step of func_002A67D0 (lbu at 0x2A680C), which
                                         * clears all three */
    int unk004;                         /* 0x004 one more each time the player continues at
                                         * the game-over panel (lw at 0x13D968); cleared
                                         * when a room starts (sw $zero at 0x2A5F70) */
    char unk008[0x18C - 0x8];
    PathLineSet path;                   /* 0x18C the block func_002A5AD0 hands to PathFinding
                                         * (addiu $a0, $s0, 0x18C at 0x2A5AE4); PathLine_findNearest
                                         * forms it at 0x2A804C */
    float rate;                         /* 0x1AC set to 0.5 by GameInitObj_start (swc1 at 0x2A5BA4) */
    short subScrWait;                   /* 0x1B0 frames left before the sub screen may open */
    short heapWait;                     /* 0x1B2 frames left before the active heap is released */
} cGame;

typedef char cGame_path_check[(int)&((cGame *)0)->path == 0x18C ? 1 : -1];
typedef char cGame_rate_check[(int)&((cGame *)0)->rate == 0x1AC ? 1 : -1];
typedef char cGame_size_check[sizeof(cGame) == 0x1B4 ? 1 : -1];

/* PathLineSet_pts of the game's path. Retail reads the count through the game (lw 0x19C at
 * 0x2A777C) and the points through the path; with PathLineSet_pts, func_002A74E0 is
 * 495 for 496 instructions. */
static __inline__ PathLinePt *cGame_pts(cGame *game)
{
    PathLineSet *set = &game->path;

    if (game->path.ptNum <= 0) {
        return 0;
    }
    return PathLineSet_ptAt(set, 0);
}

/* Whether i is a line of the path. The helpers here are our guess. i is long: retail tests a copy
 * of the number (0x2A7054) and indexes with the number itself (0x2A7080); as int, func_002A6FF8 is
 * 109 for 110 instructions. The result is masked where it is used (andi 0xFF at 0x2A7068). */
static __inline__ long cGame_hasLine(cGame *self, long i)
{
    long in = 0;

    if (i >= 0) {
        in = i < self->path.lineNum;
    }
    return in;
}

/* Line i of the path, or 0 when there is none. */
static __inline__ PathLine *cGame_line(cGame *self, int i)
{
    PathLineSet *set = &self->path;

    if ((cGame_hasLine(self, i) & 0xFF) == 0)
        return 0;
    return &set->lines[i];
}

/* PathLineSet_point of the path, with the count read through the game (0x2A70B8) and the points
 * through the path (0x2A70CC). With PathLineSet_point, 17 words of func_002A6FF8 differ (of
 * 110). */
static __inline__ PathLinePt *cGame_point(cGame *self, int i)
{
    PathLineSet *set = &self->path;
    long in = 0;

    if (i > -1) {
        int below = i < self->path.ptNum;

        in = below;
    }
    if ((in & 0xFF) == 0)
        return 0;
    return &set->pts[i];
}

/* Moves nextLine on by one, and from the last line to the first. The count is read through
 * the path (0x2A716C); read through self, 1 word differs in func_002A6FF8 (of 110). */
static __inline__ void cGame_stepLine(cGame *self)
{
    PathLineSet *set = &self->path;

    self->path.nextLine = (self->path.nextLine + 1) % set->lineNum;
}

/* The game object; func_002A5998 runs its state machine. */
extern cGame D_005CAC90;

/* Four starting distances copied whole, and the distance written when a line is blocked
 * (0x2A8090, 0x2A8228). */
extern const float D_0044AE10[4];
extern const float D_0044AE20;

/* Nearest path line to pos. func_002A74E0 calls it with check 1 (jal at 0x2A79D4).
 * When check is set, drop a line ChkLine finds blocked. Returns 0 when none is left. */
PathLine *PathLine_findNearest(cVec *pos, int check);
/* Nearest path point to pos, or 0; check drops points ChkLine finds blocked (002a7cd0.c). */
PathLinePt *func_002A7CD0(cVec *pos, int check);
/* Searches the lines for a way from point from to point to, at most depth points long, and puts the
 * numbers of its points in route, from first, with PATHLINE_NO_POINT after the last; max is the
 * room in route (16 at 0x2A77EC). Returns the way's length (0x31C048), or D_00450E7C when there is
 * none (0x31C190); route is left alone then. max and depth are compared unsigned (0x31BF3C,
 * 0x31C140). The names are our guess. */
float func_0031BE88(PathLineSet *set, int *route, unsigned int max, unsigned short from, int to,
                    unsigned int depth);
/* Clear 0x0, 0x4 and 0xC of the path block and return it (0x31BE5C, 0x31BE60, 0x31BE68). */
void *PathFinding(PathLineSet *set);

/* Tests two lines of self->path a frame and marks those that are blocked (002a6ff8.c). */
void func_002A6FF8(cGame *self);

/* func_002A5998's loop on D_005CAC90: func_002A5B00 once before it,
 * func_002A6CA8 and func_002A6DA8 every frame before the switch, then the
 * state function for cGame.state (cGame_gameLoop is state 4). */
/* Clear state and the three bytes after it. */
void func_002A5B00(cGame *self);
/* Draw a black screen while the disc state counts down; self is not read. */
void func_002A6CA8(cGame *self);
/* Run once a frame before the state switch; self is not read. */
void func_002A6DA8(cGame *self);
/* State 0: start a new game, initialise the managers, go to state 1, rate 0.5. */
void GameInitObj_start(cGame *self);
/* State 1: load the system blocks and initialise the managers, go to state 2. */
void func_002A5BB8(cGame *self);
/* State 2: clear the stage save state, go to state 3. */
void GameLoop_stageClearToState3(cGame *self);
/* State 3: start a room, go to state 4 (002a5ec0.c). */
void func_002A5EC0(cGame *self);
/* State 5: leave the scene. */
void func_002A67D0(cGame *self);

/* Two teardowns func_002A67D0 runs (0x2A6AA8, 0x2A6AB0). */
int func_00150078(void);
int Forward149378_1492C8(void);

/* Set up the path block (PathFinding on self->path); returns self. */
void *func_002A5AD0(cGame *self);

/* One frame of the game state (cGame::gameLoop). */
void cGame_gameLoop(cGame *self);

/* A room start's reset of self (00156488.c). */
void func_002A6C78(void *self);

#endif
