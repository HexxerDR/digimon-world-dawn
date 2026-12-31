#include "types.h"
#include "ov08_x.h"

u32 func_02030C20(void *);
s32 func_02030C34();
extern u8 g_021357C8[];

s32 func_ov08_02285148(s32 *a, s32 *b)
{
    s32 i;
    s32 ka = 0;
    s32 kb = 0;
    u16 j;
    s32 x;
    s32 y;
    s32 *e;
    if (func_02030C20(a) & 0x1E) {
        return -1;
    }
    if (func_02030C20(b) & 0x1E) {
        return -1;
    }
    if (func_02030C34() < 2) {
        for (j = 0; j < 10; j++) {
            s32 v = *(s32 *)(g_021357C8 + j * 4 + 0x260);
            if (v != 0) {
                if (*a == v) {
                    return -1;
                }
                if (*b == v) {
                    return -1;
                }
            }
        }
    }
    for (i = 0; i < 0x45F; i++) {
        e = (s32 *)func_022852E8(i);
        if (a[1] == e[0] && b[1] == e[1]) {
            x = func_02030714(a[1]);
            y = func_02030714(e[2]);
            if ((u8)x <= (u8)y) {
                ka = 0;
                ka += func_02283E1C(a, e + 3);
                ka += func_02283E1C(a, e + 5);
                ka += func_02283E1C(a, e + 7);
                if (ka == 3) {
                    return e[2];
                }
            } else {
                kb = 0;
                kb += func_02283E1C(a, e + 3);
                kb += func_02283E1C(a, e + 5);
                kb += func_02283E1C(a, e + 7);
                kb += func_02283E1C(b, e + 3);
                kb += func_02283E1C(b, e + 5);
                kb += func_02283E1C(b, e + 7);
                if (kb == 6) {
                    return e[2];
                }
            }
        }
    }
    return -1;
}
