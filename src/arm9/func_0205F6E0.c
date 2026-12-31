#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
    u32 w8;
} E0205F6E0;

s16 func_arm9_0205F6E0(u16 *out, E0205F6E0 *t)
{
    s32 i;
    s32 n;
    sub_0201A154((u8 *)out, -1, 0xc6);
    i = 0;
    n = i;
    for (; i < 0x63; i++) {
        if (t->h4 != 0xffff && t->w0 != 0) {
            out[n] = t->h4 - 0x8f;
            n++;
        }
        t++;
    }
    return n;
}
