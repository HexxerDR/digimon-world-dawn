#include "types.h"
#include "ov00_t.h"

extern u8 D_021357C8[];
extern s32 func_ov00_021FA95C(s32);
extern s32 sub_020cd7fc(s32);
extern s32 func_0202EAFC(s16);
extern s32 sub_021fc0bc(s16, s32 *);
extern s32 sub_021fc15c(s16, s8);
extern s32 sub_021fc0a0(s8);
extern s32 sub_021fc20c(u16, s32 *);
extern s32 sub_021fc034(s16);

s32 func_ov00_021FBF40(s32 a, s32 *p)
{
    s32 ret = 0;
    u8 *g = D_021357C8;
    u8 *e = (u8 *)func_ov00_021FA95C(a);
    if (p == 0 || *p == 0) {
        return 0;
    }
    {
        if ((*(u16 *)((u8 *)p + 0x120) & 0x16) == 0 &&
            sub_020cd7fc(*p) != 0 &&
            func_0202EAFC(*(s16 *)(e + 0x30)) == 0 &&
            func_0202EAFC(*(s16 *)(e + 0x3a)) != 0 &&
            func_0202EAFC(*(s16 *)(e + 0x3c)) != 0 &&
            sub_021fc0bc(*(s16 *)(e + 0x32), p) != 0 &&
            sub_021fc15c(*(s16 *)(e + 0x34), *(s8 *)(e + 0x36)) != 0 &&
            *(s16 *)(g + 0x4086) >= *(s8 *)(e + 0x37) &&
            sub_021fc0a0(*(s8 *)(e + 0x38)) != 0 &&
            sub_021fc20c(*(u16 *)(e + 0x40), p) != 0 &&
            sub_021fc034(*(s16 *)(e + 0x3e)) != 0) {
            ret = 1;
        }
    }
    return ret;
}
