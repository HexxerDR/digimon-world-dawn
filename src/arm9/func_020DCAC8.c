#include "types.h"

typedef unsigned long long u64;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} T12;

extern u64 sub_020dc9f8(u8 *);
extern s32 sub_02097370(u8 *, u64);
extern T12 sub_02096ce4(u64);
extern s32 sub_02096f9c(void *);
extern s32 sub_02096b30(void *, void *);

s32 func_arm9_020DCAC8(u8 *o, u64 v)
{
    u64 cur = sub_020dc9f8(o);
    T12 key;
    s32 i;
    s32 n;

    if (cur != 0) {
        if (v == cur) {
            return -5;
        }
    }
    if (sub_02097370(o, v) == 0) {
        return -4;
    }
    n = 0;
    key = sub_02096ce4(v);
    if (sub_02096f9c(&key) == 0) {
        return -3;
    }
    o += 0x40;
    for (i = 0; i < 16; i++, o += 0xc) {
        if (sub_02096f9c(o) != 0) {
            n++;
            if (sub_02096b30(o, &key) == 1) {
                return -1;
            }
        }
    }
    if (n == 16) {
        return -2;
    }
    return 0;
}
