/* sn-2.95.3-136 matched TU. */
#include "godhand/DogRace.h"
#include "godhand/cCoreSave.h"
#include "godhand/cVec.h"
#include "godhand/cDvd.h"
#include "godhand/cIDManager.h"
#include "godhand/heapArena.h"
#include "godhand/rand.h"
#include "godhand/scrollLayer.h"
#include "godhand/vu0.h"

#define DOGRACE_STATS_NUM 5

typedef struct DogRaceTimes {
    struct { int min; int max; } place[DOGRACE_DOG_NUM];
} DogRaceTimes;

extern DogRaceStats D_003BE1A0[DOGRACE_DOG_NUM][DOGRACE_STATS_NUM];
extern DogRaceTimes D_0042BC88;
extern char D_0042BCB0[];               /* name of the race data file */
extern cIDManager *D_003C2388;
extern cIDManager **D_003C2384;
extern cDvd D_00583F20;                 /* the disc read queue */

/* Kept local, with their definitions' types, as their other callers declare them. */
extern int irand(void);
extern int cIDManager_getLocalFileName(void *a0, void *a1, void *a2, signed char a3);
extern void cIDManager_setIDData(cIDManager *self, int slot, void *name);
extern int cDvd_ReadAlloc(cDvd *self, char *name, int *outBuf, int a3, int id, int t1, int arg70, int arg6C);
extern void cDvd_CheckWait(cDvd *self, int id);

/* Rolls dog n from one of its stat records and spawns it. */
static __inline__ void DogRace_rollDog(DogRace *self, int n)
{
    DogRaceStats stats = D_003BE1A0[n][(unsigned int)irand() % DOGRACE_STATS_NUM];

    if (stats.grade >= 16 || (float)(stats.grade * 2) >= frand(0.0f, 100.0f)) {
        stats.grade = 30;
    }
    func_001EE780(&self->dog[n], n, &stats);
}

/* The message the dog list shows for the dog. */
static __inline__ int DogRaceDog_msgNo(DogRaceDog *dog)
{
    return dog->stats.unk00;
}

/* The dog's odds times 10. */
static __inline__ int DogRaceDog_odds10(DogRaceDog *dog)
{
    return dog->odds10;
}

/* Starts a race: rolls the five dogs from their stat tables, ranks them by
 * power and gives each place a finish value, then loads the race data and
 * sets up the screens, the camera and the list of dogs. When cDvd_ReadAlloc
 * returns 0 it returns there, before the wait, the displays, the camera and
 * the dog list. */
