#include "types.h"

void sub_02019b10(s32, s32 *);
void sub_02019b14(u8 *);

s32 func_arm9_02019B44(u8 *o, s32 *out)
{
    s32 diff;
    s32 r;
    s32 (*cb)(void *, s32, s32 *, s32);

    diff = *(s32 *)(o + 0x24) - *(s32 *)(o + 0x1c);
    if (diff != 0) {
        *(s32 *)(o + 0x28) = diff;
        if (((*(u32 *)(o + 4)) << 19) >> 31 == 0) {
            sub_02019b10(*(s32 *)(o + 0x1c), (s32 *)(o + 0x28));
        }
        cb = *(s32 (**)(void *, s32, s32 *, s32))(o + 0x40);
        r = cb(*(void **)o, *(s32 *)(o + 0x1c), (s32 *)(o + 0x28), *(s32 *)(o + 0x48));
        if (out != 0) {
            *out = *(s32 *)(o + 0x28);
        }
        if (r != 0) {
            return r;
        }
        *(s32 *)(o + 0x18) = *(s32 *)(o + 0x18) + *(s32 *)(o + 0x28);
    }
    sub_02019b14(o);
    return 0;
}
