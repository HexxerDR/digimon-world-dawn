#include "types.h"

extern u8 sub_02093AC4(u8);
extern u32 sub_02096030(u8 *);
extern void sub_0208DCD4(u32 *, u32 *);

void func_arm9_02095F54(u8 *p) {
    s32 sum;
    u32 s[2];

    if (p[0xd0d] < 6) {
        p = p + (sub_02093AC4(p[0xd0d]) << 8);
    } else {
        return;
    }
    sum = p[0xc8] + p[0xc9] + p[0xca] + p[0xcb];
    if (p[0xc0] != 0) {
        return;
    }
    if (sum == 0) {
        return;
    }
    s[0] = sub_02096030(p + 0xc8);
    s[1] = sub_02096030(p + 0xcc);
    sub_0208DCD4(&s[0], &s[1]);
}
