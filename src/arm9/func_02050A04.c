#include "types.h"

typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} Rect;

typedef struct {
    s16 a;
    s16 b;
} Pair;

extern Pair g_arm9_021181D4[];
extern Pair g_arm9_021181D6[];
extern Rect sub_0202b6e8(s32);
extern Rect sub_02050acc(Rect, u16);

void func_arm9_02050A04(Rect *out, u16 idx, u16 w)
{
    Rect r;

    if (idx > 0xfff0) {
        s32 k = -1 - (s16)idx;
        r.a = g_arm9_021181D4[k].a;
        r.b = g_arm9_021181D6[k].a;
        r.c = 0x80;
        r.d = 0x60;
    } else {
        r = sub_0202b6e8(idx);
        r = sub_02050acc(r, w);
    }
    *out = r;
}

