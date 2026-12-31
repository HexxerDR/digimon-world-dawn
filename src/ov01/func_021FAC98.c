#include "types.h"

extern u32 DAT_022081E4[];
extern void sub_021fb1f4(void);
extern void sub_021faedc(s32, s32, s32, u32);
extern void sub_021fb128(s32, u32);
extern void sub_021fb34c(s32, s32);

void func_ov01_021FAC98(s32 a, s32 b, s32 c)
{
    sub_021fb1f4();
    sub_021faedc(a, 0, b, DAT_022081E4[a]);
    sub_021fb128(a, DAT_022081E4[a]);
    sub_021fb34c(a, c);
}
