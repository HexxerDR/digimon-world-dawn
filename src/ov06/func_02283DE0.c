#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[4]; s32 f4; u8 pad8[0x12]; u8 f1a; } Mon02283DE0;
extern Mon02283DE0 *sub_02032ae4(s32);
extern void sub_0202e58c(s32);
extern s32 sub_0202e574(s32);
extern void sub_0203db84(s16, s32);
extern s32 sub_0203dc60(u8);
extern s32 sub_0203d720(s16);
extern s32 sub_0203d76c(s32);
extern s32 sub_022841d8(s32, s32);
extern void sub_02283e94(s32, s32);

void func_ov06_02283DE0(s32 a, s32 b)
{
    Mon02283DE0 *m = sub_02032ae4(a);
    s32 i;
    sub_0202e58c(b);
    for (i = 0; i < 8; i++) {
        sub_0203db84(i, sub_0202e574(5));
    }
    sub_0203db84(0, sub_0203dc60(m->f1a));
    sub_0203db84(1, sub_0203d720(m->f4));
    sub_0203db84(2, sub_0203d76c(a));
    if (sub_022841d8(b, a) == -1) {
        sub_02283e94(b, a);
    }
}
