#include "types.h"
#include "ov17_e.h"

typedef struct { u16 a, b, c, d; } Ov17Quad;
extern Ov17Quad D_022A7C24;

s32 sub_0204fbdc(s32);
void sub_0204fe74(u8, s32, s32, s32, s32, u16);
void sub_0204fda8(u8, s32, s32, s32, s32, u16);
s32 sub_0203db14(void);
void sub_0204ff5c(s32, s32, Ov17Quad, s32, s32);
void sub_02051724(s32, s32, s32, s8, s32, s32, u16, u16, u16);
void sub_0204ff40(s32);

s32 func_ov17_022A7970(s32 a, s32 b, s32 c)
{
    Ov17Quad t;
    s32 n;
    s32 i;
    s32 g;
    t = D_022A7C24;
    g = sub_0204fbdc(a);
    sub_0204fe74((u8)a, -1, -1, -1, -1, 0xffff);
    sub_0204fda8((u8)a, -1, -1, -1, -1, 0xffff);
    if (c != 0) {
        n = sub_0203db14();
        for (i = 0; i < n; i++) {
            sub_0204ff5c(a, b, t, 0,
                         *(s16 *)(g + 0x10) + *(s16 *)(g + 0x14) - (i + 1) * 2 - 1);
        }
        sub_02051724(a, 0, *(s16 *)(g + 0x10) + *(s16 *)(g + 0x14) - n * 2 - 1, 0x20, n << 1, c, 0, 0, 0x84);
    } else {
        n = 0;
    }
    sub_0204ff40(a);
    return n;
}
