#include "types.h"

typedef struct {
    s16 x, y, w, h;
} R0204A8E0;

extern s32 sub_0204a528(u8);
extern void sub_0204aa28(R0204A8E0 *, s32);
extern s16 *sub_0204a05c(u32);
extern void sub_02007528(void *, u8, s32);
extern void sub_0204ab0c(u8, s16, s16, s16, s16, s16 *);

void func_arm9_0204A8E0(s32 id, s32 x, s32 y, s32 w, s16 h, u16 fill) {
    R0204A8E0 r;
    s16 *buf;
    s32 v = sub_0204a528(id);
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    sub_0204aa28(&r, v);
    if (r.w <= 0) {
        return;
    }
    buf = sub_0204a05c(r.w * r.h * 2);
    sub_02007528(buf, fill, r.w * r.h * 2);
    sub_0204ab0c(id, r.x, r.y, r.w, r.h, buf);
}


