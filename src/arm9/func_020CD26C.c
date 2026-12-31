#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad[8];
    u16 h[10];
} O020CD26C;

extern void sub_02007444(u16, s32, s32);

void func_arm9_020CD26C(O020CD26C *o, u16 *s)
{
    s32 n;
    u32 f;
    s32 i;
    sub_02007444(0, (s32)o->h, 0x14);
    f = s[0];
    n = 0;
    if (f != 0xffff) {
        do {
            n++;
        } while (s[n] != 0xffff);
    }
    i = 0;
    if (f != 0xffff) {
        do {
            o->h[i] = s[i];
            i++;
        } while (s[i] != 0xffff);
    }
    o->h[i] = 0x5e;
    o->h[i + 1] = 0xffff;
}
