#include "types.h"
#include "arm9_d.h"

typedef struct { u16 h[8]; } Blob16;

extern u8 *func_arm9_02032AE4(s32);
extern u8 *sub_02032c38(s32);
extern u8 *sub_02053e6c(s32);
extern void sub_02054e8c(s32, s32, u8 *, void *);
extern s32 sub_02054ef0(u8, s16, void *);
extern s32 sub_02056894(s32, s32, s32);
extern u8 g_arm9_021182FC[];

s32 func_arm9_020555BC(s32 a, s32 b, s32 c)
{
    Blob16 tbl;
    u8 buf[8];
    s16 v;
    u8 *q;
    s32 sum;

    tbl = *(Blob16 *)g_arm9_021182FC;
    if (a == 0) {
        q = func_arm9_02032AE4(b);
        v = *(s16 *)(q + c * 2 + 0x108);
    } else if (a == 1) {
        v = *(s16 *)(sub_02032c38(b) + c * 2 + 0x14);
    } else {
        q = sub_02053e6c(b);
        v = *(s16 *)(q + c * 2 + 0x108);
    }
    sub_02054e8c(a, b, q, buf);
    sum = sub_02054ef0(tbl.h[c], v, buf);
    sum += sub_02054ef0(0xc, v, buf);
    if (a != 1) {
        sum += sub_02056894(a, *(s32 *)q, c);
    }
    return sum;
}
