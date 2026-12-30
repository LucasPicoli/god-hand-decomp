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
    char path[0x1AC - 0x18C];           /* 0x18C the block func_002A5AD0 hands to PathFinding */
    float rate;                         /* 0x1AC set to 0.5 by GameInitObj_start (swc1 at 0x2A5BA4) */
    short subScrWait;                   /* 0x1B0 frames left before the sub screen may open */
    short heapWait;                     /* 0x1B2 frames left before the active heap is released */
} cGame;

/* The game object; func_002A5998 runs its state machine. */
extern cGame D_005CAC90;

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
