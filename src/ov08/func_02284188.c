#include "types.h"
#include "ov08_x.h"

u32 func_02030C20(void *);
s32 func_02285148(void *, void *);
s32 func_02030C34();
extern u8 g_021357C8[];

s32 func_ov08_02284188(u8 *a, u8 *b)
{
    s32 y2 = *(s16 *)(b + 0x76);
    s32 y1 = *(s16 *)(a + 0x76);
    u32 d = 0;
    u16 i;
    if (y1 > y2) {
        d = (y1 - y2) & 0xFF;
    }
    if (y2 > y1) {
        d = (y2 - y1) & 0xFF;
    }
    if (d > 0xC) {
        return 0;
    }
    if (func_02030C20(a) & 0x1E) {
        return 0;
    }
    if (func_02030C20(b) & 0x1E) {
        return 0;
    }
    if (func_02285148(a, b) != -1) {
        return 0;
    }
    if (func_02285148(b, a) != -1) {
        return 0;
    }
    if (func_02030C34() < 2) {
        for (i = 0; i < 10; i++) {
            s32 v = *(s32 *)(g_021357C8 + i * 4 + 0x260);
            if (v != 0) {
                if (*(s32 *)a == v) {
                    return 0;
                }
                if (*(s32 *)b == v) {
                    return 0;
                }
            }
        }
    }
    return 1;
}
