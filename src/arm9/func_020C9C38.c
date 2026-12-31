#include "types.h"

typedef s32 (*GetFn)(void *);
s32 sub_020c8bc0(s32, void *, s32, s32, s32, s32);

void func_arm9_020C9C38(s32 *ctx, s32 sb, s32 r8, s32 r7, s32 arg5, s32 *out) {
    s32 step = ctx[2];
    s32 *obj = (s32 *)ctx[1];
    s32 local = arg5;
    GetFn fn = (GetFn)obj[1];
    s32 v = fn(&local);
    if (v != 0) {
        do {
            s32 n;
            if (v == 10) break;
            n = sub_020c8bc0(ctx[0], obj, sb, r8, r7, v);
            sb = sb + n;
            sb += step;
            v = fn(&local);
        } while (v != 0);
    }
    if (out != 0) {
        *out = (v == 10) ? local : 0;
    }
}
