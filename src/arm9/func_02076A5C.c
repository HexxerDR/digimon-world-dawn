#include "types.h"
#include "arm9_cb.h"

extern s32 g_arm9_cb_02134BF0;

s32 func_arm9_02076A5C(s32 *a, s32 *b, s32 *c)
{
    s32 t = g_arm9_cb_02134BF0;
    if (c != 0) {
        *c = (t % 0xf00) / 64;
    }
    if (b != 0) {
        *b = (t % 0x38400) / 0xf00;
    }
    if (a != 0) {
        *a = t / 0x38400;
    }
    return t;
}
