#include "types.h"
#include "ov00_t.h"

extern u8 D_021357C8[];
extern s32 func_ov00_021FA95C(s32);
extern s32 func_0202EAFC(s16);
extern s32 sub_021fc15c(s16, s8);
extern s32 sub_021fc0a0(s8);
extern s32 sub_021fc034(s16);
extern s32 *sub_02032b4c(s32);
extern s32 sub_021fbf40(s32, s32 *);

s32 func_ov00_021FBE2C(s32 a, s32 *out)
{
    u8 *e = (u8 *)func_ov00_021FA95C(a);
    u8 *g = D_021357C8;
    s32 n = 0;
    s32 i;
    if (*(s16 *)(e + 0x32) >= 0x30a && *(s16 *)(e + 0x32) < 0x30a + 0x99) {
        if (func_0202EAFC(*(s16 *)(e + 0x30)) == 0 &&
            func_0202EAFC(*(s16 *)(e + 0x3a)) != 0 &&
            func_0202EAFC(*(s16 *)(e + 0x3c)) != 0 &&
            sub_021fc15c(*(s16 *)(e + 0x34), *(s8 *)(e + 0x36)) != 0 &&
            *(s16 *)(g + 0x4086) >= *(s8 *)(e + 0x37) &&
            sub_021fc0a0(*(s8 *)(e + 0x38)) != 0 &&
            sub_021fc034(*(s16 *)(e + 0x3e)) != 0) {
            n++;
            *out = *(s16 *)(e + 0x32) + 0xffff0001u;
        }
    } else {
        for (i = 0; i < 0x28; i++) {
            s32 *q = sub_02032b4c(i);
            if (sub_021fbf40(a, q) != 0) {
                out[n] = *q;
                n++;
            }
        }
    }
    return n;
}