__attribute__((section(".text.DogRace_Load")))
void DogRace_Load(DogRace *self)
{
    int i;
    int n;
    int job;

    displayScrollLayer(1, 1);
    self->unk54 = 0;
    self->step = 0;
    self->phase = 0;
    self->unk0C = 0;
    self->sel = 0;
    self->bet = 0;
    if (cCoreSave_getClearNum(&D_00569B70) != 0 || cCoreSave_ckClearStage(&D_00569B70, 5) != 0) {
        self->odds = DOGRACE_ODDS_CLEAR;
    } else {
        self->odds = DOGRACE_ODDS_BASE;
    }
    for (i = 0; i < DOGRACE_DOG_NUM; i++) {
        self->rank[i] = 0;
    }
    for (n = 0; n < DOGRACE_DOG_NUM; n++) {
        DogRace_rollDog(self, n);
    }
    {
        DogRaceDog *order[DOGRACE_DOG_NUM];
        DogRaceTimes times;
        int t;
        int k;
        int a;
        int b;

        for (k = DOGRACE_DOG_NUM - 1; k >= 0; k--) {
            order[k] = &self->dog[k];
        }
        for (a = 0; a < DOGRACE_DOG_NUM - 1; a++) {
            for (b = a + 1; b < DOGRACE_DOG_NUM; b++) {
                if (order[a]->power < order[b]->power) {
                    DogRaceDog *swap = order[a];
                    order[a] = order[b];
                    order[b] = swap;
                }
            }
        }
        times = D_0042BC88;
        /* unsigned: retail divides with divu */
        t = (unsigned int)irand() % (times.place[0].max - times.place[0].min) + times.place[0].min;
        order[0]->odds10 = t;
        if (t >= times.place[1].min) {
            t += (unsigned int)irand() % (times.place[1].max - t);
        } else {
            t = (unsigned int)irand() % (times.place[1].max - times.place[1].min) + times.place[1].min;
        }
        order[1]->odds10 = t;
        if (t >= times.place[2].min) {
            t += (unsigned int)irand() % (times.place[2].max - t);
        } else {
            t = (unsigned int)irand() % (times.place[2].max - times.place[2].min) + times.place[2].min;
        }
        order[2]->odds10 = t;
        if (t >= times.place[3].min) {
            t += (unsigned int)irand() % (times.place[3].max - t);
        } else {
            t = (unsigned int)irand() % (times.place[3].max - times.place[3].min) + times.place[3].min;
        }
        order[3]->odds10 = t;
        if (t >= times.place[4].min) {
            t += (unsigned int)irand() % (times.place[4].max - t);
        } else {
            t = (unsigned int)irand() % (times.place[4].max - times.place[4].min) + times.place[4].min;
        }
        order[4]->odds10 = t;
    }
    func_001EBF50((char *)self, 0, 0);
    func_001EBF50((char *)self, 1, 0);
    func_001EBF50((char *)self, 2, 0);
    func_001EBF50((char *)self, 3, 0);
    func_001EBF50((char *)self, 4, 0);
    /* name in its own block shares stack with the ranking block; with the other locals the frame grows by 0x40 */
    {
        char name[0x50];
        void **data = &self->fileData;

        *data = 0;
        cIDManager_getLocalFileName(D_003C2388, name, D_0042BCB0, -1);
        job = cDvd_ReadAlloc(&D_00583F20, name, (int *)data, (int)&D_00754220, 0, 0, 0, 0);
    }
    if (job == 0) {
        return;
    }
    cDvd_CheckWait(&D_00583F20, job);
    cIDManager_setIDData(*D_003C2384, 0x14, self->fileData);
    InitDogRaceResultIdWorks(&self->result);
    InitDogRaceUiIdWorks(&self->ui1);
    InitDogRaceListIdWorks(&self->ui2);
    {
        cVec eye;
        cVec at;
        /* eyeArg and atArg bound before each copy: retail computes each address ahead of it */
        cVec *eyeArg;
        cVec *atArg;

        eyeArg = &eye;
        VU0_LQC2_SQC2_MEM(4, &eye, &D_00568200);
        atArg = &at;
        VU0_LQC2_SQC2_MEM(4, &at, &D_00568210);
        func_001EB718(self, eyeArg, atArg);
    }
    SetField_162C_1ED488((char *)&self->result, self->odds);
    CustomID_setArrowDisp(&self->result, 0);
    func_001ED490(&self->result, cCoreSave_getGold(&D_00569B70));
    func_001ED178((char *)&self->result, 0);
    CustomIDWork_setSlotMessNo((char *)&self->result, 0, DogRaceDog_msgNo(&self->dog[0]));
    CustomIDWork_setSlotMessNo((char *)&self->result, 1, DogRaceDog_msgNo(&self->dog[1]));
    CustomIDWork_setSlotMessNo((char *)&self->result, 2, DogRaceDog_msgNo(&self->dog[2]));
    CustomIDWork_setSlotMessNo((char *)&self->result, 3, DogRaceDog_msgNo(&self->dog[3]));
    CustomIDWork_setSlotMessNo((char *)&self->result, 4, DogRaceDog_msgNo(&self->dog[4]));
    func_001ED050((char *)&self->result, 0, DogRaceDog_odds10(&self->dog[0]));
    func_001ED050((char *)&self->result, 1, DogRaceDog_odds10(&self->dog[1]));
    func_001ED050((char *)&self->result, 2, DogRaceDog_odds10(&self->dog[2]));
    func_001ED050((char *)&self->result, 3, DogRaceDog_odds10(&self->dog[3]));
    func_001ED050((char *)&self->result, 4, DogRaceDog_odds10(&self->dog[4]));
}
