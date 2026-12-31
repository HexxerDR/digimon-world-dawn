#ifndef SHARED_ARM9_LIB_C_H
#define SHARED_ARM9_LIB_C_H
/* Library functions in the arm9 module that ov06 and ov07 call and arm9_lib.h / arm9_lib_b.h do not declare (d1,
   stage B). Recognised by their bytes; types from the SDK headers. */
#include "types.h"

void sub_02007444(u16 v, void *dst, u32 size); /* MIi_CpuClear16 */
void sub_0200745c(const void *src, void *dst, u32 size); /* MIi_CpuCopy16 */
void sub_020194ec(void *head, u32 num, u32 width, void *cmp, void *stack); /* MATH_QSort; cmp = compare function */

/* Soft float, called by hand in ov06 02291294 with the bits of a float in an s32: the types of that use, not float */
s32 sub_02028090(s32 a, s32 b); /* _fdiv */
s32 sub_020284cc(s32 x); /* _ffix: float bits to integer. K3: ov06 02291294 leaves the argument out */
s32 sub_02028540(s32 x); /* _fflt: integer to float bits */
s32 sub_020285d0(s32 a, s32 b); /* _fmul */

#endif
