#ifndef SHARED_ARM9_LIB_H
#define SHARED_ARM9_LIB_H
/* Library functions in the arm9 module. No C file in src for most of them: the function was
   recognised by its bytes , the types are those of the SDK header.
   "discarded" = no caller in the five files uses the result. */
#include "types.h"

/* GX_DisableBankFor... / GX_ResetBankFor...: each jumps to 0200150C, which returns the old bank mask (mov r0, r4 at its
   end): u32, as in the SDK. Every caller here discards it. The files in src have void. */
u32 sub_020013e8(void);
u32 sub_02001410(void);
u32 sub_02001438(void);
u32 sub_0200144c(void);
u32 sub_0200149c(void);
u32 sub_020014c0(void);
u32 sub_020014e4(void);
u32 sub_020014f8(void);

void *sub_0200238c(void); /* G2_GetBG3CharPtr */
void *sub_020024e0(void); /* G2S_GetBG0CharPtr */
void *sub_02002500(void); /* G2_GetBG0CharPtr */

void sub_02006fdc(void); /* OS_Terminate */
void sub_020074a4(u32 value, void *dst, u32 size); /* MIi_CpuClearFast */
void sub_02007528(void *dst, u8 value, u32 size); /* MI_CpuFill8 */
void sub_020075bc(const void *src, void *dst, u32 size); /* MI_CpuCopy8 */

void *sub_0201a0e8(void *dst, const void *src, u32 size); /* memcpy */
void *sub_0201a154(void *dst, s32 value, u32 size); /* memset; the matched definition lost two parameters */

s32 sub_02028d40(s32 a, s32 b); /* _s32_div_f: normally written as a / b */

/* Heap: the SDK type of the handle is a pointer; the matched arm9 code keeps it in an s32. */
void sub_020c6d28(s32 heap, void *block); /* NNS_FndFreeToExpHeap */
void *sub_020c6d68(s32 heap, u32 size, s32 align); /* NNS_FndAllocFromExpHeapEx */

#endif
