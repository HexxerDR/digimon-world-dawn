#include "types.h"
#include "ov11_y.h"

typedef struct { u32 lo : 20; u32 id : 10; u32 hi : 2; } W22A8E78;

u8 *sub_0204a05c(s32);
W22A8E78 *sub_02033c34(u16);
void sub_0203d86c(s32, s32, void *, s32);

void func_ov11_022A8E78(u16 **out, u16 *src, s32 idx)
{
    s32 k;
    u16 *p;
    s32 end;
    u16 t;

    end = idx + 8;
    k = 0;
    if (idx < end) {
        do {
            p = (u16 *)sub_0204a05c(10);
            t = src[idx];
            if (((s32)(t << 16) >> 16) >= 0) {
                sub_0203d86c(sub_02033c34(t)->id, 3, p, 0);
                p[3] = 0xc;
            } else {
                p[0] = 0;
                p[1] = 0;
                p[2] = 0;
                p[3] = 0;
            }
            idx++;
            p[4] = 0xffff;
            out[k] = p;
            k++;
        } while (idx < end);
    }
}
