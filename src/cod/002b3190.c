/* sn-2.95.3-136 matched TU. */

/* A six-frame ease step: the frame counter and the two curve values it drives. */
#define EASE_STEP_FRAMES 6

typedef struct EaseStep {
    char unk000[0x10];
    int frame;                  /* 0x010 frames elapsed */
    char unk014[0x84];
    float easeOutCopy;          /* 0x098 copy of easeOut */
    float easeOut;              /* 0x09C 2t - t*t */
    float easeIn;               /* 0x0A0 t*t */
} EaseStep;                     /* size >= 0xA4 */

/* Advance one frame: easeIn = t*t, easeOut = 2t - t*t with t = frame / 6.
   Returns 1 on the last frame. */
__attribute__((section(".text.EaseStep_advance")))
int EaseStep_advance(EaseStep *self) {
    int frame;
    float easeOut;
    frame = self->frame + 1;
    self->frame = frame;
    self->easeIn = (float)(frame * frame) / 36.0f;
    easeOut = (float)frame / 6.0f + (float)frame / 6.0f - self->easeIn;
    self->easeOutCopy = easeOut;
    self->easeOut = easeOut;
    return frame == EASE_STEP_FRAMES;
}
