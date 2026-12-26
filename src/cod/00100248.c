/* ee-2.9-991111 matched TU. */
#include "godhand/globals.h"
#include "godhand/sceMpeg.h"

extern void Exit(int);
extern void __terminate(void);
extern void func_003B1F28(char *fmt, ...);
extern void _sceMpegFlushBuf(char *a0, unsigned int a1);
extern void func_003A0E20(char *a0, unsigned int a1);
extern void func_003B7C18(void);
extern void SetT2(unsigned int a0, void *a1);
extern void __register_frame_info_table(void *a0, void *a1);

__attribute__((section(".text._exit")))
void _exit(int a0) {
    Exit(a0);
}

__attribute__((section(".text.func_0031DE70")))
void func_0031DE70(void) { __terminate(); }

__attribute__((section(".text.func_0039C218")))
void func_0039C218(void *a0) { func_003B1F28(D_0045E630, a0); }

__attribute__((section(".text.func_0039ECF0")))
void func_0039ECF0(char *a0, unsigned int a1) { _sceMpegFlushBuf(a0, a1); }

__attribute__((section(".text.func_003A09F0")))
void func_003A09F0(void *a0) { _sceMpegError(a0, s__sequenceScalableExtension___is_n_0045e8b0); }

__attribute__((section(".text.func_003A0A00")))
void func_003A0A00(void *a0) { _sceMpegError(a0, s_Unknown_Extension_0045e8e0); }

__attribute__((section(".text.func_003A0BF8")))
void func_003A0BF8(void *a0) { _sceMpegError(a0, s__pictureSpatialScalableExtension_0045e8f8); }

__attribute__((section(".text.func_003A0C08")))
void func_003A0C08(void *a0) { _sceMpegError(a0, s__pictureTemporalScalableExtensio_0045e930); }

__attribute__((section(".text.func_003A0E20")))
void func_003A0E20(char *a0, unsigned int a1) { _sceMpegFlushBuf(a0, a1); }

__attribute__((section(".text.func_003A0F80")))
void func_003A0F80(char *a0) { func_003A0E20(a0, 0x20); }

__attribute__((section(".text.func_003B6818")))
void func_003B6818(void) { func_003B7C18(); }

__attribute__((section(".text.SetT2_B0001000_3B6A00")))
void SetT2_B0001000_3B6A00(void *a0) { SetT2(0xB0001000, a0); }

__attribute__((section(".text.SetT2_B0001010_3B6A10")))
void SetT2_B0001010_3B6A10(void *a0) { SetT2(0xB0001010, a0); }

__attribute__((section(".text.SetT2_B0001020_3B6A20")))
void SetT2_B0001020_3B6A20(void *a0) { SetT2(0xB0001020, a0); }

__attribute__((section(".text.func_003BAFB8")))
void func_003BAFB8(void) { __register_frame_info_table(&D_003FC9B4, D_007854B0); }
