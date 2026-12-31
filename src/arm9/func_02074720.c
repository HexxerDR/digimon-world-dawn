#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad[0x5c];
    s32 w5c;
    s32 w60;
} S_02074720;

extern u8 g_arm9_02180FBC[];
extern S_02074720 g_arm9_02180F84;
extern s32 sub_0200a96c(u8 *, s32, s32, s32);

s32 func_arm9_02074720(s32 a, s32 b)
{
    sub_0200ae30(g_arm9_02180FBC);
    if (sub_0200aae0(g_arm9_02180FBC, b) != 0) {
        s32 n = g_arm9_02180F84.w60 - g_arm9_02180F84.w5c;
        if (n != sub_0200a96c(g_arm9_02180FBC, a, n, g_arm9_02180F84.w60)) {
            return 0;
        }
    }
    return 1;
}
