/* include/godhand/debugPrint.h - the debug text printer. */
#ifndef GODHAND_DEBUGPRINT_H
#define GODHAND_DEBUGPRINT_H

/* Print fmt with its arguments at (x, y); arg2 and arg3 go on to func_002E0C80 unchanged. */
void printf_2E0DA8(int x, int y, int arg2, int arg3, const char *fmt, ...);

/* printf_2E0DA8 without the last pass-through argument: e and f go on to func_002E0B78. */
void printf_2E0D60(int x, int y, int arg2, int arg3, int e, int f, char *format, ...);

/* Debug overlay owner: the value shown on screen sits at 0x2A08C. */
typedef struct DebugView {
    char unk00000[0x2A08C];
    int shown;                          /* 0x2A08C */
} DebugView;
typedef char DebugView_shown_check[(int)&((DebugView *)0)->shown == 0x2A08C ? 1 : -1];

/* Refresh the view, reset the text size and print the shown value at (0x28, 0x12C). */
void DebugView_printShown(DebugView *self);

#endif /* GODHAND_DEBUGPRINT_H */
