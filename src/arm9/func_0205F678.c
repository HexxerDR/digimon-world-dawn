#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u32 w0;
    u16 h4;
    u16 h6;
} E0205F678;

s16 func_arm9_0205F678(u16 *out, E0205F678 *t)
{
    s32 i;
    s32 n;
    sub_0201A154((u8 *)out, -1, 0x72);
    i = 0;
    n = i;
    for (; i < 0x39; i++) {
        if (t[i].h4 != 0xffff && t[i].w0 != 0) {
            out[n] = t[i].h4 - 0x56;
            n++;
        }
    }
    return n;
}
