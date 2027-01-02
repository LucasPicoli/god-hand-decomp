/* include/godhand/rand.h - the game's random floats. */
#ifndef GODHAND_RAND_H
#define GODHAND_RAND_H

/* Seeds the Mersenne Twister: writes s to D_00754250[0] (0x30F2C0) and fills the rest. */
void func_0030F2B0(unsigned int s);

/* The next random 32-bit number (Mersenne Twister). */
unsigned int func_0030F348(void);

/* A random float in [0, 1). */
float Rand_nextFloat(void);

/* A random whole number. unsigned: retail divides it with divu. */
unsigned int irand(void);

/* A random float in [0, 1) and in [-1, 1). */
float fRand0_1(void);
float fRand1_1(void);

/* A random float between minimum and maximum. */
float frand(float minimum, float maximum);

/* A random byte, 0 to 255. */
int Rnd(void);

/* The next number of the sequence in *seed; it is stored back there (002744b8.c). */
unsigned int func_0031D098(unsigned int *seed);

/* A random float in [0, 1) and in [-1, 1), stepping *seed. */
float func_0031D0C0(unsigned int *seed);
float func_0031D108(unsigned int *seed);

/* A value from minimum to maximum, stepping *seed. seed is last: func_00300EF8 sets $f12 and
 * $f13 before $a0 (0x301AD0 to 0x301ADC). With it first, 6 words differ there (of 1574). */
float func_0031D168(float minimum, float maximum, unsigned int *seed);

#endif /* GODHAND_RAND_H */
