#include "types.h"
#include "ov01_w.h"

extern u32 DAT_022081E4[];

void sub_021fb1f4(void);
void sub_021fad70(s32, s32, s32, u32);
void sub_021fb05c(s32, u32);
void sub_021fb274(s32, s32);

void func_ov01_021FAC48(s32 a, s32 b, s32 c)
{
    sub_021fb1f4();
    sub_021fad70(a, 0, b, DAT_022081E4[a]);
    sub_021fb05c(a, DAT_022081E4[a]);
    sub_021fb274(a, c);
}
