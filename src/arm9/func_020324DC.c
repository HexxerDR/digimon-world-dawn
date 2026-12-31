#include "types.h"
#include "arm9_ca.h"

extern u8 *sub_02032db8(s32);
extern s32 sub_020326c0(u8 *, u8 *);

s32 func_arm9_020324DC(u8 *p, s32 key, s32 slot)
{
    s32 i;
    s32 *t;
    u8 *q;
    t = (s32 *)sub_02032db8(*(s32 *)(p + 4));
    q = (u8 *)t + 0x28;
    for (i = 0; i < 3; i++) {
        if (key == t[i + 1]) {
            if (sub_020326c0(p, (u8 *)((s32)q + slot * 8)) != 0) {
                return 1;
            }
        }
        q += 0x18;
    }
    return 0;
}
