/* include/godhand/rand.h - the game's random floats. */
#ifndef GODHAND_RAND_H
#define GODHAND_RAND_H

/* The next random 32-bit number (Mersenne Twister). */
unsigned int func_0030F348(void);

/* A random float in [0, 1). */
float func_0030F518(void);

/* A random whole number. unsigned: retail divides it with divu. */
unsigned int irand(void);

/* A random float in [0, 1) and in [-1, 1). */
float fRand0_1(void);
float fRand1_1(void);

/* A random float between minimum and maximum. */
float frand(float minimum, float maximum);

/* A random byte, 0 to 255. */
int Rnd(void);

/* A random float in [-1, 1), stepping *seed. */
float func_0031D108(unsigned int *seed);

/* A value from minimum to maximum, stepping *seed. */
float func_0031D168(unsigned int *seed, float minimum, float maximum);

#endif /* GODHAND_RAND_H */
