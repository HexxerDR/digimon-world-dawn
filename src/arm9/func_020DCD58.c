#include "types.h"
#include "arm9_cb.h"

typedef unsigned long long u64;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} T12;

extern u64 sub_020dc9f8(void);
extern s32 sub_02097370(s32, u64);
extern T12 sub_02096ce4(u64);
extern s32 sub_020dcbb0(s32, T12, s32);

s32 func_arm9_020DCD58(s32 a, u64 v, s32 d)
{
    u64 cur = sub_020dc9f8();
    if (cur != 0) {
        if (v == cur) {
            return -5;
        }
    }
    if (sub_02097370(a, v) == 0) {
        return -4;
    }
    return sub_020dcbb0(a, sub_02096ce4(v), d);
}
